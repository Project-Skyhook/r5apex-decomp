// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

struct Vector { float x, y, z; };
struct Entity { byte reserved[8]; u32 handle; };
struct Record
{
    u32 handle;
    Vector position;
    bool flag;
};

struct Actor
{
    byte reserved[0x5ba8];
    Record* records;
    s64 capacity;
    s64 growth;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize - prior % nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (growth < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, growth, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;

        Record*& storage = records;
        if (storage)
            records = static_cast<Record*>(Memory()->Reallocate(storage, capacity * sizeof(Record)));
        else
        {
            size_t bytes = nNew * sizeof(Record);
            records = static_cast<Record*>(Memory()->Allocate(bytes));
        }
    }
};

// @decomp va=0x140e93fc0 symbol=QueueEntityPosition_140E93FC0 status=cleaned name=QueueEntityPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void QueueEntityPosition_140E93FC0(Actor* actor, Entity* entity, const Vector& position, bool flag)
{
    Record record;
    union { u32 handle; struct { u32 keyIndex:16; u32 serial:16; }; };
    handle = entity ? Index(entity->handle) : ~0u;
    record.handle = handle;
    record.position.x = position.x;
    record.position.y = position.y;
    record.position.z = position.z;
    record.flag = flag;
    int index = actor->count;
    s64 needed = index + 1;
    if (needed - actor->capacity > 0)
        actor->EnsureCapacity(needed);
    ++actor->count;
    Record& out = actor->records[index];
    out.handle = record.handle;
    out.position = record.position;
    out.flag = record.flag;
}
}
