// Source Engine: Allocates aligned raw byte storage through the engine allocator.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void* alloc(size_t) = 0;
    virtual void slot2() = 0;
    virtual void* resize(void*, size_t) = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    return g_allocator_14D40B538;
}

extern "C" __declspec(noreturn) void InvalidParameter_1411BABF4();
}

// @decomp va=0x1401e1650 symbol=AllocateAlignedBytes_1401E1650 status=cleaned name=AllocateAlignedBytes subsys=engine_core
extern "C" DECOMP_NOINLINE void* AllocateAlignedBytes_1401E1650(size_t bytes)
{
    if (bytes >= 4096)
    {
        size_t total = bytes + 39;
        if (total <= bytes)
            total = size_t(-1);
        void* data = GetAllocator()->alloc(total);
        if (!data)
            InvalidParameter_1411BABF4();
        auto* aligned = reinterpret_cast<void**>((reinterpret_cast<size_t>(data) + 39) & ~size_t(31));
        aligned[-1] = data;
        return aligned;
    }
    if (bytes)
        return GetAllocator()->alloc(bytes);
    return nullptr;
}
