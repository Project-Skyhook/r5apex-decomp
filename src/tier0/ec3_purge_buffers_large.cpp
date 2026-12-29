// Source Engine tier0: PurgeBuffers implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
static Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Storage
{
    void* memory;
    s64 capacity;
    s64 growSize;
    s64 count;

    FORCEINLINE void Purge()
    {
        count = 0;
        if (growSize < 0)
            return;
        if (memory)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(memory);
            memory = nullptr;
        }
        capacity = 0;
    }
};
}

// @decomp va=0x14044f540 symbol=PurgeBuffers_14044F540 status=cleaned name=PurgeBuffers subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeBuffers_14044F540(Storage* buffers)
{
    buffers[1].Purge();
    buffers[0].Purge();
}
