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
extern "C" int live_1641E4F20;
extern "C" int* free_1641E4F48;
extern "C" int available_1641E4F60;
extern "C" int last_1641E4F68;
extern "C" Handle* data_1641E4F28;
extern "C" s64 capacity_1641E4F30;
extern "C" s64 grow_1641E4F38;
extern "C" int count_1641E4F40;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, prior - prior % nGrowSize, nGrowSize, &val);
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

    static FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow_1641E4F38 < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity_1641E4F30, grow_1641E4F38, nAllocationRequested);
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
        capacity_1641E4F30 = nNew;
        if (data_1641E4F28)
            data_1641E4F28 = static_cast<Handle*>(Memory()->Reallocate(data_1641E4F28, capacity_1641E4F30 * sizeof(Handle)));
        else
        {
            size_t bytes = nNew * sizeof(Handle);
            data_1641E4F28 = static_cast<Handle*>(Memory()->Allocate(bytes));
        }
    }
}

// @decomp va=0x14048fe40 symbol=Handle_Alloc_14048FE40 status=cleaned name=vgui::HandleTable::Allocate subsys=vgui_and_input
extern "C" u32 Handle_Alloc_14048FE40()
{
    int index;
    if (available_1641E4F60 > 0)
    {
        last_1641E4F68 = free_1641E4F48[0];
        s64 move = available_1641E4F60 - 1;
        if (move > 0)
            memmove(free_1641E4F48, free_1641E4F48 + 1, move * sizeof(int));
        --available_1641E4F60;
        index = last_1641E4F68;
    }
    else
    {
        index = count_1641E4F40;
        s64 needed = index + 1;
        if (needed - capacity_1641E4F30 > 0)
            EnsureCapacity(needed);
        ++count_1641E4F40;
        auto& entry = data_1641E4F28[index];
        entry.flags = 0;
        entry.value = nullptr;
    }
    _ReadWriteBarrier();
    auto& entry = data_1641E4F28[index];
    entry.flags &= 0x7fffffff;
    entry.value = nullptr;
    ++live_1641E4F20;
    return (entry.flags << 20) | (index & 0xfffff);
}
