#include "tier0/pointer_bits.h"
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
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

struct Panel;
struct Picks
{
    Panel** data;
    s64 capacity, grow;
    int count;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nAllocationCount = prior - prior % nGrowSize + nGrowSize;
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
        s64 nAllocationRequested = num + capacity;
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
        Panel**& storage = data;
        if (storage)
        {
            data = static_cast<Panel**>(Memory()->Reallocate(storage, capacity * sizeof(Panel*)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Panel*);
            data = static_cast<Panel**>(Memory()->Allocate(bytes));
        }
    }

    FORCEINLINE void Add(Panel* panel)
    {
        int index = count;
        s64 extra = s64(index + 1) - capacity;
        if (extra > 0)
            EnsureCapacity(extra);
        ++count;
        data[index] = panel;
    }

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            Memory()->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE ~Picks()
    {
        count = 0;
        Purge();
        Purge();
        _ReadWriteBarrier();
    }
};
struct State
{
    byte reserved[0x18];
    byte items[0x20];
    s64* handles;
    s64 capacity, grow;
    int count;
    byte gap[12];
    s64 target;
};
struct Panel
{
    struct Table
    {
        void* slots[164];
        State* (*Drag)(Panel*);
        void* pad[3];
        void (*Fallback)(Panel*);
        void (*Paint)(Panel*, void*, Picks*);
    }* methods;
};
struct Overlay
{
    struct Table
    {
        void* slots[86];
        void (*Close)(Overlay*);
    }* methods;
    byte padding[0x278];
    s64* data;
    s64 capacity, grow;
    int count;
};
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[45];
        bool (*Visible)(PanelSystem*, void*);
        void* slots46[32];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" VGui* vgui_14D40B3C0;
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

// @decomp va=0x1404D2070 symbol=Drag_Paint_1404D2070 status=cleaned name=vgui::DragOverlay::Paint subsys=vgui_and_input
extern "C" void Drag_Paint_1404D2070(Overlay* self)
{
    int initial = self->count;
    for (int i = initial - 1; i >= 0; --i)
    {
        auto source = Resolve(self->data[i]);
        if (!source)
        {
            s64 remaining = self->count - i - 1;
            if (remaining > 0)
                memmove(&self->data[i], &self->data[i + 1], remaining * sizeof(s64));
            --self->count;
            continue;
        }
        auto targetState = source->methods->Drag(source);
        auto target = Resolve(_mm_cvtsi128_si64(_mm_cvtsi64_si128(targetState->target)));
        if (!target)
        {
            source->methods->Fallback(source);
            continue;
        }
        auto* methods = PointerOps::ThroughCarry(source)->methods;
        Picks picks;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks), _mm_setzero_si128());
        picks.grow = 0;
        picks.count = 0;
        auto* state = PointerOps::ThroughCarry(methods->Drag(source));
        auto items = source->methods->Drag(source)->items;
        int count = state->count;
        for (int j = 0; j < count; ++j)
        {
            if (auto panel = Resolve(state->handles[j]))
                picks.Add(panel);
        }
        target->methods->Paint(target, items, &picks);
    }
    if (!initial)
        self->methods->Close(PointerOps::ThroughSimd(self));
}
