// Source Engine: Allocates Y/Cr/Cb/alpha frame plane buffers from Bink frame buffer requirements.

#include "tier0/platform.h"

struct MovieAllocator
{
    struct VTable
    {
        void *pad;
        void *(*Alloc)(MovieAllocator *, size_t);
    } *vtable;
};

struct Plane
{
    void *data;
    int allocate;
    unsigned pitch;
};

struct Frame
{
    Plane y, cr, cb, alpha;
};

struct FrameBuffers
{
    int count;
    unsigned width, height;
    unsigned chromaWidth, chromaHeight;
    unsigned current;
    Frame frames[2];
};

struct Movie
{
    byte pad[0x30];
    void *bink;
    FrameBuffers buffers;
};

extern MovieAllocator *g_Allocator_14D40B538;
extern "C" MovieAllocator *GetAllocator_140462930();
extern "C" __declspec(dllimport) void BinkGetFrameBuffersInfo(void *, FrameBuffers *);
extern "C" __declspec(dllimport) void BinkRegisterFrameBuffers(void *, FrameBuffers *);

static FORCEINLINE void *AllocPlane(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    void *base = g_Allocator_14D40B538->vtable->Alloc(g_Allocator_14D40B538, size_t(size) + 23);
    if (!base)
        return nullptr;
    auto **aligned = reinterpret_cast<void **>((size_t(base) + 23) & ~size_t(15));
    aligned[-1] = base;
    return aligned;
}

// @decomp va=0x1402aee00 symbol=Movie_AllocateFrameBuffers_1402AEE00 status=cleaned name=Movie_AllocateFrameBuffers_1402AEE00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Movie_AllocateFrameBuffers_1402AEE00(Movie *__restrict movie)
{
    BinkGetFrameBuffersInfo(movie->bink, &movie->buffers);
    for (int i = 0; i < movie->buffers.count; ++i)
    {
        Frame &frame = movie->buffers.frames[i];
        if (frame.y.allocate)
        {
            frame.y.pitch = (movie->buffers.width + 15) & ~15u;
            frame.y.data = AllocPlane(frame.y.pitch * movie->buffers.height);
        }
        if (frame.cr.allocate)
        {
            frame.cr.pitch = (movie->buffers.chromaWidth + 15) & ~15u;
            frame.cr.data = AllocPlane(frame.cr.pitch * movie->buffers.chromaHeight);
        }
        if (frame.cb.allocate)
        {
            frame.cb.pitch = (movie->buffers.chromaWidth + 15) & ~15u;
            frame.cb.data = AllocPlane(frame.cb.pitch * movie->buffers.chromaHeight);
        }
        if (frame.alpha.allocate)
        {
            frame.alpha.pitch = (movie->buffers.width + 15) & ~15u;
            frame.alpha.data = AllocPlane(frame.alpha.pitch * movie->buffers.height);
        }
    }
    BinkRegisterFrameBuffers(movie->bink, &movie->buffers);
}
