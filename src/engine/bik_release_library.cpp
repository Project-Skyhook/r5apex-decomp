#include "tier0/memalloc.h"
#include <cstddef>
#include <intrin.h>
namespace MovieRelease
{
struct Frame { byte state[0x178]; };
struct TrackList
{
    u16* tracks;
    byte reserved[0x3a];
    u16 count;
    byte pad[0x3c];
    volatile long lock;
    unsigned owner;
};
struct Movie
{
    byte reserved[0x108];
    u16 handle;
    byte pad[0x36];
    Frame frames[4];
    byte tail[8];
    TrackList list;
    FORCEINLINE void Release();
};
static_assert(offsetof(TrackList, count) == 0x42 && offsetof(TrackList, lock) == 0x80, "Track list layout");
static_assert(offsetof(Movie, list) == 0x728 && sizeof(Movie) == 0x7b0, "Movie layout");
struct Provider
{
    struct VTable
    {
        void* pad[9];
        void (*Close)(Provider*, u16);
        void* pad2;
        void (*Release)(Provider*, u16);
    }* vtable;
};
extern "C" Provider* g_Provider_14D40B2F0;
extern "C" void (*ReleaseFrame_14C119A78)(Frame*);
extern "C" void PurgeTracks_1402B2C60(TrackList*);
extern "C" void DestroyEntry_1402B00D0(TrackList*);
extern "C" const byte g_BaseMethods_141324A78[];
extern "C" void WaitForRead_1404631F0(volatile long*);
static FORCEINLINE void LockRead(volatile long *lock)
{
    if (!(*lock & 0x10000))
    {
        long readers = u16(*lock);
        if (_InterlockedCompareExchange(lock, readers + 1, readers) == readers)
            return;
    }
    WaitForRead_1404631F0(lock);
}

struct ReadGuard
{
    volatile long* const lock;

    explicit FORCEINLINE ReadGuard(volatile long* lock) : lock(lock)
    {
        LockRead(lock);
    }

    FORCEINLINE ~ReadGuard()
    {
        _InterlockedDecrement(lock);
    }
};

static FORCEINLINE void ReleaseTracks(TrackList &movie)
{
    for (u16 i = 0; ; ++i)
    {
        u16 count;
        {
            volatile long* guard1 = &movie.lock;
            ReadGuard guard(guard1);
            count = movie.count;
        }
        if (i >= count)
            break;

        u16 track;
        {
            volatile long* guard2 = &movie.lock;
            ReadGuard guard(guard2);
            track = movie.tracks[i];
        }
        if (track != 0xffff)
            g_Provider_14D40B2F0->vtable->Release(g_Provider_14D40B2F0, track);
    }
}


template<class T> struct Storage
{
    T* data;
    s64 capacity, grow;
    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                auto* allocator = g_pMemAlloc_14D40B538;
                auto* storage = data;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc_140462930();
                    storage = data;
                    g_pMemAlloc_14D40B538 = allocator;
                }
                allocator->FreeImpl(storage);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Stream
{
    Storage<byte> first;
    s64 count;
    Storage<byte> second;
    byte reserved[64];
};
struct Link
{
    void* value;
    u16 previous, next;
    int reserved;
};
struct List
{
    Storage<Link> nodes;
    u16 head, tail, free, count, reserved, last;
    byte pad[12];
    FORCEINLINE void Purge()
    {
        if (last != 0xffff)
        {
            for (u16 i = head; i != 0xffff; )
            {
                Link& node = nodes.data[unsigned(i)];
                u16 next = nodes.data[i].next;
                node.previous = i;
                node.next = next == 0xffff ? free : next;
                i = next;
            }
            if (head != 0xffff)
                free = head;
            head = tail = 0xffff;
            count = 0;
        }
        nodes.Purge();
    }
};
struct Library
{
    const byte* methods;
    List first, second;
    Storage<Stream> streams;
    int count;
    Movie movies[10];
    TrackList shared;
};
static_assert(offsetof(Library, shared) == 0x4d68 && sizeof(Stream) == 120, "Movie library layout");

FORCEINLINE void Movie::Release()
{
    if (handle != 0xffff)
    {
        g_Provider_14D40B2F0->vtable->Close(g_Provider_14D40B2F0, handle);
        Frame* pending[] = { &frames[0], &frames[1], &frames[2], &frames[3] };
        for (Frame* frame : pending)
            ReleaseFrame_14C119A78(frame);
    }
    ReleaseTracks(list);
    PurgeTracks_1402B2C60(&list);
    DestroyEntry_1402B00D0(&list);
}

// @decomp va=0x1402b0200 symbol=MovieRelease_1402B0200 status=cleaned name=CBik::Destroy subsys=engine_core
extern "C" void MovieRelease_1402B0200(Library* self)
{
    DestroyEntry_1402B00D0(&self->shared);
    Movie* end = self->movies + 10;
    size_t remaining = 10;
    do
    {
        --remaining;
        (--end)->Release();
    } while (remaining);
    for (int i = self->count - 1; i >= 0; --i)
    {
        Stream& stream = self->streams.data[i];
        stream.second.Purge();
        stream.count = 0;
        stream.first.Purge();
    }
    self->count = 0;
    // Both the stream vector and its backing storage release their owned memory.
    self->streams.Purge();
    self->streams.Purge();
    self->second.Purge();
    self->first.Purge();
    self->methods = g_BaseMethods_141324A78;
}
}
