// Source Engine: Updates Y, Cr, Cb, and alpha frame textures from an active Bink movie handle.

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

struct MovieTexture
{
    byte pad[0x12];
    u16 height;
    byte pad2[4];
    unsigned size;
    byte pad3[0x15c];
};

struct Movie
{
    unsigned index;
    char name[260];
    u16 handle;
    byte mode, flags;
    byte pad[0x14];
    s64 frame;
    byte pad2[0x15];
    bool notify;
    byte pad3[2];
    MovieTexture y, cr, cb, alpha;
};

struct MovieProvider
{
    struct VTable
    {
        void *pad[43];
        void *(*GetY)(MovieProvider *, u16);
        unsigned (*GetYPitch)(MovieProvider *, u16);
        void *(*GetCr)(MovieProvider *, u16);
        unsigned (*GetCrPitch)(MovieProvider *, u16);
        void *(*GetCb)(MovieProvider *, u16);
        unsigned (*GetCbPitch)(MovieProvider *, u16);
        void *(*GetAlpha)(MovieProvider *, u16);
        unsigned (*GetAlphaPitch)(MovieProvider *, u16);
        void *pad2[2];
        int (*GetFrame)(MovieProvider *, u16);
    } *vtable;
};

struct FrameCommand
{
    void (*callback)(unsigned);
    unsigned index;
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
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
struct CommandBuffer
{
    void *pad;
    byte *base;
    unsigned position;
};

extern CommandBuffer *(*g_Reserve_14C1DF318)(void (*)(), int, int);
extern void (*g_Commit_14C1DF348)(int);
extern MovieProvider *g_MovieProvider;
extern const byte g_WhiteAlpha_141300480[];
extern void (*UploadMovieTexture)(MovieTexture *, const void *);
extern "C" void RunFrameCommand_140223EB0();
extern "C" void NotifyFrame_1402AFF50(unsigned);
extern "C" void DecodeMovie_1402AFDE0(Movie *);

// @decomp va=0x1402af090 symbol=UpdateMovieTextures_1402AF090 status=cleaned name=UpdateMovieTextures_1402AF090 subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateMovieTextures_1402AF090(Movie *__restrict movie)
{
    if (movie->handle == 0xffff || movie->flags)
        return;

    s64 frame = g_MovieProvider->vtable->GetFrame(g_MovieProvider, movie->handle);
    if (frame >= 0 && frame != movie->frame)
    {
        movie->frame = frame;
        movie->y.size = g_MovieProvider->vtable->GetYPitch(g_MovieProvider, movie->handle) * movie->y.height;
        movie->cr.size = g_MovieProvider->vtable->GetCrPitch(g_MovieProvider, movie->handle) * movie->cr.height;
        movie->cb.size = g_MovieProvider->vtable->GetCbPitch(g_MovieProvider, movie->handle) * movie->cb.height;
        UploadMovieTexture(&movie->y, g_MovieProvider->vtable->GetY(g_MovieProvider, movie->handle));
        UploadMovieTexture(&movie->cr, g_MovieProvider->vtable->GetCr(g_MovieProvider, movie->handle));
        UploadMovieTexture(&movie->cb, g_MovieProvider->vtable->GetCb(g_MovieProvider, movie->handle));
        unsigned pitch = g_MovieProvider->vtable->GetAlphaPitch(g_MovieProvider, movie->handle);
        if (!pitch)
        {
            movie->alpha.size = 256;
            UploadMovieTexture(&movie->alpha, g_WhiteAlpha_141300480);
        }
        else
        {
            movie->alpha.size = pitch * movie->alpha.height;
            UploadMovieTexture(&movie->alpha, g_MovieProvider->vtable->GetAlpha(g_MovieProvider, movie->handle));
        }
    }

    if (movie->notify)
    {
        unsigned slot = movie->index;
        movie->notify = false;
        auto *buffer = g_Reserve_14C1DF318(RunFrameCommand_140223EB0, sizeof(FrameCommand), 7);
        auto *cmd = reinterpret_cast<FrameCommand *>(buffer->base + buffer->position);
        memset(cmd, 0, sizeof(*cmd));
        cmd->callback = NotifyFrame_1402AFF50;
        cmd->index = slot;
        g_Commit_14C1DF348(sizeof(FrameCommand));
    }

    byte queue = g_MovieQueue_14D40B3FC;
    u32 index = AllocateJob_14045CDF0();
    MovieJob &job = g_Jobs_167EE3E00[index];
    job.context = movie;
    job.callback = DecodeMovie_1402AFDE0;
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
