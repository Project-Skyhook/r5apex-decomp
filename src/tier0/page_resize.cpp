#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <string.h>

namespace PageResize
{
struct FreeList
{
    byte pad[0x30];
    unsigned blockSize;
};
struct Page
{
    byte reserved[8];
    FreeList* list;
    byte pad[48];
};
template<int Count>
struct Pool
{
    byte reserved[0x48];
    Page pages[Count];
    size_t base;
};
template<int Count>
struct Heap
{
    FreeList* buckets[128];
    byte pad[0x10c0 - 128 * sizeof(FreeList*)];
    Pool<Count>* pool;
};
extern "C" void* g_Heaps_14D40B940[2];
extern "C" void* TryAllocate_14046C120(void*, size_t);
extern "C" s64 CompactPools_1404615A0();

static FORCEINLINE void* Allocate(size_t bytes)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* result = g_pMemAlloc_14D40B538->AllocImpl(bytes);
    if (!result)
    {
        void*& heap = PointerOps::ThroughSimd(g_Heaps_14D40B940)[bytes < 0x40000 ? 1 : 0];
        if (!TryAllocate_14046C120(PointerOps::ThroughSimd(heap), bytes))
        {
            CompactPools_1404615A0();
            TryAllocate_14046C120(heap, bytes);
        }
    }
    // The fallback calls do not replace the original allocation result.
    return PointerOps::ThroughSimd(result);
}

template<int Count, int Shift, class Release>
static FORCEINLINE void* Resize(Heap<Count>* __restrict heap, void* block, size_t bytes, Release release)
{
    // CStdMemAlloc_Realloc dispatches only live blocks in this pool range.
    // As in CStdMemAlloc::GetSize, an allocated page has an owning free list.
    Pool<Count>* pool = heap->pool;
    size_t page = (reinterpret_cast<size_t>(block) - pool->base) >> Shift;
    FreeList* from = page < Count ? pool->pages[page].list : nullptr;
    FreeList* to = nullptr;
    if (bytes <= 2048)
        to = heap->buckets[unsigned(((bytes ? bytes : 1) - 1) >> 4)];
    if (from == to)
        return block;

    void* result = Allocate(bytes);
    size_t oldSize = from->blockSize;
    if (result)
        memcpy(result, block, bytes < oldSize ? bytes : oldSize);
    else if (bytes < oldSize)
        return block;
    release(from, block);
    return result;
}
}
using namespace PageResize;

extern "C" void ReturnPage_140460670(FreeList*, void*);

// @decomp va=0x14045f280 symbol=HeapB_Realloc_14045F280 status=cleaned name=HeapB_Realloc subsys=engine_core
extern "C" DECOMP_NOINLINE void* HeapB_Realloc_14045F280(Heap<512>* heap, void* block, size_t bytes)
{
    return Resize<512, 16>(heap, PointerOps::ThroughCarry(block), bytes, ReturnPage_140460670);
}

extern "C" void ReturnPage_140460100(FreeList*, void*);

// @decomp va=0x14045f880 symbol=HeapA_Realloc_14045F880 status=cleaned name=HeapA_Realloc subsys=engine_core
extern "C" DECOMP_NOINLINE void* HeapA_Realloc_14045F880(Heap<15360>* heap, void* block, size_t bytes)
{
    return Resize<15360, 14>(heap, PointerOps::ThroughCarry(block), bytes, ReturnPage_140460100);
}
