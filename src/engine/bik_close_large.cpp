// Source Engine: CBik::CloseMovies shuts down active movie slots and releases their resources.

#include "tier0/platform.h"
#include <intrin.h>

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
    volatile long lock;
    unsigned owner;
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

static FORCEINLINE void ReleaseTracks(Movie &movie)
{
    for (u16 i = 0; ; ++i)
    {
        LockRead(&movie.lock);
        u16 count = movie.count;
        _InterlockedDecrement(&movie.lock);
        if (i >= count)
            break;

        LockRead(&movie.lock);
        u16 track = movie.tracks[i];
        _InterlockedDecrement(&movie.lock);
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

// @decomp va=0x1402b1650 symbol=CBik_CloseMovies_1402B1650 status=cleaned name=CBik::CloseMovies subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_CloseMovies_1402B1650(MovieLibrary *self)
{
    for (int i = 0; i < 10; ++i)
    {
        Movie &movie = self->movies[i];
        if (movie.handle != 0xffff || movie.flags)
        {
            ReleaseTracks(movie);
            QueueClose(movie);
        }
    }
}
