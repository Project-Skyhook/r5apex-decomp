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
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
struct Entry
{
    byte data[12];
    u32 first, second;
    u16 state, owner;
    u16 previous, next;
};
struct Pool
{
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
        capacity = nNew;
        _ReadBarrier();
        Entry* memory = data;
        if (memory)
        {
            Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(g_MemAlloc_14D40B538))));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(allocator->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(g_MemAlloc_14D40B538))));
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CDA88;
extern "C" int failed_1696D04F8;

// @decomp va=0x14069b540 symbol=AllocateGroup_14069B540 status=cleaned name=AllocateGroup subsys=client_entities
extern "C" u16 AllocateGroup_14069B540(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            if (full_1696CDA88 < 10)
                ++full_1696CDA88;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696D04F8 < 10)
                    ++failed_1696D04F8;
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
    Entry& entry = self->data[index];
    entry.first = entry.second = 0;
    entry.state = 0;
    entry.owner = 0xffff;
    return index;
}
