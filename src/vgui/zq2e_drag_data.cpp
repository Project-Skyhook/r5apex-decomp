// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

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
struct DragInfo;
struct Picks;
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[164];
        void (*Collect)(Panel*, Picks*);
        void (*Prepare)(Panel*, KeyValues*);
    }* methods;
    byte pad[0x28];
    DragInfo* drag;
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
        void* slots[30];
        void (*Show)(PanelSystem*, void*, bool);
        void* slots31[47];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
struct MessageList {
    KeyValues** data;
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
        KeyValues**& storage = data;
        if (storage)
            data = static_cast<KeyValues**>(Memory()->Reallocate(storage, capacity * sizeof(KeyValues*)));
        else
        {
            size_t bytes = nNew * sizeof(KeyValues*);
            data = static_cast<KeyValues**>(Memory()->Allocate(bytes));
        }
    }
    FORCEINLINE void Add(KeyValues* value)
    {
        int index = count;
        s64 needed = count + 1;
        if (needed - capacity > 0)
            EnsureCapacity(needed);
        ++count;
        data[index] = value;
    }
};
struct Handles {
    s64* data;
    byte pad[16];
    int count;
};
struct DragInfo {
    byte pad[0x18];
    MessageList messages;
    Handles handles;
};
struct Picks {
    Panel** data;
    s64 allocationCount;
    s64 grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                Memory()->Free(data);
                data = nullptr;
            }
            allocationCount = 0;
        }
    }

    FORCEINLINE ~Picks()
    {
        count = 0;
        Purge();
        Purge();
    }
};
extern "C" void Grow_1401EE690(Handles*, int);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" VGui* vgui_14D40B3C0;
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

static FORCEINLINE void Add(Handles& list, s64 value)
{
    int index = list.count;
    Grow_1401EE690(&list, 1);
    list.data[index] = _mm_cvtsi128_si64(_mm_cvtsi64_si128(value));
}

static FORCEINLINE s64 Handle(Panel* panel)
{
    if (panel)
    {
        auto vgui = vgui_14D40B3C0;
        return vgui->methods->MakeHandle(vgui, panel->methods->Handle(panel));
    }
    return -1;
}

// @decomp va=0x1404d17d0 symbol=Drag_Init_1404D17D0 status=cleaned name=vgui::Panel::InitDragData subsys=vgui_and_input
extern "C" void Drag_Init_1404D17D0(Panel* self)
{
    if (self->drag->messages.count)
        return;
    Add(self->drag->handles, Handle(self));
    Picks picks;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks), _mm_setzero_si128());
    picks.grow = 0;
    picks.count = 0;
    self->methods->Collect(self, &picks);
    int count = picks.count;
    for (int i = 0; i < count; ++i)
    {
        Panel* panel = picks.data[i];
        if (panel != self)
        {
            union { s64 value; u64 bits; };
            value = Handle(panel);
            Add(self->drag->handles, value);
        }
    }
    count = self->drag->handles.count;
    for (int i = 0; i < count; ++i)
    {
        auto panel = Resolve(self->drag->handles.data[i]);
        if (!panel)
            continue;
        auto message = new KeyValues("DragDrop");
        if (auto key = Find_1404744E0(message, "panel", true))
        {
            key->data = panel;
            *reinterpret_cast<byte*>(&key->type) = 4;
        }
        panel->methods->Prepare(panel, message);
        self->drag->messages.Add(message);
    }
}
