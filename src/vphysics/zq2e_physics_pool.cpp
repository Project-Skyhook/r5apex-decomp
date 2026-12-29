// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
struct Entry {
    void* value;
    u16 previous, next;
};
struct Pool {
    Entry* data;
    s64 capacity;
    s64 grow;
    byte pad[0x38];
    u16 free, count;
    int allocated;
    Entry* entries;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nAllocationCount;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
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
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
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
        Allocator* allocator = g_MemAlloc_14D40B538;
        capacity = nNew;
        _ReadWriteBarrier();
        Entry* memory = data;
        if (memory)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(allocator->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CCD68;
extern "C" int failed_1696CCD64;

// @decomp va=0x14058ead0 symbol=Pool_Allocate_14058EAD0 status=cleaned name=PhysicsPool_Allocate subsys=physics
extern "C" u16 Pool_Allocate_14058EAD0(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            int count = full_1696CCD68;
            if (count < 10)
                full_1696CCD68 = count + 1;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696CCD64 < 10)
                    ++failed_1696CCD64;
                return 0xffff;
            }
        }
        index = u16(self->allocated++);
    }
    else
    {
        index = self->free;
        self->free = self->data[self->free].next;
    }
    self->data[index].previous = index;
    self->data[index].next = index;
    ++self->count;
    return index;
}
