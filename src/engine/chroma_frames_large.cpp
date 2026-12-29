// Source Engine: Allocates chroma lighting sequence frames for duration and sample rate.
#include "tier0/platform.h"

extern "C" float Floor_141201848(float);

struct ChromaHeap
{
    struct Methods
    {
        void *pad;
        void *(*Alloc)(ChromaHeap *, size_t);
    } *vt;
};

extern ChromaHeap *g_Allocator_14D40B538;
extern "C" ChromaHeap *GetAllocator_140462930();

struct ChromaFrame
{
    unsigned colors[60];

    static FORCEINLINE void *operator new[](size_t bytes)
    {
        auto *heap = g_Allocator_14D40B538;
        if (!heap)
        {
            heap = GetAllocator_140462930();
            g_Allocator_14D40B538 = heap;
        }
        return heap->vt->Alloc(heap, bytes);
    }
};

struct ChromaSequence
{
    int count;
    float duration;
    int rate;
    ChromaFrame *frames;
};

// @decomp va=0x1402b4e20 symbol=Chroma_AllocateFrames_1402B4E20 status=cleaned name=Chroma_AllocateFrames subsys=engine_core
extern "C" DECOMP_NOINLINE void Chroma_AllocateFrames_1402B4E20(ChromaSequence *__restrict sequence, float duration, int rate)
{
    int count = int(Floor_141201848(rate * duration + 0.5f));
    sequence->count = count;
    sequence->rate = rate;
    sequence->duration = float(count) / rate;
    sequence->frames = new ChromaFrame[count];
}
