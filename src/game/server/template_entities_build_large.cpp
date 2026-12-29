// Server template entity list builder and initializer.
#include <intrin.h>
#include <string.h>
#include <stdlib.h>

namespace
{
struct Entity
{
    Entity* next;
};
struct IntList
{
    int* memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Command
{
    int pad;
    int argc;
    char data[0x410];
    const char* argument;
};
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
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntityList g_EntityList_165D2D160;

extern "C" Entity* g_First_14D4ECCD8;
extern "C" IntList g_Indices_165D2CE48;
extern "C" void ClearTemplates_140E7D190();
extern "C" void GrowIndices_1401E9C50(IntList*, long long);

static __forceinline void Grow(EntityList& list, long long amount)
{
    if (list.growSize < 0)
        return;

    unsigned __int64 result;
    _addcarry_u64(0, amount, 0, &result);
    long long requested = result + list.capacity;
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

// @decomp va=0x140e1b8f0 symbol=BuildTemplates_140E1B8F0 status=cleaned name=BuildTemplates subsys=server_and_world
extern "C" void BuildTemplates_140E1B8F0(Command* command)
{
    EntityList& list = g_EntityList_165D2D160;
    list.count = 0;
    ClearTemplates_140E7D190();
    for (Entity* item = g_First_14D4ECCD8; item; item = item->next)
    {
        int index = list.count;
        long long amount = index + 1 - list.capacity;
        if (amount > 0)
            Grow(list, amount);
        ++list.count;
        list.memory[index] = item;
    }

    int count = 100;
    if (command->argc >= 2)
        count = atoi(command->argument);
    IntList& indices = g_Indices_165D2CE48;
    indices.count = 0;
    if (indices.growSize >= 0)
    {
        if (indices.memory)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->Free(indices.memory);
            indices.memory = nullptr;
        }
        indices.capacity = 0;
    }
    indices.count = 0;
    if (count)
    {
        long long amount = count - indices.capacity;
        if (amount > 0)
            GrowIndices_1401E9C50(&indices, amount);
        indices.count += count;
        long long old = indices.count - count;
        if (old > 0 && count > 0)
            memmove(indices.memory + count, indices.memory, old * sizeof(int));
        for (int i = 0; i < count; ++i)
            indices.memory[i] = -1;
    }
}
