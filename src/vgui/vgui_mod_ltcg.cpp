// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from zq2e_center.cpp ---
namespace src_m0 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad[0x240 - 8];
        void (*Update)(Panel*, bool, bool);
        byte more[0x788 - 0x248];
        void (*GetContentSize)(Panel*, int&, int&);
        byte gap[0x978 - 0x790];
        void (*GetClientArea)(Panel*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x3c8 - 8];
    Panel* label;
    byte gap[0x18];
    Panel* owner;
    byte flags;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
};
struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPos)(Input*, int&, int&);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
extern "C" Input* Input_14D40B3B8;
extern "C" Surface* Surface_14D40B3B0;
extern "C" void Layout_1404A6860(Panel*);
extern "C" void SetPos_1404C37E0(Panel*, int, int);
}

// @decomp va=0x1404be270 symbol=PerformLayout_1404BE270 status=cleaned name=vgui::GuiMessageBox::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404BE270(Panel* self, int)
{
    Layout_1404A6860(self);
    int w, h;
    self->label->methods->GetContentSize(self->label, w, h);
    self->label->SetSize(w, h);
    w += 100;
    h += 100;
    self->SetSize(w, h);

    struct Metrics
    {
        int mouseX, panelH, mouseY, screenW, screenH;
    } m;

    if (self->flags & 2)
    {
        int pw;
        Input_14D40B3B8->methods->GetCursorPos(Input_14D40B3B8, m.mouseX, m.mouseY);
        self->methods->Update(self, true, false);
        self->GetSize(pw, m.panelH);
        Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, m.screenW, m.screenH);
        int x = m.mouseX - pw / 2;
        int y = m.mouseY - m.panelH / 2;
        if (x + pw > m.screenW) x = m.screenW - pw;
        if (y + _mm_cvtsi128_si32(_mm_cvtsi32_si128(m.panelH)) > m.screenH) y = m.screenH - m.panelH;
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        self->SetPos(x, y);
        return;
    }
    else if (self->owner)
    {
        int pw;
        self->owner->GetPos(m.mouseY, m.screenH);
        self->owner->GetSize(m.screenW, pw);
        self->SetPos(m.mouseY + (m.screenW - w) / 2, m.screenH + (pw - h) / 2);
        return;
    }
    else
    {
        int pw;
        Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, m.screenH, pw);
        SetPos_1404C37E0(self, (m.screenH - w) / 2, (pw - h) / 2);
    }
}
} // namespace src_m0

// --- Merged from zq2e_col_size.cpp ---
namespace src_m1 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[4];
        void (*Repaint)(Panel*);
        void* slots1[66];
        void (*InvalidateLayout)(Panel*, bool, bool);
    }* methods;
};

struct Column
{
    Panel* header;
    int minimumWidth;
    int maximumWidth;
    byte reserved[0x68];
};
static_assert(sizeof(Column) == 0x78, "ListPanel column size");

struct ListPanel : Panel
{
    byte reserved[0x280];
    Column* columns;
    byte reserved2[0x40];
    byte* columnOrder;
    byte reserved3[0x10];
    int columnCount;
    int reserved4;
    int resizeColumn;
    byte reserved5[0x84];
    Panel* scrollBar;
};

struct PanelManager
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void GetPosition(void*, int&, int&) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void SetSize(void*, int, int) = 0;
    virtual void GetSize(void*, int&, int&) = 0;
};

extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE void GetSize(Panel* panel, int& width, int& height)
{
    auto manager = g_PanelManager_14D40B358;
    manager->GetSize(panel->methods->Handle(panel), width, height);
}
}

// @decomp va=0x1404b4fb0 symbol=ListPanel_ResizeColumn_1404B4FB0 status=cleaned name=vgui::ListPanel::ResizeColumn subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ResizeColumn_1404B4FB0(ListPanel* panel, int index, int delta)
{
    auto order = panel->columnOrder;
    auto first = g_PanelManager_14D40B358;
    panel->resizeColumn = index;
    auto& column = panel->columns[order[index]];
    auto header = column.header;
    int width, height;
    reinterpret_cast<PanelManager*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(first))))->GetSize(header->methods->Handle(header), width, height);
    width += delta;
    if (width < column.minimumWidth)
        width = column.minimumWidth;
    if (width > column.maximumWidth)
        width = column.maximumWidth;

    int panelWidth, panelHeight;
    GetSize(panel, panelWidth, panelHeight);
    int headerX, headerY;
    auto manager = g_PanelManager_14D40B358;
    manager->GetPosition(header->methods->Handle(header), headerX, headerY);

    int remainingWidth = 0;
    for (int i = index + 1; i < panel->columnCount; ++i)
        remainingWidth += panel->columns[panel->columnOrder[i]].minimumWidth;

    int scrollWidth, scrollHeight;
    GetSize(panel->scrollBar, scrollWidth, scrollHeight);
    panelWidth += -2 - scrollWidth - remainingWidth - headerX;
    if (width > panelWidth)
        width = panelWidth;
    const int currentWidth = width;
    const int currentHeight = height;
    manager = g_PanelManager_14D40B358;
    manager->SetSize(header->methods->Handle(header), currentWidth, currentHeight);
    header->methods->InvalidateLayout(header, false, false);
    panel->methods->InvalidateLayout(panel, false, false);
    panel->methods->Repaint(panel);
}
} // namespace src_m1

