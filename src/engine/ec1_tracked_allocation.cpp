// Source Engine engine: AllocateTrackedBlock implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Allocate(size_t) = 0;
};

struct LumpAllocation
{
    void* memory;
    size_t size;
    size_t alignment;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* MemAlloc_Aligned_1401cb0b0(size_t, size_t);
extern "C" u32 g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];
}

// @decomp va=0x14020fb50 symbol=AllocateTrackedBlock_14020FB50 status=cleaned name=AllocateTrackedBlock subsys=engine_core
extern "C" DECOMP_NOINLINE void* AllocateTrackedBlock_14020FB50(void*, size_t size, ptrdiff_t alignment)
{
    const u32 index = g_AllocationCount_16705B9E8++;
    void* memory;
    if (alignment <= 16)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        memory = g_Allocator_14D40B538->Allocate(size);
    }
    else
    {
        memory = MemAlloc_Aligned_1401cb0b0(size, size_t(alignment));
    }
    auto& record = g_Allocations_167043860[index];
    record.alignment = alignment;
    record.size = size;
    record.memory = memory;
    return memory;
}

