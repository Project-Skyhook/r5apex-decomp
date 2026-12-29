// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
};

struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    size_t peak;
    unsigned flags;
    char padding[4];
    char lock[24];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" size_t g_Magic_167F4F510;
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

extern "C" int Init_1404696E0();
extern "C" void InitTop_140469990(Heap*, void*, size_t);
extern "C" void AddSegment_140469FD0(Heap*, char*, size_t, unsigned);
extern "C" void* PrependAlloc_140469BB0(Heap*, char*, char*, size_t);
extern "C" size_t g_Threshold_167F4F528;
extern "C" size_t g_Granularity_167F4F520;
extern "C" Heap g_Heap_1641E4A00;
extern "C" __declspec(dllimport) void* VirtualAlloc(void*, size_t, unsigned, unsigned);
extern "C" __declspec(noinline) void InitBins_1404699D0(Heap* heap)
{
    for (int i = 0; i < 32; ++i)
    {
        Chunk* bin = reinterpret_cast<Chunk*>(&heap->bins[i * 2]);
        bin->next = bin->prev = bin;
    }
}
static FORCEINLINE void Grow(Heap* heap, size_t length)
{
    size_t total = heap->footprint + length;
    heap->footprint = total;
    if (total > heap->peak)
        heap->peak = total;
}

// @decomp va=0x14046a2b0 symbol=SystemAlloc_14046A2B0 status=matched name=sub_14046a2b0 subsys=engine_core
extern "C" void* SystemAlloc_14046A2B0(Heap* heap, size_t size)
{
    Init_1404696E0();
    if ((heap->flags & 1) && size >= g_Threshold_167F4F528)
    {
        size_t length = (size + 62 + g_Granularity_167F4F520) & ~(g_Granularity_167F4F520 - 1);
        if (length > size)
        {
            char* base = static_cast<char*>(VirtualAlloc(nullptr, length, 0x3000, 4));
            if (base && base != reinterpret_cast<char*>(-1))
            {
                size_t low = size_t(base) & 15;
                size_t skip = low == 0 ? 0 : (-low & 15);
                size_t span = length - skip - 32;
                Chunk* p = reinterpret_cast<Chunk*>(size_t(base) + _mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)(skip))));
                p->prevSize = skip | 1;
                p->head = span | 2;
                Offset(p, span)->prevSize = g_Magic_167F4F510 ^ size_t(heap);
                Offset(p, span)->head = 11;
                Offset(p, span)->next = nullptr;
                if (base < heap->least)
                    heap->least = base;
                Grow(heap, length);
                if (&p->next)
                    return &p->next;
            }
        }
    }
    size_t length = (size + 80 + g_Granularity_167F4F520) & ~(g_Granularity_167F4F520 - 1);
    if (length <= size)
        return nullptr;
    char* base = static_cast<char*>(VirtualAlloc(nullptr, length, 0x3000, 4));
    if (!base || base == reinterpret_cast<char*>(-1))
        return nullptr;
    Grow(heap, length);
    if (!heap->top)
    {
        heap->segment.base = base;
        heap->magic = g_Magic_167F4F510;
        heap->least = base;
        heap->segment.size = length;
        heap->segment.flags = 1;
        heap->checks = 255;
        InitBins_1404699D0(heap);
        if (heap == &g_Heap_1641E4A00)
            InitTop_140469990(heap, base, length - 80);
        else
        {
            Chunk* self = reinterpret_cast<Chunk*>(reinterpret_cast<char*>(heap) - 16);
            char* start = reinterpret_cast<char*>(Offset(self, self->head & ~size_t(7)));
            InitTop_140469990(heap, start, length - (start - base) - 80);
        }
    }
    else
    {
        Segment* seg = &heap->segment;
        while (seg && base != seg->base + seg->size)
            seg = seg->next;
        if (seg && !(seg->flags & 8) && (seg->flags & 1) && reinterpret_cast<char*>(heap->top) >= seg->base && reinterpret_cast<char*>(heap->top) < seg->base + seg->size)
        {
            seg->size += length;
            InitTop_140469990(heap, heap->top, heap->topSize + length);
        }
        else
        {
            if (base < heap->least)
                heap->least = base;
            seg = &heap->segment;
            while (seg && seg->base != base + length)
                seg = seg->next;
            if (seg && !(seg->flags & 8) && (seg->flags & 1))
            {
                char* old = seg->base;
                seg->size += length;
                seg->base = base;
                return PrependAlloc_140469BB0(heap, base, old, size);
            }
            AddSegment_140469FD0(heap, base, length, 1);
        }
    }
    if (size >= heap->topSize)
        return nullptr;
    Chunk* p = heap->top;
    size_t remainder = heap->topSize -= size;
    Chunk* rest = heap->top = Offset(p, size);
    rest->head = remainder | 1;
    p->head = size | 3;
    rest->prevSize = g_Magic_167F4F510 ^ size_t(heap);
    return &p->next;
}
