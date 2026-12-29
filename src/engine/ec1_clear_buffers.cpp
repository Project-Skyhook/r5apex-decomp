// Source Engine engine: ClearBuffers implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
struct Buffer
{
    u64 capacity;
    u32 count;
    void* memory;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x1401fb480 symbol=ClearBuffers_1401FB480 status=cleaned name=ClearBuffers subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearBuffers_1401FB480(Buffer* buffers)
{
    size_t remaining = 3;
    auto* current = buffers + remaining;
    do
    {
        Allocator* allocator = g_Allocator_14D40B538;
        --current;
        void* data = current->memory;
        --remaining;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->Free(data);
        current->memory = nullptr;
        current->capacity = 0;
        current->count = 0;
    } while (remaining);
}

