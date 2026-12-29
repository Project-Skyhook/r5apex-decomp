// Source Engine tier0: Heap_MallInfo implementation.
#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct MallInfo
{
    size_t arena, ordblks, smblks, hblks, hblkhd;
    size_t usmblks, fsmblks, uordblks, fordblks, keepcost;
};

struct Chunk
{
    size_t prevFoot;
    size_t head;
};

struct Segment
{
    byte* base;
    size_t size;
    Segment* next;
};

struct Heap
{
    byte pad0[16];
    size_t topSize;
    byte pad1[16];
    Chunk* top;
    byte bins[0x328];
    size_t footprint;
    size_t maxFootprint;
    unsigned flags;
    alignas(8) byte lock[24];
    Segment first;
};
static_assert(offsetof(Heap, first) == 0x388, "Heap segment offset");
extern "C" size_t g_Magic_167F4F518;
extern "C" int InitParams_1404696E0();
extern "C" void Lock_1401E2FB0(void*);
extern "C" void Unlock_1401E30A0(void*);
}

// @decomp va=0x1404697f0 symbol=Heap_MallInfo status=cleaned name=Heap_MallInfo subsys=engine_core
extern "C" DECOMP_NOINLINE MallInfo Heap_MallInfo(Heap* heap)
{
    MallInfo result = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    if ((!g_Magic_167F4F518 && InitParams_1404696E0()) || (heap->flags & 2))
        Lock_1401E2FB0(heap->lock);
    if (heap->top)
    {
        size_t count = 1;
        size_t available = heap->topSize + 80;
        size_t total = available;
        for (Segment* seg = &heap->first; seg; seg = seg->next)
        {
            size_t offset = reinterpret_cast<size_t>(seg->base) & 15;
            byte* p = seg->base + (offset == 0 ? 0 : (16 - offset) & 15);
            while (p >= seg->base && p < seg->base + seg->size)
            {
                Chunk* chunk = reinterpret_cast<Chunk*>(p);
                if (chunk == heap->top || chunk->head == 11)
                    break;
                size_t size = chunk->head & ~size_t(7);
                total += size;
                if (!(chunk->head & 2))
                {
                    ++count;
                    available += size;
                }
                p += size;
            }
        }
        result.arena = total;
        result.ordblks = count;
        result.hblkhd = heap->footprint - total;
        result.usmblks = heap->maxFootprint;
        result.uordblks = heap->footprint - available;
        result.fordblks = available;
        result.keepcost = heap->topSize;
    }
    if (heap->flags & 2)
        Unlock_1401E30A0(heap->lock);
    return result;
}
