// Source Engine: Allocates aligned BSP lump memory through the engine allocator.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void* alloc(size_t) = 0;
};

struct LumpAllocation
{
    void* data;
    size_t size;
    size_t alignment;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" unsigned g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];
}

// @decomp va=0x14024cbd0 symbol=AllocateLumpMemory_14024CBD0 status=cleaned name=AllocateLumpMemory subsys=engine_core
extern "C" DECOMP_NOINLINE void* AllocateLumpMemory_14024CBD0(int size, int alignment)
{
    ptrdiff_t bytes = size + alignment;
    unsigned index = g_AllocationCount_16705B9E8++;
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    void* data = g_allocator_14D40B538->alloc(bytes);
    memset(data, 0, bytes);
    auto& entry = g_Allocations_167043860[index];
    entry.size = bytes;
    entry.alignment = 16;
    entry.data = data;
    memset(data, 0, bytes);
    int mask = alignment - 1;
    return reinterpret_cast<void*>((reinterpret_cast<size_t>(data) + mask) & ~mask);
}