// --- Merged from zq2e_context_nodes.cpp ---
namespace src_m2 {
// VGUI: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = int;
template<unsigned Size>
struct ListNode
{
    unsigned char value[Size - 8];
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
template<unsigned Size>
struct List
{
    using Node = ListNode<Size>;
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

template<unsigned Size>
static __forceinline void Grow(List<Size>& list)
{
    using Node = ListNode<Size>;
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = (31 + Size) / Size;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        list.memory = static_cast<Node*>(g_Allocator_14D40B538->Reallocate(list.memory, list.capacity * sizeof(Node)));
    }
    else
    {
        unsigned long long bytes = capacity * sizeof(Node);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        list.memory = static_cast<Node*>(g_Allocator_14D40B538->Allocate(bytes));
    }
}

extern "C" int g_FailedGrowth_1696CC9CC;
extern "C" int g_InvalidNode_1696CC9D0;
extern "C" int g_FailedGrowth_1696CCCA8;
extern "C" int g_InvalidNode_1696CCCB8;

// @decomp va=0x1404d7790 symbol=AllocatePanelListNode_1404D7790 status=cleaned name=AllocatePanelListNode subsys=vgui_and_input
extern "C" Index AllocatePanelListNode_1404D7790(List<24>* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CC9CC < 10)
                    ++g_FailedGrowth_1696CC9CC;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CC9D0 < 10)
                ++g_InvalidNode_1696CC9D0;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    auto& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}

// @decomp va=0x14052e410 symbol=AllocateInputContextNode_14052E410 status=cleaned name=AllocateInputContextNode subsys=vgui_and_input
extern "C" Index AllocateInputContextNode_14052E410(List<0x5e0>* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CCCA8 < 10)
                    ++g_FailedGrowth_1696CCCA8;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCCB8 < 10)
                ++g_InvalidNode_1696CCCB8;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    auto& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}
} // namespace src_m2

// --- Merged from zq2e_drag_add.cpp ---
namespace src_m3 {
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
} // namespace src_m3

// --- Merged from zq2e_drag_data.cpp ---
namespace src_m4 {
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
} // namespace src_m4

// --- Merged from zq2e_handle_table.cpp ---
namespace src_m5 {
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
} // namespace src_m5

// --- Merged from zq2e_panel_scheme.cpp ---
namespace src_m6 {
namespace
{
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
template<class T>
struct List {
    T* data = nullptr;
    s64 capacity = 0;
    int count = 0;
    FORCEINLINE ~List()
    {
        if (data)
            Memory()->Free(data);
    }
    FORCEINLINE void Append(const T& value)
    {
        int index = count;
        s64 needed = count + 1;
        if (needed - capacity > 0)
        {
            s64 previous = capacity;
            if (!previous)
                previous = 32 / sizeof(T);
            while (previous < needed)
                previous *= 2;
            capacity = previous;
            if (capacity < needed)
            {
                if (capacity == 0 && needed < 0)
                    capacity = -1;
                else
                    while (capacity < needed)
                        capacity = (capacity + needed) / 2;
            }
            if (data)
                data = static_cast<T*>(Memory()->Reallocate(data, capacity * sizeof(T)));
            else
            {
                size_t bytes = capacity * sizeof(T);
                data = static_cast<T*>(Memory()->Allocate(bytes));
            }
        }
        ++count;
        data[index] = value;
    }
};
struct Symbol {
    u16 index;
    FORCEINLINE const char* String() const;
};
struct Entry {
    u16 links[4];
    u16 pool, offset;
};
extern "C" Entry* entries_141F0A878;
extern "C" char** buffers_141F0A8B0;
FORCEINLINE const char* Symbol::String() const
{
    if (index == 0xffff)
        return "";
    const auto& entry = entries_141F0A878[index];
    return buffers_141F0A8B0[entry.pool] + 18 + entry.offset;
}
struct Scheme {
    struct Methods {
        void* slots[5];
        int* (*Color)(Scheme*, int*, const char*, int);
    }* methods;
};
struct Manager {
    struct Methods {
        void* slots[9];
        Scheme* (*Lookup)(Manager*, int);
    }* methods;
};
struct Color {
    const char* name;
    int* value;
    int overrideValue;
    Symbol key;
    bool changed;
};
struct Panel {
    struct Methods {
        void* slots[26];
        int (*SchemeID)(Panel*);
        void* pad[8];
        void* (*Get)(Panel*);
        void* next[58];
        void (*Apply)(Panel*, Scheme*);
    }* methods;
    byte pad[0x90];
    u32 flags;
    byte space[0x24];
    Color* colors;
    byte data[16];
    int count;
};
static FORCEINLINE Color& ColorAt(Panel* panel, int offset)
{
    return *reinterpret_cast<Color*>(offset + u64(panel->colors));
}

extern "C" Manager* schemes_14D40B3A8;
extern "C" void Update_1404CF5C0(Panel*, void*);
extern "C" void Panel_UpdateSibling_1404C9710(Panel*);
}

// @decomp va=0x1404c9a80 symbol=Panel_ApplyScheme_1404C9A80 status=cleaned name=vgui::Panel::PerformApplySchemeSettings subsys=vgui_and_input
extern "C" void Panel_ApplyScheme_1404C9A80(Panel* self)
{
    if (byte(self->flags >> 9) & 1)
        Update_1404CF5C0(self, self->methods->Get(self));
    if (!(byte(self->flags >> 8) & 1))
        return;
    auto manager = schemes_14D40B3A8;
    auto scheme = manager->methods->Lookup(manager, self->methods->SchemeID(self));

    List<int> saved;
    for (int i = 0, offset = 0; i < self->count; ++i, offset += sizeof(Color))
        saved.Append(*ColorAt(self, offset).value);

    self->methods->Apply(self, scheme);

    for (int i = 0, offset = 0; i < self->count; ++i, offset += sizeof(Color))
    {
        auto& color = ColorAt(self, offset);
        if (ColorAt(self, offset).changed)
        {
            int result;
            unsigned resolved;
            if (color.key.index != 0xffff)
            {
                resolved = _mm_cvtsi128_si32(_mm_cvtsi32_si128(
                    *scheme->methods->Color(scheme, &result, color.key.String(), *color.value)));
            }
            else
            {
                resolved = color.overrideValue;
            }
            u64 address;
            _addcarry_u64(0, 0, u64(color.value), &address);
            *reinterpret_cast<int*>(address) = _mm_cvtsi128_si32(_mm_cvtsi32_si128(resolved));
        }
    }
    for (int i = 0, offset = 0; i < self->count; ++i, offset += sizeof(Color))
        if (ColorAt(self, offset).changed)
            *ColorAt(self, offset).value = saved.data[i];

    Panel_UpdateSibling_1404C9710(self);
}
} // namespace src_m6

