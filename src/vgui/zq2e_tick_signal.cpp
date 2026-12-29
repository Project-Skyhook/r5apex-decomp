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
struct Clock {
    struct Table {
        void* a[6];
        int (*Time)(Clock*);
    }* methods;
};
extern "C" Clock clock_141F0AD10;
struct Client {
    struct Table {
        void* a[24];
        const char* (*Name)(Client*);
        const char* (*Class)(Client*);
    }* methods;
};
struct Panel {
    byte pad[0x40];
    Client* client;
};
struct Tick {
    Panel* panel;
    int interval;
    int next;
    char name[64];
};
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
struct Timers {
    byte pad[0x68];
    Tick** data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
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
        Tick**& storage = data;
        if (storage)
            data = static_cast<Tick**>(Memory()->Reallocate(storage, capacity * sizeof(Tick*)));
        else
        {
            size_t bytes = nNew * sizeof(Tick*);
            data = static_cast<Tick**>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x140528860 symbol=AddTick_140528860 status=cleaned name=vgui::CVGui::AddTickSignal subsys=vgui_and_input
extern "C" void AddTick_140528860(Timers* self, Panel* panel, int interval)
{
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        union { Tick* tick; u64 address; };
        tick = self->data[i];
        if (tick->panel == panel)
        {
            tick->interval = interval;
            tick->next = clock_141F0AD10.methods->Time(&clock_141F0AD10) + tick->interval;
            return;
        }
    }
    auto tick = static_cast<Tick*>(Memory()->Allocate(sizeof(Tick)));
    tick->panel = panel;
    tick->interval = interval;
    tick->next = clock_141F0AD10.methods->Time(&clock_141F0AD10) + tick->interval;
    auto name = strlen(panel->client->methods->Name(panel->client)) ?
        panel->client->methods->Name(panel->client) : panel->client->methods->Class(panel->client);
    Copy_1411BD6D0(tick->name, name, _mm_cvtsi128_si64(_mm_cvtsi64_si128(sizeof(tick->name))));
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    self->data[index] = tick;
}
