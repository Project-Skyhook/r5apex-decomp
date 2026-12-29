// Server entity list storage growth helper.
#include <intrin.h>

namespace
{
struct Entity;
struct EntityList
{
    Entity** memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Entity** Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Entity** Reallocate(Entity** memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntityList g_EntityList_165C56A00;

static __forceinline void Grow(EntityList& list, long long amount)
{
    if (list.growSize < 0)
        return;

    unsigned __int64 result;
    long long requested = amount + list.capacity;
    long long capacity = list.capacity;
    if (list.growSize)
    {
        capacity = requested - 1;
        capacity -= capacity % list.growSize;
        _addcarry_u64(0, capacity, list.growSize, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 4;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Reallocate(list.memory, list.capacity * sizeof(Entity*));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Entity*);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140e7d1f0 symbol=GrowEntityLists_140E7D1F0 status=cleaned name=GrowEntityLists subsys=server_and_world
extern "C" void GrowEntityLists_140E7D1F0(void*, int count)
{
    EntityList& list = g_EntityList_165C56A00;
    long long amount = list.count + count - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    list.count += count;
}
