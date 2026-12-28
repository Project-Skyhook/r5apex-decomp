#pragma once
#include "tier0/platform.h"

namespace BufferCleanup
{
// CUtlMemory uses a negative grow size for externally owned storage.
struct Buffer
{
    void* data;
    u64 allocationCount;
    s64 growSize;
};

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* data) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void Purge(Buffer& buffer)
{
    if (buffer.growSize < 0)
        return;

    void* data = buffer.data;
    if (data)
    {
        IMemAlloc* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            data = buffer.data;
            g_pMemAlloc = allocator;
        }
        allocator->Free(data);
        buffer.data = nullptr;
    }
    buffer.allocationCount = 0;
}
}

namespace ContainerPurge
{
template<class Index>
struct Tree
{
    void* compare;
    BufferCleanup::Buffer memory;
    Index root;
    Index count;
    Index freeHead;
    Index lastAllocated;
};
}
