// Source Engine engine: FreeMapLumpAllocations implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct LumpAllocation
{
    void* data;
    size_t size;
    ptrdiff_t alignment;
};
extern "C" unsigned g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];

}

// @decomp va=0x140270210 symbol=FreeMapLumpAllocations_140270210 status=cleaned name=FreeMapLumpAllocations subsys=engine_core
extern "C" DECOMP_NOINLINE void FreeMapLumpAllocations_140270210()
{
    unsigned count = g_AllocationCount_16705B9E8;
    if (count)
    {
        LumpAllocation* entry = g_Allocations_167043860;
        size_t remaining = count;
        do
        {
            if (entry->alignment <= 16)
            {
                Allocator* allocator = GetAllocator();
                allocator->methods->Free(allocator, entry->data);
            }
            else if (entry->data)
            {
                const uintptr_t aligned = reinterpret_cast<uintptr_t>(entry->data) & ~uintptr_t(7);
                void* allocation = reinterpret_cast<void**>(aligned)[-1];
                Allocator* allocator = GetAllocator();
                allocator->methods->Free(allocator, allocation);
            }
            entry->data = nullptr;
            entry->size = 0;
            ++entry;
        } while (--remaining != 0);
    }
    g_AllocationCount_16705B9E8 = 0;
}
