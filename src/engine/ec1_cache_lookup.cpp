// Source Engine engine: Lookup implementation.
#include "tier0/platform.h"

namespace
{
struct ItemPool
{
    virtual void Lock() = 0;
    virtual void Slot1() = 0;
    virtual void Unlock() = 0;
    byte reserved[0x10];
    struct Node
    {
        u16 lockCount;
        u16 generation;
        u32 padding;
        void* item;
        u16 previous;
        u16 next;
    }* nodes;
    byte padding[0x4c];
    int count;
};

FORCEINLINE bool IsOccupied(const ItemPool::Node& node, u16 index)
{
    return node.previous != index || node.next == index;
}
}

// @decomp va=0x1401f86a0 symbol=Lookup_1401F86A0 status=cleaned name=Lookup subsys=engine_core
extern "C" DECOMP_NOINLINE void* Lookup_1401F86A0(ItemPool* pool, u64 handle)
{
    pool->Lock();
    u16 generation = u16(u32(handle) >> 16);
    u16 index = u16(handle);
    --index;
    if (index < pool->count && IsOccupied(pool->nodes[index], index) && pool->nodes[index].generation == generation && index != u16(-1))
    {
        void* item = pool->nodes[index].item;
        pool->Unlock();
        if (item)
            return item;
    }
    else
    {
        pool->Unlock();
    }
    return nullptr;
}

