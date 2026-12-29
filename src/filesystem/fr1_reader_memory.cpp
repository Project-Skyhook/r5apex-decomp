// Source Engine filesystem: ReleaseReaderStorage and ReleaseTable implementations.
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

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}
}

// @decomp va=0x14037a710 symbol=ReleaseReaderStorage_14037A710 status=cleaned name=ReleaseReaderStorage subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseReaderStorage_14037A710(void* memory)
{
    if (memory)
    {
        if (!(reinterpret_cast<uintptr_t>(memory) & 15))
        {
            Allocator* allocator = GetAllocator();
            allocator->methods->Free(allocator, memory);
        }
    }
}

// @decomp va=0x14037bc50 symbol=ReleaseTable_14037BC50 status=cleaned name=ReleaseTable subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseTable_14037BC50(void* table)
{
    if (!table)
        return;
    auto* words = static_cast<u32*>(table);
    if (words[-1] != ~words[-2])
        return;
    void* header = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(table) - 16);
    if (header && !(reinterpret_cast<uintptr_t>(header) & 15))
    {
        Allocator* allocator = GetAllocator();
        allocator->methods->Free(allocator, header);
    }
}
