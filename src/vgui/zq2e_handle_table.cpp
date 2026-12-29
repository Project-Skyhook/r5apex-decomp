// @decomp-ltcg
#include <intrin.h>
#include <string.h>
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
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Handle {
    u32 flags;
    void* value;
};
struct HandleTable
{
    int live;
    Handle* data;
    s64 capacity, grow;
    int count;
    int* free;
    s64 freeCapacity, freeGrow;
    int available;
    int reserved;
    int last;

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

        Handle*& storage = data;
        if (storage)
            data = static_cast<Handle*>(Memory()->Reallocate(storage, capacity * sizeof(Handle)));
        else
        {
            size_t bytes = nNew * sizeof(Handle);
            data = static_cast<Handle*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x14052d5c0 symbol=Handle_Alloc_14052D5C0 status=cleaned name=vgui::HandleTable::Allocate subsys=vgui_and_input
extern "C" u32 Handle_Alloc_14052D5C0(HandleTable* self)
{
    int index;
    if (self->available > 0)
    {
        int* slots = self->free;
        self->last = slots[0];
        _ReadWriteBarrier();
        s64 move = self->available - 1;
        if (move > 0)
            memmove(slots, slots + 1, move * sizeof(int));
        --self->available;
        _ReadBarrier();
        index = self->last;
    }
    else
    {
        index = self->count;
        s64 needed = index + 1;
        if (needed - self->capacity > 0)
            self->EnsureCapacity(needed);
        ++self->count;
        auto& entry = self->data[index];
        entry.flags = 0;
        entry.value = nullptr;
    }
    _ReadWriteBarrier();
    auto& entry = self->data[index];
    entry.flags &= 0x7fffffff;
    entry.value = nullptr;
    ++self->live;
    return (entry.flags << 20) | (index & 0xfffff);
}
