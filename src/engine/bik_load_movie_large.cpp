// Source Engine: CBik::LoadMovie configures a movie slot (0..9) and queues asynchronous loading.

#include "tier0/platform.h"
#include <intrin.h>

struct Movie
{
    int index;
    char path[260];
    u16 handle;
    byte option, flags;
    float volume;
    byte reserved[0x2c];
    bool pending, playing, paused;
    byte pad[0x671];
};

struct Bik
{
    byte pad[0x88];
    Movie movies[10];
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
extern "C" int Format_14047CBE0(char *, size_t, const char *, ...);
extern "C" void ReleaseMovie_1402AF300(Movie *);

// @decomp va=0x1402b10a0 symbol=CBik_LoadMovie_1402B10A0 status=cleaned name=CBik::LoadMovie subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_LoadMovie_1402B10A0(Bik *bik, unsigned slot, const char *path, byte option, float volume)
{
    if (slot > 9)
        return;

    Movie &movie = bik->movies[slot];
    movie.option = option;
    movie.volume = volume;
    movie.paused = movie.playing = movie.pending = false;
    Format_14047CBE0(movie.path, sizeof(movie.path), "%s", path);

    if (movie.handle == 0xffff)
    {
        if (!movie.flags)
        {
            byte queue = g_MovieQueue_14D40B3FC;
            u32 index = AllocateJob_14045CDF0();
            MovieJob &job = g_Jobs_167EE3E00[index];
            job.context = &movie;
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
            return;
        }
    }
    else if (!movie.flags)
        ReleaseMovie_1402AF300(&movie);

    movie.flags |= 0x10;
}
