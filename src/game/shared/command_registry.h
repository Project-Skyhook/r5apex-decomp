#pragma once
#include <string.h>
#include "tier0/platform.h"
#include "tier1/utlvector.h"

namespace CommandRegistry
{
struct Item { u64 key; void* value; };
using Bucket = CUtlVector<Item>;
struct Registry { void* methods; Bucket* buckets; };
extern "C" u32 Find_1408EB4D0(Bucket**, const Item&);
extern "C" void Delete_14117FCF0(void*, size_t);

template<size_t Size>
static FORCEINLINE void Remove(Registry* self, u64 key)
{
    Item search = {key, nullptr};
    u32 index = Find_1408EB4D0(&self->buckets, search);
    if (index == 0xffffffff)
        return;
    size_t bucket = index >> 16;
    Delete_14117FCF0(self->buckets[bucket][index & 0xffffu].value, Size);
    Bucket& list = self->buckets[bucket];
    int pos = static_cast<u16>(index);
    if (pos < list.m_Size && list.m_Size > 0)
    {
        if (pos != list.m_Size - 1)
            list[pos] = list[list.m_Size - 1];
        --list.m_Size;
    }
}

struct Table
{
    Bucket* buckets;
    s64 capacity;
    s64 grow;
    u32 count;
    u32 pad;
    bool (*equal)(const Item&, const Item&);
    u32 (*hash)(const Item&);
    bool powerOfTwo;
    u32 mask;
};
struct Store { void* methods; Table table; };
extern "C" void Grow_14033FAE0(Bucket*, int);

static FORCEINLINE bool Lookup(Table& table, const Item& search, int* column, int* result)
{
    u32 hash = table.hash(search);
    int bucket = table.powerOfTwo ? hash & table.mask : hash % table.count;
    *column = bucket;
    Bucket& entries = table.buckets[bucket];
    int count = entries.Count();
    int i = 0;
    while (i < count && !table.equal(entries[i], search))
        ++i;
    if (i == count)
        return false;
    *result = i;
    return true;
}

static FORCEINLINE int Append(Bucket& dest, const Item& search)
{
    int pos = dest.Count();
    Grow_14033FAE0(&dest, 1);
    dest[pos] = search;
    return pos;
}

static FORCEINLINE u32 Insert(Table& table, const Item& search)
{
    int bucket;
    int pos = 0;
    if (Lookup(table, search, &bucket, &pos))
        return (static_cast<u32>(bucket) << 16) | pos;
    pos = Append(table.buckets[bucket], search);
    return (static_cast<u32>(bucket) << 16) | pos;
}

static FORCEINLINE Item& At(Table& table, size_t index)
{
    return table.buckets[int(index >> 16)][index & 0xffff];
}

template<size_t Size, bool InitIndex = false>
static FORCEINLINE void* Get(Table& table, u64 key)
{
    Item search = {key, nullptr};
    u32 index = Find_1408EB4D0(&table.buckets, search);
    if (index == 0xffffffff)
    {
        index = Insert(table, search);
        void* value = MemAlloc_Get()->AllocImpl(Size);
        if (InitIndex)
        {
            if (value)
                *static_cast<int*>(value) = -1;
            else
                value = nullptr;
        }
        At(table, index).value = value;
        memset(At(table, index).value, 0, Size);
    }
    return At(table, index).value;
}
}
