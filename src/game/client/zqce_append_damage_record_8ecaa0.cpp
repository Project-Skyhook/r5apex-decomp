// Client entities: appends a damage record with CUtlVector growth.
#include <intrin.h>

namespace
{
#pragma pack(push, 4)
struct Record
{
    char prefix[0x10c];
    long long flags;
    int reserved;
    void* data;
};
#pragma pack(pop)
static_assert(sizeof(Record) == 0x120, "Damage record size");
struct DamageList
{
    Record* memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Record* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Record* Reallocate(Record* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" DamageList g_DamageList_164C68CE0;

static __forceinline void Grow(DamageList& list, long long amount)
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
            capacity = 1;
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
        list.memory = allocator->Reallocate(list.memory, list.capacity * sizeof(Record));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Record);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}


// @decomp va=0x1408ecaa0 symbol=AppendDamageRecord_1408ECAA0 status=cleaned name=AppendDamageRecord subsys=client_entities
extern "C" int AppendDamageRecord_1408ECAA0()
{
    DamageList& list = g_DamageList_164C68CE0;
    int index = list.count;
    long long amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    Record& record = list.memory[index];
    record.data = nullptr;
    record.flags = 0;
    return index;
}