// --- Merged from zq2e_remove_panel.cpp ---
namespace src_m7 {
namespace {
struct KeyValues;
struct Client {
    struct Methods {
        void* slots[5];
        void (*Repaint)(Client*);
        void* slots6[7];
        void (*InternalFocusChanged)(Client*, bool);
        void* slots14[4];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[6];
        bool (*IsPopup)(Panel*);
        void* slots7[38];
        Panel* (*GetParent)(Panel*);
        void* slots46[2];
        bool (*HasParent)(Panel*, Panel*);
        const char* (*Name)(Panel*);
        void* slots50[2];
        void (*SendMessage)(Panel*, KeyValues*, Panel*);
        void* slots53[3];
        bool (*IsMouseInputEnabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    Panel* root;
    byte pad[0x4f8];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x1a];
    u16 flags;
    int reserved;
    Panel* subtree;
    Panel* listener;
    Panel** listeners;
    s64 capacity, grow;
    int count;
    byte pad4a[0x4c];
    int current;
    int next;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x10];
    int first;
    byte gap[0x2c];
    int debug;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[16];
        void (*DPrintf)(VGui*, const char*, ...);
        void* slots17[6];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

extern "C" void (*OnFocusChanged_14D410968)(Panel*, Panel*);
extern "C" void SetCapture_14051D730(Input*, Panel*);

static FORCEINLINE void Remove(InputContext& context, Panel* panel)
{
    int index = -1;
    for (int i = 0; i < context.count; ++i)
    {
        if (context.listeners[i] == panel)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
        return;
    int n = context.count;
    s64 move = n - index - 1;
    if (move > 0)
    {
        memmove(&context.listeners[index], &context.listeners[index + 1], move * sizeof(Panel*));
        n = context.count;
    }
    context.count = n - 1;
}

// @decomp va=0x14051c860 symbol=RemovePanel_14051C860 status=cleaned name=vgui::Input::RemovePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RemovePanel_14051C860(Input* self, Panel* panel, InputContext* context)
{
    auto& ctx = *context;
    if (ctx.keyFocus == panel)
    {
        if (self->debug > 0)
            vgui_1641E5740.methods->DPrintf(&vgui_1641E5740, "removing kb focus %s\n",
                ctx.keyFocus ? ctx.keyFocus->methods->Name(ctx.keyFocus) : "(no name)");
        ctx.keyFocus = nullptr;
        if (OnFocusChanged_14D410968)
            OnFocusChanged_14D410968(panel, nullptr);
    }
    if (ctx.over == panel)
        ctx.over = nullptr;
    if (ctx.previous == panel)
        ctx.previous = nullptr;
    if (ctx.focus == panel)
        ctx.focus = nullptr;
    if (ctx.capture == panel)
    {
        SetCapture_14051D730(self, nullptr);
        ctx.capture = nullptr;
    }
    if (ctx.modal == panel)
        self->Current()->modal = nullptr;
    if (ctx.listener == panel)
        ctx.listener = nullptr;
    if (ctx.subtree == panel)
    {
        ctx.subtree = nullptr;
        ctx.flags = 0;
    }
    Remove(ctx, panel);
}
} // namespace src_m7
