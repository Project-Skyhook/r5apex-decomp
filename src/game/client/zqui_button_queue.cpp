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
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Time {
    byte pad[0x10];
    float current;
};
struct Buttons {
    byte pad[0x40];
    int flags[1];
};
struct Button {
    struct Methods {
        void* slots[101];
        void (*Update)(Button*);
    }* methods;
    byte pad[0x3e4];
    int state;
    byte pad2[0xe8];
    int id;
    byte pad3[0x2d0];
    float timestamp;
};
extern "C" Time* time_14171F448;
extern "C" Buttons* buttons_141720698;
extern "C" Button** data_1655B4A78;
extern "C" s64 capacity_1655B4A80;
extern "C" s64 grow_1655B4A88;
extern "C" int count_1655B4A90;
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
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    static FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow_1655B4A88 < 0)
            return;
        s64 nAllocationRequested = capacity_1655B4A80 + num;
        s64 nNew = CalcNewAlloc(capacity_1655B4A80, grow_1655B4A88, nAllocationRequested);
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
        capacity_1655B4A80 = nNew;
        if (data_1655B4A78)
            data_1655B4A78 = static_cast<Button**>(Memory()->Reallocate(data_1655B4A78, capacity_1655B4A80 * sizeof(Button*)));
        else
        {
            size_t bytes = nNew * sizeof(Button*);
            data_1655B4A78 = static_cast<Button**>(Memory()->Allocate(bytes));
        }
    }
}

// @decomp va=0x1409515f0 symbol=Button_Queue_1409515F0 status=cleaned name=HudButton::QueueUpdate subsys=hud_and_rui
extern "C" void Button_Queue_1409515F0(Button* self)
{
    self->timestamp = time_14171F448->current;
    if (!(buttons_141720698->flags[self->id] & 0x100) && self->state != 0x100)
    {
        self->state = 0x100;
        self->methods->Update(self);
    }
    int index = count_1655B4A90;
    s64 extra = index + 1 - capacity_1655B4A80;
    if (extra > 0)
        EnsureCapacity(extra);
    ++count_1655B4A90;
    data_1655B4A78[index] = self;
}
