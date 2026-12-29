// Source Engine game/shared: PurgeOwnedStorage implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void* Reserved4() = 0;
    virtual void Free(void*) = 0;
};
struct Storage
{
    void* memory;
    s64 capacity;
    s64 growSize;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
}

// @decomp va=0x1409c4ae0 symbol=PurgeOwnedStorage_1409C4AE0 status=cleaned name=PurgeOwnedStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PurgeOwnedStorage_1409C4AE0(Storage* __restrict storage)
{
    if (storage->growSize < 0)
        return;

    void* memory = storage->memory;
    if (memory)
    {
        Allocator* allocator = g_MemAlloc_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            g_MemAlloc_14D40B538 = allocator;
        }
        allocator->Free(memory);
        storage->memory = nullptr;
    }
    storage->capacity = 0;
}
