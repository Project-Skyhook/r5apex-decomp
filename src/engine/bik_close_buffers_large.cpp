// Source Engine: Closes an active Bink movie stream and frees allocated planar frame buffers.

#include "tier0/platform.h"
#include <windows.h>


struct MovieAllocator
{
    struct VTable
    {
        void *pad[5];
        void (*Free)(MovieAllocator *, void *);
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
    byte pad2[0x2b];
    bool closing, initialized;
    byte pad3[0x6b];
    CRITICAL_SECTION mutex;
    byte pad4[0x28];
    int pending;
};

extern MovieAllocator *g_Allocator_14D40B538;
extern "C" MovieAllocator *GetAllocator_140462930();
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

extern CommandBuffer *(*g_Reserve_14C1DF318)(void (*)(), int, int);
extern void (*g_Commit_14C1DF328)(int);
extern "C" void RunCommand_1402A0370();
extern "C" __declspec(dllimport) void BinkClose(void *);
extern "C" void DeferredClose_1402ADC10(Movie *);
extern "C" void ReleaseMovieData_1402AEBF0(Movie *);
extern int (*IsViewQueueActive)();
extern void (*FlushViewQueue)();

static FORCEINLINE void FreePlane(void *&buffer, int allocate)
{
    if (allocate && buffer)
    {
        void *base = reinterpret_cast<void **>(size_t(buffer) & ~size_t(7))[-1];
        auto *heap = g_Allocator_14D40B538;
        if (!heap)
        {
            heap = GetAllocator_140462930();
            g_Allocator_14D40B538 = heap;
        }
        heap->vtable->Free(heap, base);
        buffer = nullptr;
    }
}

// @decomp va=0x1402adc60 symbol=Bik_CloseBuffers_1402ADC60 status=cleaned name=Bik_CloseBuffers_1402ADC60 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Bik_CloseBuffers_1402ADC60(Movie *movie)
{
    movie->closing = true;
    if (movie->initialized)
    {
        EnterCriticalSection(&movie->mutex);
        if (movie->pending && IsViewQueueActive())
        {
            auto *buffer = g_Reserve_14C1DF318(RunCommand_1402A0370, sizeof(CloseCommand), 7);
            auto *command = reinterpret_cast<CloseCommand *>(buffer->base + buffer->position);
            command->close = DeferredClose_1402ADC10;
            command->movie = movie;
            g_Commit_14C1DF328(sizeof(CloseCommand));
            LeaveCriticalSection(&movie->mutex);
            return false;
        }
        FlushViewQueue();
        ReleaseMovieData_1402AEBF0(movie);
        LeaveCriticalSection(&movie->mutex);
    }

    for (int i = 0; i < movie->buffers.count; ++i)
    {
        FreePlane(movie->buffers.frames[i].y.data, movie->buffers.frames[i].y.allocate);
        FreePlane(movie->buffers.frames[i].cr.data, movie->buffers.frames[i].cr.allocate);
        FreePlane(movie->buffers.frames[i].cb.data, movie->buffers.frames[i].cb.allocate);
        FreePlane(movie->buffers.frames[i].alpha.data, movie->buffers.frames[i].alpha.allocate);
    }
    if (movie->bink)
    {
        BinkClose(movie->bink);
        movie->bink = nullptr;
    }
    return true;
}
