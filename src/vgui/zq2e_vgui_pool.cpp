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

static FORCEINLINE Allocator* AllocatorHandle(Allocator* allocator)
{
    return reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(allocator))));
}

struct Entry
{
    u16 flags;
    u16 type;
    void* value;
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
        Allocator* allocator = g_MemAlloc_14D40B538;
        capacity = nNew;
        _ReadWriteBarrier();
        Entry* memory = data;
        if (memory)
        {
            allocator = AllocatorHandle(allocator);
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(AllocatorHandle(allocator)->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            allocator = AllocatorHandle(allocator);
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CC5DC;
extern "C" int failed_1696CC5FC;

// @decomp va=0x140481a00 symbol=Pool_Allocate_140481A00 status=cleaned name=vgui::Pool::Allocate subsys=vgui_and_input
extern "C" u16 Pool_Allocate_140481A00(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            if (full_1696CC5DC < 10)
                ++full_1696CC5DC;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696CC5FC < 10)
                    ++failed_1696CC5FC;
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
    _ReadWriteBarrier();
    self->data[index].next = index;
    ++self->count;
    _ReadWriteBarrier();
    auto& item = self->data[index];
    item.flags = 0;
    item.type = 1;
    item.value = nullptr;
    return index;
}
