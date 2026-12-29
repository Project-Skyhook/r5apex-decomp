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
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}
struct DragInfo {
    byte pad[0x70];
    s64 source;
};
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[63];
        bool (*Popup)(Panel*);
        void* slots65[99];
        DragInfo* (*Drag)(Panel*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[110];
        void (*Raise)(Surface*, void*);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
struct Handle { s64 value; };
struct VGui {
    struct Methods {
        void* slots[18];
        Handle (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[30];
        void (*Show)(PanelSystem*, void*, bool);
        void* slots31[47];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
struct HandleList {
    s64* data;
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
        s64*& storage = data;
        if (storage)
            data = static_cast<s64*>(Memory()->Reallocate(storage, capacity * sizeof(s64)));
        else
        {
            size_t bytes = nNew * sizeof(s64);
            data = static_cast<s64*>(Memory()->Allocate(bytes));
        }
    }
    FORCEINLINE void Add(s64 value)
    {
        int index = count;
        s64 needed = count + 1;
        if (needed - capacity > 0)
            EnsureCapacity(needed);
        ++count;
        data[index] = value;
    }
};
struct DragList : Panel {
    byte pad[0x278];
    HandleList entries;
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

static FORCEINLINE void Raise(Panel* panel)
{
    auto surface = surface_14D40B3B0;
    surface->methods->Raise(surface, panel->methods->Handle(panel));
}

// @decomp va=0x1404d24c0 symbol=Drag_Add_1404D24C0 status=cleaned name=vgui::DragList::AddPanel subsys=vgui_and_input
extern "C" void Drag_Add_1404D24C0(DragList* self, Panel* panel)
{
    if (!panel)
        return;
    Panel* source = Resolve(panel->methods->Drag(panel)->source);
    Raise(self);
    if (source && source->methods->Popup(source))
        Raise(source);
    int count = self->entries.count;
    for (int i = 0; i < count; ++i)
        if (Resolve(self->entries.data[i]) == panel)
            return;
    auto vgui = vgui_14D40B3C0;
    self->entries.Add(vgui->methods->MakeHandle(vgui, panel->methods->Handle(panel)).value);
}
