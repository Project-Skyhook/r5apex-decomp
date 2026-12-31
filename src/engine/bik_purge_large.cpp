// Source Engine: CBik::PurgeMovies tears down all loaded movie slots and audio track state.

#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <windows.h>

struct Movie
{
    byte pad[0x108];
    u16 handle;
    byte mode, flags;
    byte pad2[0x61c];
    u16 *tracks;
    byte pad3[0x3a];
    u16 count;
    byte pad4[0x3c];
    volatile long lock;
    unsigned owner;
};

struct MovieLibrary
{
    byte pad[0x88];
    Movie movies[10];
    void *data;
    s64 capacity, grow;
    int count;
    byte pad2[4];
    byte storage[0x60];
    struct WriteLock
    {
        volatile long value;
        unsigned owner;
    } writeLock;
};

struct Provider
{
    struct VTable
    {
        void *pad[14];
        void (*Release)(Provider *, u16);
    } *vtable;
};

struct CommandBuffer
{
    void *pad;
    byte *base;
    unsigned position;
};

struct CloseCommand
{
    void (*close)(Movie *);
    Movie *movie;
};

extern Provider *g_Provider_14D40B2F0;
extern CommandBuffer *(*g_Reserve_14C1DF318)(void (*)(), int, int);
extern void (*g_Commit_14C1DF328)(int);
extern "C" void RunCommand_1402A0370();
extern "C" void CloseMovie_1402AF4A0(Movie *);
extern "C" void WaitForRead_1404631F0(volatile long *);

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

template<bool Staged>
static FORCEINLINE void ReleaseTracks(Movie &movie)
{
    for (u16 i = 0; ; ++i)
    {
        u16 count;
        {
            volatile long* guard1 = Staged ? &PointerOps::ThroughSimd(&movie)->lock : &movie.lock;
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

static FORCEINLINE void QueueClose(Movie &movie)
{
    movie.flags |= 2;
    auto *buffer = g_Reserve_14C1DF318(RunCommand_1402A0370, sizeof(CloseCommand), 7);
    auto *command = reinterpret_cast<CloseCommand *>(buffer->base + buffer->position);
    command->close = CloseMovie_1402AF4A0;
    command->movie = &movie;
    g_Commit_14C1DF328(sizeof(CloseCommand));
}


struct MovieAllocator
{
    struct VTable
    {
        void *pad[5];
        void (*Free)(MovieAllocator *, void *);
    } *vtable;
};

extern MovieAllocator *g_Allocator_14D40B538;
extern "C" MovieAllocator *GetAllocator_140462930();
extern "C" void PurgeTracks_1402B2C60(u16 **);
extern "C" void WaitForWrite_1404630A0(volatile long *);
extern "C" void ClearStorage_140480600(void *);

// @decomp va=0x1402b1780 symbol=CBik_PurgeMovies_1402B1780 status=cleaned name=CBik::PurgeMovies subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_PurgeMovies_1402B1780(MovieLibrary *self)
{
    for (int i = 0; i < 10; ++i)
    {
        Movie &movie = self->movies[i];
        ReleaseTracks<false>(movie);
        PurgeTracks_1402B2C60(&movie.tracks);
        if (self->movies[i].handle != 0xffff || self->movies[i].flags)
            QueueClose(movie);
    }

    auto *lock = &self->writeLock;
    if (!(lock->value & 0x10000) && !_InterlockedCompareExchange(&lock->value, 0x10000, 0))
        lock->owner = GetCurrentThreadId();
    else
        WaitForWrite_1404630A0(&lock->value);

    self->count = 0;
    if (self->grow >= 0)
    {
        if (self->data)
        {
            auto *allocator = g_Allocator_14D40B538;
            auto *storage = self->data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                storage = self->data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable->Free(allocator, storage);
            self->data = nullptr;
        }
        self->capacity = 0;
    }

    ClearStorage_140480600(self->storage);
    *reinterpret_cast<volatile u64 *>(&lock->value) = 0;
}


// @decomp va=0x1402af300 symbol=QueueMovieClose_1402AF300 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueMovieClose_1402AF300(Movie* movie)
{
    if (movie->handle != 0xffff || movie->flags)
    {
        ReleaseTracks<true>(*movie);
        QueueClose(*movie);
    }
}
