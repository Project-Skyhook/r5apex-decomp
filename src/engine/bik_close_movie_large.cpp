// Source Engine: Queues asynchronous close/teardown work for a Bink movie instance.

#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

// @decomp-flags /d2SSAOptimizer-

struct Movie
{
    byte pad[0x108];
    u16 handle;
    byte option, flags;
    byte pad2[0x2c];
    int resource;
    byte pad3[4];
    byte textures[4][0x178];
    SRWLOCK lock;
};

struct MovieJob
{
    Movie *context;
    void (*callback)(Movie *);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void *next;
    byte pad[16];
};

extern byte g_MovieQueue_14D40B3FC;
extern MovieJob g_Jobs_167EE3E00[];
extern "C" u32 AllocateJob_14045CDF0();
extern "C" void LoadMovie_1402AF740(Movie *);
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
struct Provider
{
    struct VTable
    {
        void *pad[9];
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
extern void (*g_Commit_14C1DF348)(int);
extern "C" void RunCommand_1402A0370();
extern "C" void FinishClose_1402AF640(Movie *);
extern void (*ReleaseTexture)(void *);
extern void (*ReleaseResource)(int);

// @decomp va=0x1402af4a0 symbol=CloseMovie_1402AF4A0 status=cleaned name=CloseMovie_1402AF4A0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CloseMovie_1402AF4A0(Movie *movie)
{
    if (!movie)
        return;

    AcquireSRWLockExclusive(&movie->lock);
    if (movie->flags & 1)
    {
        g_Provider_14D40B2F0->vtable->Release(g_Provider_14D40B2F0, movie->handle);
        movie->handle = 0xffff;
        void *textures[] = {movie->textures[0], movie->textures[1], movie->textures[2], movie->textures[3]};
        void **p = textures;
        for (size_t n = 4; n; --n)
            ReleaseTexture(*p++);

        int resource = movie->resource;
        movie->resource = -1;
        if (resource != -1)
            ReleaseResource(resource);

        u16 flags = movie->flags & 0x10;
        movie->flags = 0;
        if (flags)
        {
            byte queue = g_MovieQueue_14D40B3FC;
            u32 index = AllocateJob_14045CDF0();
            MovieJob &job = g_Jobs_167EE3E00[index];
            job.context = movie;
            job.callback = LoadMovie_1402AF740;
            job.queue = queue;
            job.flags = 0;
            job.reserved = 0;
            job.count = 1;
            job.start = 0;
            job.end = 0;
            job.next = nullptr;
            _ReadWriteBarrier();
            QueueJob_14045A9D0(queue, index);
            SignalQueue_14045A700(queue, 1);
        }
    }
    else if (movie->flags & 2)
    {
        auto *buffer = g_Reserve_14C1DF318(RunCommand_1402A0370, sizeof(CloseCommand), 7);
        auto *command = reinterpret_cast<CloseCommand *>(buffer->base + buffer->position);
        command->close = FinishClose_1402AF640;
        command->movie = movie;
        g_Commit_14C1DF348(sizeof(CloseCommand));
    }
    ReleaseSRWLockExclusive(&movie->lock);
}
