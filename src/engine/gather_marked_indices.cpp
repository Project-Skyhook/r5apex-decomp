#include "tier0/platform.h"
#include <cassert>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
struct IndexArray
{
    u16* data;
    s64 capacity, growSize;
    int count;
};
struct Record
{
    byte reserved[12];
    u8 flags;
};
struct Entry
{
    void* key;
    Record* record;
    u64 reserved;
};
struct Entries
{
    void* methods;
    Entry* data;
    byte reserved[16];
    int count;
    byte pad[0xc4];
    IndexArray indices;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Error_140464C60(const char*, ...);
extern "C" void UtlMemGrow_1401ea950(IndexArray*, s64);

static FORCEINLINE void EnsureCapacity(IndexArray& array, s64 count)
{
    const s64 oldCapacity = array.capacity;
    if (oldCapacity >= count)
        return;
    if (array.growSize < 0)
        Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", count, oldCapacity);
    u16* data = array.data;
    union { Allocator* allocator; u64 addressBits; };
    allocator = g_Allocator_14D40B538;
    array.capacity = count;
    if (data)
    {
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            data = array.data;
            count = array.capacity;
            g_Allocator_14D40B538 = allocator;
        }
        array.data = static_cast<u16*>(allocator->Reallocate(data, count * sizeof(u16)));
    }
    else
    {
        size_t bytes = count * sizeof(u16);
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        array.data = static_cast<u16*>(allocator->Allocate(bytes));
    }
}
}

// @decomp va=0x1401ed020 symbol=GatherMarkedIndices_1401ED020 status=cleaned name=GatherMarkedIndices subsys=engine_core
extern "C" DECOMP_NOINLINE void GatherMarkedIndices_1401ED020(Entries* entries)
{
    int marked = 0;
    for (s64 i = 0; i < entries->count; ++i)
    {
        const Record* record = entries->data[i].record;
        if (record && (record->flags & 8))
            ++marked;
    }
    IndexArray& indices = entries->indices;
    EnsureCapacity(indices, marked);
    assert(!marked || indices.data);
    union { int i; unsigned rawIndex; };
    for (i = 0; i < entries->count; ++i)
    {
        const Record* record = entries->data[i].record;
        if (record && (record->flags & 8))
        {
            const int index = indices.count;
            const s64 required = s64(index + 1) - indices.capacity;
            if (required > 0)
                UtlMemGrow_1401ea950(&indices, required);
            assert(indices.data);
            ++indices.count;
            indices.data[index] = u16(i);
        }
    }
}
