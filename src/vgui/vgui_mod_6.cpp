// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <stdint.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqui_label_wide.cpp ---
namespace src_m0 {
// VGUI: constructs a vgui::Label control and registers its default handlers (wide-string text).


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), bool key = false)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 7 : 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct Color { byte r,g,b,a; };
struct Image
{
    struct Table
    {
        void* slots[5];
        void (*SetColor)(Image*, unsigned);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
};
extern "C" void Prepare_1404AB2C0(Label*);
extern "C" Image* Image_Init_1404FE880(void*, const wchar_t*);
extern "C" void SetText_1404AB7F0(Label*, const wchar_t*, bool);
extern "C" int AddImage_1404AC660(Label*, Image*, int);
extern "C" void Panel_Init_1404C1920(Label*, void*, const char*);
extern "C" Methods g_Methods_14137B380;
extern "C" const char* ClassName_1404AA9A0();
static bool g_MessagesRegistered_1696CC800;
static bool g_AnimationsRegistered_1696CC7F0;
static bool g_VariablesRegistered_1696CC7F4;
static bool g_Text_1696CC7F1, g_Hotkey_1696CC7F2, g_Vars_1696CC7F3;
extern "C" void Text_1404AE3C4();
extern "C" void Hotkey_1404AE3D0();
extern "C" void Vars_1404AE3DC();
}

// @decomp va=0x1404aae00 symbol=Label_Init_1404AAE00 status=cleaned name=Label::Label subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Label* Label_Init_1404AAE00(Label* self, void* parent, const char* name, const wchar_t* text)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14137B380;
    if (!g_MessagesRegistered_1696CC800)
    {
        g_MessagesRegistered_1696CC800 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC7F0)
    {
        g_AnimationsRegistered_1696CC7F0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC7F4)
    {
        g_VariablesRegistered_1696CC7F4 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Text_1696CC7F1, "Label", "SetText", Text_1404AE3C4, true);
    Install(g_Hotkey_1696CC7F2, "Label", "Hotkey", Hotkey_1404AE3D0);
    Install(g_Vars_1696CC7F3, "Label", "DialogVariables", Vars_1404AE3DC, true);
    self->images = nullptr;
    _WriteBarrier();
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->font = nullptr;
    self->style = 0;
    self->target = -1;
    Prepare_1404AB2C0(self);
    void* memory = Memory()->Allocate(0x3c0);
    auto image = memory ? Image_Init_1404FE880(memory, text) : nullptr;
    self->text = image;
    Color color;
    color.r = 0; color.g = 0; color.b = 0; color.a = 0;
    image->methods->SetColor(image, *reinterpret_cast<unsigned*>(&color));
    SetText_1404AB7F0(self, text, false);
    self->index = AddImage_1404AC660(self, self->text, 0);
    return self;
}
} // namespace src_m0

// --- Merged from zqui_layout_children.cpp ---
namespace src_m1 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
    }* methods;
    byte pad[0xe4];
    short left, top, right, bottom;
    byte pad2[6];
    byte corner;
    byte pad3[5];
    byte resize;
};
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[20];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" void BaseLayout_1404C91E0(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE void GetSize(Panel* panel, int& wide, int& tall)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), wide, tall);
}
static FORCEINLINE void GetPos(Panel* panel, int& x, int& y)
{
    auto panels = panels_14D40B358;
    panels->methods->GetPos(panels, panel->methods->Handle(panel), x, y);
}
}

// @decomp va=0x14049ebc0 symbol=Layout_14049EBC0 status=cleaned name=vgui::EditablePanel::PerformLayout subsys=vgui_and_input
extern "C" void Layout_14049EBC0(Panel* self)
{
    BaseLayout_1404C91E0(self);
    int wide, tall;
    GetSize(self, wide, tall);
    for (int i = 0; i < Count(self); ++i)
    {
        Panel* child = Child(self, i);
        if (!child)
            continue;
        int corner = child->corner & 15;
        int resize = child->resize & 15;
        if (corner == 10 && !resize)
            continue;
        int x, y, w, h;
        GetPos(child, x, y);
        GetSize(child, w, h);
        int left = child->left, top = child->top, right = child->right, bottom = child->bottom;
        bool resizeX = resize == 1 || resize == 3;
        bool resizeY = resize == 2 || resize == 3;
        int x2, y2;
        if (corner == 1 || corner == 3)
        {
            x2 = wide + left;
            x = resizeX ? right : x2 - w;
        }
        else
        {
            x = left;
            x2 = resizeX ? wide + right : x + w;
        }
        if (corner == 2 || corner == 3)
        {
            y2 = tall + top;
            y = resizeY ? bottom : y2 - h;
        }
        else
        {
            y = top;
            y2 = resizeY ? tall + bottom : y + h;
        }
        if (x2 < x)
            x2 = x;
        if (y2 < y)
            y2 = y;
        SetBounds_1404C3930(child, x, y, x2 - x, y2 - y);
    }
}
} // namespace src_m1

// --- Merged from zqui_layout_scroll.cpp ---
namespace src_m2 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[7];
        void (*Insets)(Panel*, int&, int&, int&, int&);
        void* slot9[30];
        bool (*Visible)(Panel*);
        void* slot40[22];
        void (*SetEnabled)(Panel*, bool);
        void* slot63[178];
        void (*SetRange)(Panel*, int, int);
        void* slot242;
        void (*SetRangeWindow)(Panel*, int);
        void* slot244[7];
        void (*SetStep)(Panel*, int);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Row { Panel* item; void* data; };
struct List : Panel {
    byte pad[0x288];
    Panel* scroll;
    Row* rows;
    byte pad2[0x48];
    int window;
    int reserved;
    int* order;
    byte pad3[16];
    int count;
};
}
extern "C" PanelSystem* panels_14D40B358;

// @decomp va=0x14050e6c0 symbol=List_LayoutScroll_14050E6C0 status=cleaned name=vgui::List_LayoutScroll subsys=vgui_and_input
extern "C" void List_LayoutScroll_14050E6C0(List* self)
{
    self->scroll->methods->SetEnabled(self->scroll, false);
    self->scroll->methods->SetRangeWindow(self->scroll, self->window);
    int visible = 0;
    const int count = self->count;
    for (int i = 0; i < count; ++i) {
        Panel* item = self->rows[self->order[i]].item;
        if (item->methods->Visible(item)) ++visible;
    }
    self->scroll->methods->SetRange(self->scroll, 0, visible);
    self->scroll->methods->SetStep(self->scroll, 1);
    PanelSystem* system;
    int w, h, l, t, r, b, sw, sh, width, height;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), w, h);
    self->methods->Insets(self, l, r, t, b);
    w -= r;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), sw, sh);
    const int x = w - sw;
    system = panels_14D40B358;
    system->methods->SetPos(system, self->scroll->methods->Handle(self->scroll), x, 1);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), width, height);
    const int scrollHeight = h - t - b;
    system = panels_14D40B358;
    const int scrollWidth = width;
    Panel* scroll = self->scroll;
    PanelSystem* panels = system;
    panels->methods->SetSize(panels, scroll->methods->Handle(scroll), scrollWidth, scrollHeight);
}
} // namespace src_m2

// --- Merged from zqui_list_alloc.cpp ---
namespace src_m3 {
namespace VGuiListAllocation
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

// ---------------------------------------------------------------------------
// CUtlLinkedList<Elem10> node allocation
// ---------------------------------------------------------------------------
struct LinkedIter
{
    u16 index;
    LinkedIter(u16 i) : index(i) {}
};

struct LinkedElem10
{
    u16 m_Data[3];
    u16 m_Previous;
    u16 m_Next;
};
static_assert(sizeof(LinkedElem10) == 10, "elem10");

struct LinkedList10
{
    LinkedElem10* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedIter m_LastAlloc;
    u8 pad_24[4];
    LinkedElem10* m_pElements;

    FORCEINLINE bool valid(const LinkedIter& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedIter next(const LinkedIter& i) const { u16 idx = i.index + 1; return valid(idx) ? LinkedIter(idx) : LinkedIter(0xffff); }
    FORCEINLINE LinkedIter first() const { return valid(0) ? LinkedIter(0) : LinkedIter(0xffff); }

    FORCEINLINE void Grow()
    {
        s64 nGrowSize = m_nGrowSize;
        if (nGrowSize < 0)
            return;
        s64 nNewAlloc = 0;
        s64 nNewSize = m_nAllocationCount + 1;
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nNewAlloc = current - current % nGrowSize + nGrowSize;
        }
        else
        {
            nNewAlloc = m_nAllocationCount;
            if (!nNewAlloc)
                nNewAlloc = (31 + sizeof(LinkedElem10)) / sizeof(LinkedElem10);
            while (nNewAlloc < nNewSize)
                nNewAlloc *= 2;
        }
        if ((u16)nNewAlloc < nNewSize)
        {
            if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
                --nNewAlloc;
            else
            {
                if ((u16)nNewSize != nNewSize)
                    return;
                while ((u16)nNewAlloc < nNewSize)
                    nNewAlloc = (nNewAlloc + nNewSize) / 2;
            }
        }
        m_nAllocationCount = nNewAlloc;
        if (m_pMemory)
            m_pMemory = (LinkedElem10*)GetMemAlloc()->Realloc(m_pMemory, (size_t)m_nAllocationCount * sizeof(LinkedElem10));
        else
        {
            size_t bytes = (size_t)nNewAlloc * sizeof(LinkedElem10);
            m_pMemory = (LinkedElem10*)GetMemAlloc()->Alloc(bytes);
        }
    }
};
static FORCEINLINE u16 LinkedListAllocImpl(LinkedList10* __restrict self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedIter candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            self->Grow();
            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10) ++overflow;
                return 0xFFFF;
            }
        }
        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10) ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }
    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}
extern "C" int g_ListGrowFailures_1696CC5EC, g_ListIndexFailures_1696CC5CC;
} // namespace VGuiListAllocation
using namespace VGuiListAllocation;
// @decomp va=0x1404820f0 symbol=LinkedList10_AllocNode_1404820F0 status=cleaned name=CUtlLinkedList<Elem10>::AllocNode_C subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_1404820F0(LinkedList10* __restrict self)
{
    return LinkedListAllocImpl(self, g_ListGrowFailures_1696CC5EC, g_ListIndexFailures_1696CC5CC);
}
} // namespace src_m3

// --- Merged from zqui_list_columnmenu.cpp ---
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

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int code)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = flags = 0;
        symbolHigh = 0;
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
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "col", true))
        {
            *reinterpret_cast<int*>(&key->data) = code;
            key->type = 2;
        }
    }
};

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Header {
    struct Methods {
        void* slots[240];
        void (*GetText)(Header*, char*, int);
    }* methods;
};
struct Column {
    Header* header;
    byte pad[0x21];
    bool hidden, fixed;
    byte reserved[0x4d];
};
struct List {
    byte pad[0x288];
    Column* columns;
    byte pad2[0x40];
    byte* order;
    byte pad3[16];
    int count;
    byte pad4[0x98];
    byte flags;
};
struct Item {
    byte pad[0x478];
    bool checkable, checked;
};
struct Menu {
    struct Methods {
        void* (*Handle)(Menu*);
        void* slots1[37];
        void (*SetVisible)(Menu*, bool);
        void* slots39[210];
        int (*AddCheckable)(Menu*, const char*, KeyValues*, List*, void*);
        void* slots250[19];
        void (*SetEnabled)(Menu*, int, bool);
    }* methods;
    byte pad[0x290];
    struct Row { Item* item; int prev, next; }* rows;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*GetCursorPos)(Input*, int&, int&);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Input* input_14D40B3B8;
extern "C" Menu* MenuInit_14050C1B0(void*, List*, const char*);
}

// @decomp va=0x1404b55d0 symbol=List_ColumnMenu_1404B55D0 status=cleaned name=vgui::ListPanel::OpenColumnChoiceMenu subsys=vgui_and_input
extern "C" void List_ColumnMenu_1404B55D0(List* self)
{
    if (!(self->flags & 0x20))
        return;
    void* memory = Memory()->Allocate(0x598);
    auto menu = memory ? MenuInit_14050C1B0(memory, self, "ContextMenu") : nullptr;
    int x, y;
    input_14D40B3B8->methods->GetCursorPos(input_14D40B3B8, x, y);
    const int py = y, px = x;
    auto system = panels_14D40B358;
    system->methods->SetPos(system, menu->methods->Handle(menu), px, py);
    for (int i = 0; i < self->count; ++i)
    {
        Column& column = self->columns[self->order[i]];
        char text[128];
        column.header->methods->GetText(column.header, text, sizeof(text));
        auto message = new KeyValues("ToggleColumnVisible", self->order[i]);
        int id = menu->methods->AddCheckable(menu, text, message, self, nullptr);
        Item* item = menu->rows[id].item;
        if (item->checkable)
            item->checked = !column.hidden;
        if (column.fixed)
            menu->methods->SetEnabled(menu, id, false);
    }
    menu->methods->SetVisible(menu, true);
}
} // namespace src_m4

// --- Merged from zqui_list_insert.cpp ---
namespace src_m5 {
// VGui: inserts an entry before a target node in a list.

namespace
{
struct Node
{
    u16 data[3];
    u16 prev, next;
};
struct List
{
    Node* nodes;
    size_t capacity, grow;
    u16 head, tail, free, count, allocated, last;
};

constexpr u16 Invalid = 0xffff;
extern "C" u16 LinkedList10_AllocNode_1404820F0(List*);

static FORCEINLINE bool Linked(List* list, u16 index)
{
    if (index >= u16(list->capacity) || index > list->last)
        return false;
    return list->nodes[index].prev != index;
}

static FORCEINLINE void Unlink(List* list, u16 index)
{
    if (!Linked(list, index))
        return;
    Node* node = &list->nodes[index];
    if (node->prev != Invalid)
        list->nodes[node->prev].next = node->next;
    else
        list->head = node->next;
    if (node->next != Invalid)
        list->nodes[node->next].prev = node->prev;
    else
        list->tail = node->prev;
    node->prev = node->next = index;
    --list->count;
}

static FORCEINLINE void LinkBefore(List* list, u16 before, u16 index)
{
    Unlink(list, index);
    Node* node = &list->nodes[index];
    node->next = before;
    u16 prev;
    if (before == Invalid)
    {
        node->prev = prev = list->tail;
        list->tail = index;
    }
    else
    {
        Node* target = &list->nodes[before];
        node->prev = prev = target->prev;
        target->prev = index;
    }
    if (prev == Invalid)
        list->head = index;
    else
        list->nodes[prev].next = index;
    ++list->count;
}
}

// @decomp va=0x140481bf0 symbol=InsertBefore_140481BF0 status=cleaned name=InsertBefore subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 InsertBefore_140481BF0(List* list, u16 before)
{
    u16 index = LinkedList10_AllocNode_1404820F0(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    return index;
}
} // namespace src_m5

// --- Merged from zqui_list_mouse.cpp ---
namespace src_m6 {
namespace {
struct Row {
    struct Methods {
        void* a[5];
        void (*Repaint)(Row*);
        void* b[9];
        void (*State)(Row*, bool);
        void* c[56];
        void (*Invalidate)(Row*, bool, bool);
    }* methods;
    byte pad[0x340];
    byte selected;
};
struct Entry {
    Row* row;
    int prev, next;
};
struct Vector {
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Remove(int id)
    {
        int index = -1;
        for (int i = 0; i < count; ++i)
        {
            if (data[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            int n = count;
            s64 move = n - index - 1;
            if (move > 0)
            {
                memmove(&data[index], &data[index + 1], move * sizeof(int));
                n = count;
            }
            count = n - 1;
        }
    }
    FORCEINLINE int Find(int id)
    {
        int size = count;
        for (int i = 0; i < size; ++i)
            if (data[i] == id)
                return i;
        return -1;
    }
};
struct List {
    struct Methods {
        void* slots[56];
        void (*Post)(List*, void*);
        void* tail[198];
        void (*Clear)(List*);
        void (*Select)(List*, int);
    }* methods;
    byte pad[0x280];
    Entry* rows;
    unsigned limit;
    byte reserved[12];
    int first;
    byte gap[16];
    int last;
    byte spare[8];
    Vector visible;
    byte space[0x18];
    Vector selection;
    int current, anchor;
    FORCEINLINE int Find(Row* row)
    {
        for (int i = first; i != -1; i = rows[i].next)
            if (rows[i].row == row)
                return i;
        return -1;
    }
    FORCEINLINE bool Valid(int id)
    {
        return unsigned(id) < limit && id <= last && (rows[id].prev != id || rows[id].next == id);
    }
};
struct Input {
    struct Methods {
        void* slots[18];
        bool (*Down)(Input*, int);
    }* methods;
};
extern "C" Input* input_14D40B3B8;
extern "C" void Update_1404B7C00(Row*);
}

struct KeySystem {
    struct Methods {
        void* first;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" void* Init_140472FB0(void*, const char*, const char*, int);
extern "C" void List_Select_1404B9950(List*, int);

// @decomp va=0x1404b9b50 symbol=List_Mouse_1404B9B50 status=cleaned name=vgui::ListPanel::OnItemPressed subsys=vgui_and_input
extern "C" void List_Mouse_1404B9B50(List* self, Row* row, int code)
{
    int id = self->Find(row);
    if (!self->Valid(id))
        return;
    if (code == 109)
    {
        if (self->selection.Find(id) == -1)
        {
            self->methods->Clear(self);
            self->methods->Select(self, id);
        }
        auto memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 0x50);
        auto message = memory ? Init_140472FB0(memory, "OpenContextMenu", "itemID", id) : nullptr;
        self->methods->Post(self, message);
    }
    else if (input_14D40B3B8->methods->Down(input_14D40B3B8, 79) || input_14D40B3B8->methods->Down(input_14D40B3B8, 80))
        List_Select_1404B9950(self, id);
    else if (input_14D40B3B8->methods->Down(input_14D40B3B8, 83) || input_14D40B3B8->methods->Down(input_14D40B3B8, 84))
    {
        if (self->selection.Find(id) == -1)
            self->methods->Select(self, id);
        else
        {
            self->selection.Remove(id);
            if (row->selected)
            {
                row->selected = false;
                Update_1404B7C00(row);
                row->methods->Invalidate(row, false, false);
                row->methods->Repaint(row);
            }
            self->anchor = id;
            self->current = id;
            auto current = self->rows[id].row;
            current->methods->State(current, false);
        }
    }
    else
    {
        self->methods->Clear(self);
        self->methods->Select(self, id);
    }
}
} // namespace src_m6

// --- Merged from zqui_list_remove.cpp ---
namespace src_m7 {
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


struct Vector {
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Remove(int id)
    {
        int index = -1;
        for (int i = 0; i < count; ++i)
        {
            if (data[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            int n = count;
            s64 move = n - index - 1;
            if (move > 0)
            {
                memmove(&data[index], &data[index + 1], move * sizeof(int));
                n = count;
            }
            count = n - 1;
        }
    }
};
struct Node {
    int left, right;
    byte pad[24];
};
struct Tree {
    void* comparator;
    Node* nodes;
    byte pad[0x14];
    int count;
    int free;
};
struct Column {
    byte pad[0x30];
    Tree tree;
    byte pad2[0x18];
};
struct Row {
    byte pad[0x30];
    int* indices;
};
struct Entry {
    Row* row;
    int prev, next;
};
struct List {
    struct Methods {
        void* a[56];
        void (*Post)(List*, KeyValues*);
        void* b[15];
        void (*Invalidate)(List*, bool, bool);
    }* methods;
    byte pad[0x280];
    Column* columns;
    byte pad2[0x20];
    byte* order;
    byte pad3[0x10];
    int count;
    byte pad4[0x2c];
    Entry* rows;
    s64 capacity, grow;
    int head, tail, free, size, allocated, last;
    void* unknown;
    Vector visible;
    byte pad5[0x40];
    Vector selected;

    FORCEINLINE void Unlink(int id)
    {
        bool linked;
        if (unsigned(id) < unsigned(capacity) && id <= last)
            linked = rows[id].prev != id;
        else
            linked = false;
        if (linked) {
            Entry& entry = rows[id];
            if (entry.prev != -1)
                rows[entry.prev].next = entry.next;
            else
                head = entry.next;
            if (entry.next != -1)
                rows[entry.next].prev = entry.prev;
            else
                tail = entry.prev;
            entry.next = id;
            entry.prev = id;
            --size;
        }
    }
};
extern "C" void Unlink_1404B66B0(Tree*, int);
extern "C" void Delete_1404B1430(Entry*, Row*);
}

// @decomp va=0x1404b1530 symbol=List_Remove_1404B1530 status=cleaned name=vgui::ListPanel::RemoveItem subsys=vgui_and_input
extern "C" void List_Remove_1404B1530(List* self, int id)
{
    auto row = self->rows[id].row;
    if (!row)
        return;
    for (int i = 0; i < self->count; ++i) {
        auto index = self->order[i];
        if (index == 255)
            continue;
        auto& tree = self->columns[index].tree;
        int node = row->indices[i];
        if (node != -1) {
            Unlink_1404B66B0(&tree, node);
            tree.nodes[node].left = node;
            tree.nodes[node].right = tree.free;
            --tree.count;
            tree.free = node;
        }
    }
    self->selected.Remove(id);
    self->methods->Post(self, new KeyValues("ItemDeselected"));
    self->visible.Remove(id);
    self->Unlink(id);
    auto entries = self->rows;
    entries[id].next = self->free;
    self->free = id;
    Delete_1404B1430(entries, row);
    self->methods->Invalidate(self, false, false);
}
} // namespace src_m7

// --- Merged from zqui_list_userconfig.cpp ---
namespace src_m8 {
namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[282];
        int (*GetRowHeight)(Panel*, int);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Column
{
    Panel* header;
    byte pad[0x70];
};
struct ListPanel
{
    struct Methods {
        void* slots[255];
        void (*SetColumnVisible)(ListPanel*, int, bool);
    }* methods;
    byte pad[0x280];
    Column* columns;
    byte pad2[0x40];
    byte* order;
    byte pad3[16];
    int count;
    byte pad4[8];
    int lastBarWidth;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" int Format_1401B5A10(char*, int, const char*, ...);
}

// @decomp va=0x1404b5c00 symbol=ListPanel_Config_1404B5C00 status=cleaned name=vgui::ListPanel::ApplyUserConfigSettings subsys=vgui_and_input
extern "C" void ListPanel_Config_1404B5C00(ListPanel* self, KeyValues* config)
{
    self->lastBarWidth = GetInt(config, "lastBarWidth");
    for (int i = 0; i < self->count; ++i)
    {
        char key[64];
        Format_1401B5A10(key, sizeof(key), "%d_hidden", i);
        if (auto value = FindKey_1404744E0(config, key, false))
        {
            const int hidden = ReadInt(value);
            if (hidden == 0)
                self->methods->SetColumnVisible(self, i, true);
            else if (hidden == 1)
                self->methods->SetColumnVisible(self, i, false);
        }
        Format_1401B5A10(key, sizeof(key), "%d_width", i);
        if (auto value = FindKey_1404744E0(config, key, false))
        {
            const int width = ReadInt(value);
            if (width >= 0)
            {
                Panel* header = self->columns[self->order[i]].header;
                auto system = panels_14D40B358;
                int w, h;
                system->methods->GetSize(system, header->methods->Handle(header), w, h);
                const int height = h;
                system->methods->SetSize(system, header->methods->Handle(header), width, height);
            }
        }
    }
}
} // namespace src_m8

// --- Merged from zqui_listview_init.cpp ---
namespace src_m9 {
// VGUI: constructs a vgui::ListViewPanel control and registers its default handlers.


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct ListViewPanel;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, ListViewPanel*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" ScrollBar* ScrollBar_Init_1404E39A0(void*, ListViewPanel*, const char*, bool);
extern "C" int Compare_1404B7DE0(void*, void*);
struct ListViewPanel
{
    Methods* methods;
    byte pad[0x278];
    ScrollBar* bar;
    void* items;
    s64 capacity, grow;
    int head, tail, free, count, allocated, last;
    void* elements;
    void* sorted;
    s64 sortedCapacity, sortedGrow;
    int sortedCount;
    int (*compare)(void*, void*);
    int rowHeight, spacing;
    void* selected;
    s64 selectedCapacity, selectedGrow;
    int selectedCount;
    unsigned colors[2];
    int reserved, unused, current;
    bool multi, focus;
    void* icon;
};
extern "C" void Panel_Init_1404C1920(ListViewPanel*, void*, const char*);
extern "C" Methods g_Methods_14137DAE0;
extern "C" const char* ClassName_1404B7790();
static bool g_MessagesRegistered_1696CC868;
static bool g_AnimationsRegistered_1696CC860;
static bool g_VariablesRegistered_1696CC889;
static bool g_Moved_1696CC869;
extern "C" void Moved_1404BA758();
}

// @decomp va=0x1404b7e90 symbol=ListViewPanel_Init_1404B7E90 status=cleaned name=ListViewPanel::ListViewPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ListViewPanel* ListViewPanel_Init_1404B7E90(ListViewPanel* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = &g_Methods_14137DAE0;
    if (!g_MessagesRegistered_1696CC868)
    {
        g_MessagesRegistered_1696CC868 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ListViewPanel");
        entry->className = ClassName_1404B7790;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC860)
    {
        g_AnimationsRegistered_1696CC860 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ListViewPanel");
        entry->className = ClassName_1404B7790;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC889)
    {
        g_VariablesRegistered_1696CC889 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ListViewPanel");
        entry->className = ClassName_1404B7790;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Moved_1696CC869, "ListViewPanel", "ScrollBarSliderMoved", Moved_1404BA758);
    self->items = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->last = -1;
    _ReadWriteBarrier();
    self->elements = self->items;
    self->head = -1;
    self->tail = -1;
    self->free = -1;
    self->count = 0;
    self->allocated = 0;
    self->sorted = nullptr;
    self->sortedCapacity = 0;
    self->sortedGrow = 0;
    self->sortedCount = 0;
    self->selected = nullptr;
    self->selectedCapacity = 0;
    self->selectedGrow = 0;
    self->selectedCount = 0;
    self->colors[0] = 0;
    self->colors[1] = 0;
    self->compare = Compare_1404B7DE0;
    Allocator* allocator = g_MemAlloc_14D40B538;
    self->rowHeight = 20;
    self->spacing = 0;
    self->multi = false;
    self->focus = false;
    self->icon = nullptr;
    self->current = -1;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    auto memory = allocator->Allocate(0x2c8);
    auto bar = memory ? ScrollBar_Init_1404E39A0(memory, self, "HorizScrollBar", false) : nullptr;
    self->bar = bar;
    bar->methods->SetTarget(bar, self);
    self->bar->methods->Visible(self->bar, false);
    return self;
}
} // namespace src_m9

// --- Merged from zqui_load_fonts.cpp ---
namespace src_m10 {
namespace {
extern "C" const char* Language_140465100();
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" void (*Acquire_1412969C0)(void*);
extern "C" void (*Release_1412969B0)(void*);
extern "C" void* g_LanguageLock_1641E4900;
struct Command
{
    struct Table {
        void* pad[11];
        int (*Find)(Command*, const char*);
    }* methods;
};
extern "C" Command cmd_141F07600;
extern "C" bool started_167208B0D;
static FORCEINLINE void GetLanguage(char* name)
{
    Acquire_1412969C0(&g_LanguageLock_1641E4900);
    auto current = Language_140465100();
    Release_1412969B0(&g_LanguageLock_1641E4900);
    CopyName_1411BD6D0(name, current, 64);
    name[63] = 0;
}
static FORCEINLINE bool HasParam(const char* name)
{
    Command* cmd = &cmd_141F07600;
    if (!started_167208B0D) cmd = nullptr;
    return cmd->methods->Find(cmd, name) != 0;
}

struct KeySystem
{
    struct Table {
        void* pad[4];
        const char* (*Lookup)(KeySystem*, int);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
struct KeyValues
{
    byte pad[3], low;
    byte pad2[0x26];
    u16 high;
    int reserved;
    KeyValues* next;
    KeyValues* child;
    FORCEINLINE const char* Name() {
        return keys_141F105C0.methods->Lookup(&keys_141F105C0, low | (high << 8));
    }
};
struct Fonts
{
    struct Table {
        void* pad[16];
        bool (*Add)(Fonts*, const char*);
        void (*Register)(Fonts*, const char*, const char*);
    }* methods;
};
struct Manager
{
    struct Table {
        void* pad[18];
        Fonts* (*Get)(Manager*);
    }* methods;
    FORCEINLINE Fonts* FontSystem() { return methods->Get(this); }
};
extern "C" Manager manager_141F0ACB0;
struct Scheme
{
    struct Table {
        void* pad[10];
        void (*Reload)(Scheme*, int);
    }* methods;
    byte pad[0x48];
    KeyValues* data;
};
extern "C" void Setup_140524E40(Scheme*, const char*);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* Value_140474AE0(KeyValues*, const char*, const char*);
extern "C" void LoadFont_140525170(Scheme*, const char*, bool);
extern "C" void Scheme_FontChars_140527310(Scheme*, const char*, KeyValues*);
}

// @decomp va=0x140524b10 symbol=LoadFonts_140524B10 status=cleaned name=vgui::Scheme::LoadFonts subsys=vgui_and_input
extern "C" void LoadFonts_140524B10(Scheme* self)
{
    char language[64];
    GetLanguage(language);
    if (HasParam("-tools")) {
        Setup_140524E40(self, language);
        if (auto list = Find_1404744E0(self->data, "BitmapFontFiles", true)) {
            for (auto item = list->child; item; item = item->next) {
                auto path = Value_140474AE0(item, nullptr, "");
                if (path && *path) {
                    auto fonts = manager_141F0ACB0.FontSystem();
                    if (fonts->methods->Add(fonts, path)) {
                        fonts = manager_141F0ACB0.FontSystem();
                        fonts->methods->Register(fonts, item->Name(), path);
                    }
                }
            }
        }
    }
    if (auto list = Find_1404744E0(self->data, "Fonts", true)) {
        for (auto item = list->child; item; item = item->next) {
            auto name = item->Name();
            auto mode = Value_140474AE0(item, "isproportional", "");
            if (mode && *mode) {
                if (!strcmp(mode, "only"))
                    LoadFont_140525170(self, name, true);
                else if (!strcmp(mode, "no"))
                    LoadFont_140525170(self, name, false);
                else
                    for (int i = 0; i < 2; ++i)
                        LoadFont_140525170(self, name, i != 0);
            } else {
                for (int i = 0; i < 2; ++i)
                    LoadFont_140525170(self, name, i != 0);
            }
        }
    }
    if (auto list = Find_1404744E0(self->data, "CriticalFonts", true)) {
        for (auto item = list->child; item; item = item->next) {
            auto name = item->Name();
            if (name && *name)
                Scheme_FontChars_140527310(self, name, item);
        }
    }
    self->methods->Reload(self, -1);
}
} // namespace src_m10

// --- Merged from zqui_load_scheme.cpp ---
namespace src_m11 {
namespace {
struct String
{
    char* text;
    s64 capacity, grow, length;
};
struct KeyValues
{
    byte pad[0x30];
    KeyValues* next;
    KeyValues* child;
};
struct Scheme
{
    byte pad[0x10];
    String file, tag;
    KeyValues *data, *base, *colors, *properties, *groups;
    byte pad2[0x50];
    void* owner;
};
struct Setting
{
    const char* key;
    const char* alias;
    const char* fallback;
};
extern "C" const Setting defaults_14171D120[115];
extern "C" void Assign_14047FA30(String*, const char*, size_t);
extern "C" void Grow_1401C8320(String*, s64);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetValue_140474FD0(KeyValues*, const char*);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" const char* Resolve_140527040(Scheme*, const char*);
extern "C" void LoadFonts_140524B10(Scheme*);
extern "C" void LoadBorders_140526780(Scheme*);
extern "C" void LoadProperty_140524790(Scheme*, KeyValues*, char*, int);
}

// @decomp va=0x140524510 symbol=LoadScheme_140524510 status=cleaned name=vgui::Scheme::LoadFromFile subsys=vgui_and_input
extern "C" void LoadScheme_140524510(Scheme* self, void* owner, const char* file, const char* tag, KeyValues* data)
{
    auto& path = self->file;
    Assign_14047FA30(&path, file, file ? strlen(file) + 1 : 0);
    if (!path.length) {
        path.length = 1;
        _ReadWriteBarrier();
        if (path.capacity < 1) {
            Grow_1401C8320(&path, 1 - path.capacity);
            if (path.capacity < 1)
                path.length = path.capacity;
        }
        path.text[0] = 0;
    }
    for (char* c = path.text; *c; ++c) {
        if (*c == '/' || *c == '\\')
            *c = '\\';
    }

    self->data = data;
    self->owner = owner;
    self->base = Find_1404744E0(self->data, "BaseSettings", true);
    self->colors = Find_1404744E0(self->data, "Colors", true);
    self->properties = Find_1404744E0(self->data, "InheritableProperties", true);
    self->groups = Find_1404744E0(self->data, "ButtonChildGroups", true);
    auto name = Find_1404744E0(self->data, "Name", true);
    if (auto key = Find_1404744E0(name, "Name", true))
        SetValue_140474FD0(key, tag);
    if (tag) {
        Assign_14047FA30(&self->tag, tag, strlen(tag) + 1);
    } else {
        const char* source = "";
        if (path.length)
            source = path.text;
        Warning_140464C60("You need to name the scheme (%s)!", source);
        Assign_14047FA30(&self->tag, "default", 8);
    }

    auto entry = defaults_14171D120;
    for (int n = 0; n < 115; ++n, ++entry) {
        const auto& setting = *entry;
        if (!Find_1404744E0(self->base, setting.key, false)) {
            auto value = setting.alias ? Resolve_140527040(self, setting.alias) : setting.fallback;
            if (auto key = Find_1404744E0(self->base, setting.key, true))
                SetValue_140474FD0(key, value);
        }
    }
    LoadFonts_140524B10(self);
    LoadBorders_140526780(self);
    if (self->properties) {
        char buffer[128];
        for (auto item = self->properties->child; item; item = item->next)
            LoadProperty_140524790(self, item, buffer, 0);
    }
}
} // namespace src_m11

// --- Merged from zqui_manager_init.cpp ---
namespace src_m12 {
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
extern "C" void Warning_140464C60(const char*, ...);
template<class T>
struct alignas(16) Vector {
    T* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void Init()
    {
        _mm_store_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
        grow = 0;
        size = 0;
    }
    FORCEINLINE void EnsureCapacity(int num)
    {
        if (capacity >= num)
            return;
        if (grow < 0)
            Warning_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", s64(num), capacity);
        capacity = num;
        if (data)
            data = static_cast<T*>(Memory()->Reallocate(data, capacity * sizeof(T)));
        else
        {
            size_t bytes = capacity * sizeof(T);
            data = static_cast<T*>(Memory()->Allocate(bytes));
        }
    }
};
struct Font {
    byte data[48];
};
struct Manager {
    Vector<Font> fonts;
    Vector<void*> maps;
    byte pad[0x40];
    Vector<void*> extra;
};
extern "C" Manager manager_1641E62C0;
extern "C" void Build_140533470(Manager*);
extern "C" char* Locale_1411C2D44(int, const char*);
}

// @decomp va=0x140532800 symbol=Manager_Init_140532800 status=cleaned name=vgui::FontManager::Init subsys=vgui_and_input
extern "C" Manager* Manager_Init_140532800()
{
    auto& self = manager_1641E62C0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&self.fonts), _mm_set_epi64x(128, 0));
    self.fonts.grow = 64;
    self.fonts.data = static_cast<Font*>(Memory()->Allocate(128 * sizeof(Font)));
    self.fonts.size = 0;
    self.maps.Init();
    self.extra.Init();
    self.fonts.EnsureCapacity(100);
    Build_140533470(&self);
    self.maps.EnsureCapacity(100);
    Locale_1411C2D44(2, "");
    Locale_1411C2D44(5, "");
    Locale_1411C2D44(1, "");
    Locale_1411C2D44(3, "");
    return &self;
}
} // namespace src_m12

// --- Merged from zqui_map_cleanup.cpp ---
namespace src_m13 {
struct FF_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern FF_IMemAlloc* g_Allocator_14D40B538;
extern "C" FF_IMemAlloc* CreateGlobalMemAlloc(void);
static __forceinline void FF_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            FF_IMemAlloc* a = g_Allocator_14D40B538;
            if (!a)
            {
                a = CreateGlobalMemAlloc();
                p = *ppMem;
                g_Allocator_14D40B538 = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

extern "C" void TreeClear_1404A0F90();
extern "C" byte g_MapMemory_141F0A508[];

// @decomp va=0x1404a0f10 symbol=DestroyMap_1404A0F10 status=cleaned name=DestroyMap_1404A0F10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyMap_1404A0F10(void)
{
    TreeClear_1404A0F90();
    *(u16*)(g_MapMemory_141F0A508 + 0x1c) = 0xFFFF;
    FF_PurgeMemory((void**)g_MapMemory_141F0A508, (s64*)(g_MapMemory_141F0A508 + 0x08), *(s64*)(g_MapMemory_141F0A508 + 0x10));
    *(u16*)(g_MapMemory_141F0A508 + 0x1e) = 0xFFFF;
}
} // namespace src_m13

// --- Merged from zqui_map_find.cpp ---
namespace src_m14 {
namespace
{
struct MessageMap
{
    void* data;
    s64 capacity, grow;
    int count;
    int unused;
    bool processed;
    MessageMap* base;
    const char* (*className)();
};
struct Pool
{
    unsigned size;
    int block, growth, count, peak;
    u16 alignment, blobs;
    u64 reserved;
    MessageMap* head;
};
struct Pair { const char* name; MessageMap* map; };
struct Node { int left, right, parent, color; Pair value; };
struct Registry
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    s64 capacity, grow;
    int root, count;
    byte spare[16];
    Pool pool;
};
extern "C" MessageMap* Lookup_1404D40B0(Registry*, const char*);
extern "C" void Expand_1404795B0(Pool*);
extern "C" const char* Duplicate_1401B3310(const char*);
extern "C" Node* Get_1404D5370(Registry*, int);
extern "C" int Allocate_1402262F0(Registry*);
extern "C" void Balance_1404D56B0(Registry*, int);

static FORCEINLINE const int& Max(const int& x, const int& y)
{
    return x <= y ? y : x;
}
static FORCEINLINE MessageMap* Allocate(Pool* pool)
{
    if (pool->size < sizeof(MessageMap))
        return nullptr;
    if (!pool->head)
    {
        if (!pool->growth && pool->blobs > 0)
            return nullptr;
        Expand_1404795B0(pool);
        if (!pool->head)
            return nullptr;
    }
    auto entry = pool->head;
    ++pool->count;
    int peak = pool->peak;
    pool->peak = Max(peak, pool->count);
    pool->head = static_cast<MessageMap*>(entry->data);
    return entry;
}
}

// @decomp va=0x1404D4190 symbol=MessageMap_Find_1404D4190 status=cleaned name=vgui::MessageMaps::FindOrCreate subsys=vgui_and_input
extern "C" MessageMap* MessageMap_Find_1404D4190(Registry* store, const char* name)
{
    auto result = Lookup_1404D40B0(store, name);
    if (result)
        return result;
    result = Allocate(&store->pool);
    result->data = nullptr;
    _WriteBarrier();
    result->capacity = 0;
    result->grow = 0;
    result->count = 0;
    result->base = nullptr;
    result->className = nullptr;
    result->processed = false;
    for (auto p = name + 1; *p; ++p)
    {
        _ReadBarrier();
        if (p[-1] == ':' && *p == ':')
            name = p + 1;
    }

    Pair pair = {Duplicate_1401B3310(name), result};
    int parent = -1;
    bool left = false;
    int index = store->root;
    while (index != -1)
    {
        parent = index;
        bool before = store->less(pair, store->nodes[index].value);
        auto node = Get_1404D5370(store, index);
        if (before)
        {
            index = node->left;
            left = true;
        }
        else
        {
            index = node->right;
            left = false;
        }
    }
    int id = Allocate_1402262F0(store);
    auto& node = store->nodes[id];
    node.parent = parent;
    node.left = node.right = -1;
    node.color = 0;
    if (parent != -1)
    {
        Node& branch = store->nodes[parent];
        if (left)
            branch.left = id;
        else
            branch.right = id;
    }
    else
        store->root = id;
    Balance_1404D56B0(store, id);
    ++store->count;
    Pair& dst = store->nodes[id].value;
    dst.name = pair.name;
    dst.map = pair.map;
    return result;
}
} // namespace src_m14

// --- Merged from zqui_menu.cpp ---
namespace src_m15 {
// VGui: tree item update, menu activation, and panel key dispatch helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[31];
        const char* (*Module)(Panel*);
        void* slots1[5];
        void (*SetVisible)(Panel*, bool);
        void* slots2[23];
        void (*SetEnabled)(Panel*, bool);
        void* slots3[9];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slots4[10];
        bool (*IsBlocked)(Panel*);
        void* slots5[29];
        void (*OnKey)(Panel*, int);
        void* slots6[30];
        bool (*IsActive)(Panel*);
        void* slots7[177];
        void (*Activate)(Panel*);
    }* methods;
};
struct Node { Panel* item; int prev, next; };
struct ItemList
{
    Node* nodes;
    unsigned capacity;
    byte pad[0x20];
    int last;

    FORCEINLINE bool Valid(int index) const
    {
        return unsigned(index) < capacity && index <= last &&
            (nodes[index].prev != index || nodes[index].next == index);
    }
};

struct Menu : Panel
{
    byte pad[0x290];
    ItemList items;
    byte pad2[0x94];
    int mode;
};
struct Tree : Panel
{
    byte pad[0x278];
    ItemList items;
};
struct Manager
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" void TreeItem_Update_140505A20(Panel*, bool);
extern "C" bool CheckPanel_1404C5740(void*);
}

// @decomp va=0x140508a60 symbol=Tree_UpdateItem_140508A60 status=cleaned name=Tree_UpdateItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_UpdateItem_140508A60(Tree* tree, int index, bool state)
{
    if (tree->items.Valid(index))
    {
        TreeItem_Update_140505A20(tree->items.nodes[index].item, state);
        tree->methods->InvalidateLayout(tree, false, false);
    }
}

// @decomp va=0x140511100 symbol=Menu_Activate_140511100 status=cleaned name=Menu_Activate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_Activate_140511100(Menu* menu, void* handle)
{
    if (!menu->mode)
    {
        auto manager = g_PanelManager_14D40B358;
        auto item = manager->methods->Resolve(manager, handle, menu->methods->Module(menu));
        item->methods->Activate(item);
    }
}

// @decomp va=0x1404c5d10 symbol=Panel_DispatchKey_1404C5D10 status=cleaned name=Panel_DispatchKey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_DispatchKey_1404C5D10(Panel* panel, int key)
{
    if (!panel->methods->IsBlocked(panel) && panel->methods->IsActive(panel)
        && CheckPanel_1404C5740(panel->methods->Handle(panel)))
        panel->methods->OnKey(panel, key);
}
} // namespace src_m15

// --- Merged from zqui_menu_button.cpp ---
namespace src_m16 {
// VGUI: constructs a vgui::MenuButton control and registers its default handlers.


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* panel, const char* event, void (*handler)(), int type = 0)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    message.name = event;
    message.method = raw;
    message.count = type ? 1 : 0;
    message.type1 = type;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct MenuButton;
struct Icon;
struct IconMethods
{
    void* pad[6];
    void (*release)(Icon*, int);
};
struct Icon { IconMethods* methods; };
struct Methods
{
    void* pad[0x850/8];
    void (*update)(MenuButton*);
};
struct MenuButton
{
    Methods* methods;
    byte pad[0x318];
    unsigned short flags;
    byte pad2[14];
    volatile int activation;
    byte pad3[0x13c];
    void* menu;
    int direction, offset;
    byte style;
    byte pad4[7];
    Icon* icon;
    int imageIndex;
};
extern "C" Methods g_Methods_14137F3D8;
extern "C" const char* ClassName_1404BB5A0();
static bool g_MessagesRegistered_1696CC8B8;
static bool g_AnimationsRegistered_1696CC8E0;
static bool g_VariablesRegistered_1696CC8C8;
extern "C" void Button_Init_140496FF0(MenuButton*, void*, const char*, const char*, void*, const char*);
extern "C" void MenuClose_14049E22C();
extern "C" void KillFocus_1404BC2E8();
static bool g_MenuClose_1696CC8C9;
static bool g_KillFocus_1696CC8D0;
}

// @decomp va=0x1404bb600 symbol=MenuButton_Init_1404BB600 status=cleaned name=MenuButton::MenuButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuButton* MenuButton_Init_1404BB600(MenuButton* self, void* parent, const char* name, const char* text)
{
    Button_Init_140496FF0(self, parent, name, text, nullptr, nullptr);
    self->methods = &g_Methods_14137F3D8;
    if (!g_MessagesRegistered_1696CC8B8)
    {
        g_MessagesRegistered_1696CC8B8 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "MenuButton");
        entry->className = ClassName_1404BB5A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
    }

    if (!g_AnimationsRegistered_1696CC8E0)
    {
        g_AnimationsRegistered_1696CC8E0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "MenuButton");
        entry->className = ClassName_1404BB5A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
    }

    if (!g_VariablesRegistered_1696CC8C8)
    {
        g_VariablesRegistered_1696CC8C8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "MenuButton");
        entry->className = ClassName_1404BB5A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
    }

    PanelMessage message;
    Install(message, g_MenuClose_1696CC8C9, "MenuButton", "MenuClose", MenuClose_14049E22C);
    Install(message, g_KillFocus_1696CC8D0, "MenuButton", "KillFocus", KillFocus_1404BC2E8, 7);
    self->menu = nullptr;
    self->direction = 3;
    self->offset = 0;
    self->icon = nullptr;
    self->imageIndex = -1;
    bool wasEnabled = (self->style & 1) != 0;
    self->style &= ~1;
    if (wasEnabled)
    {
        self->methods->update(self);
        if (self->icon)
            self->icon->methods->release(self->icon, 1);
        self->icon = nullptr;
        self->imageIndex = -1;
    }
    self->flags &= ~16;
    self->activation = 1;
    return self;
}
} // namespace src_m16

// --- Merged from zqui_menu_close.cpp ---
namespace src_m17 {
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

struct Panel
{
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[37];
        void (*SetVisible)(Panel*, bool);
        void* slots39[7];
        Panel* (*Parent)(Panel*);
        void* (*ParentHandle)(Panel*);
        void* slots48[8];
        void (*PostActionSignal)(Panel*, KeyValues*);
        void* slots57[8];
        void (*MoveToFront)(Panel*);
        void* slots66[79];
        bool (*CanClose)(Panel*);
    }* methods;
    byte pad[0x354];
    int mode;
};
struct Input {
    struct Methods {
        void* slots[4];
        void* (*GetFocus)(Input*);
    }* methods;
};
struct System {
    struct Methods {
        void* slots[42];
        bool (*HasParent)(System*, void*, void*);
    }* methods;
};
extern "C" System* panels_14D40B358;
extern "C" Input* input_14D40B3B8;
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_MenuItemType_142886D98;
}

// @decomp va=0x14050f8c0 symbol=Menu_Close_14050F8C0 status=cleaned name=vgui::Menu::OnKillFocus subsys=vgui_and_input
extern "C" void Menu_Close_14050F8C0(Panel* self)
{
    if (input_14D40B3B8->methods->GetFocus(input_14D40B3B8))
    {
        auto system = panels_14D40B358;
        auto methods = system->methods;
        auto input = input_14D40B3B8;
        if (methods->HasParent(system, input->methods->GetFocus(input), self->methods->Handle(self)))
            return;
    }
    if (!self->methods->CanClose(self) && !input_14D40B3B8->methods->GetFocus(input_14D40B3B8))
        return;
    auto item = DynamicCast_14119FA5C(self->methods->Parent(self), 0, &g_PanelType_1428825B0, &g_MenuItemType_142886D98, 0);
    if (item)
    {
        auto focus = input_14D40B3B8->methods->GetFocus(input_14D40B3B8);
        if (focus == item->methods->ParentHandle(item) && !self->mode)
        {
            self->methods->MoveToFront(self);
            return;
        }
    }
    auto message = new KeyValues("MenuClose");
    self->methods->PostActionSignal(self, message);
    self->methods->SetVisible(self, false);
}
} // namespace src_m17

// --- Merged from zqui_menu_layout.cpp ---
namespace src_m18 {
struct SectionPanelItem
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(SectionPanelItem*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
};

struct SectionSlot
{
    SectionPanelItem* m_pPanel;
    uint64_t pad08;
};

struct SectionedListSC
{
    void** vtable;
    uint8_t pad008[0x2b0];
    SectionSlot* m_pSections; // +0x2b8

    bool IsValidSectionId(int id)
    {
        typedef bool (*Fn)(SectionedListSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x880))(this, id);
    }
};

extern "C" void AdjustColumn_1404E7EF0(SectionPanelItem*, int, int*, int*);
extern "C" void W8_Panel_GetBounds(SectionPanelItem* sec, int* x, int* y, int* w, int* h);

// @decomp va=0x1404eb5f0 symbol=SectionedListPanel_GetCellBounds status=cleaned name=vgui::SectionedListPanel::GetCellBounds subsys=vgui_and_input
extern "C" bool SectionedListPanel_GetCellBounds(SectionedListSC* self, int sectionId, int column, int* x, int* y, int* w, int* h)
{
    *h = 0;
    *w = 0;
    *y = 0;
    *x = 0;
    if (!self->IsValidSectionId(sectionId))
        return false;
    SectionPanelItem* sec = self->m_pSections[sectionId].m_pPanel;
    if (!sec->IsVisible())
        return false;
    W8_Panel_GetBounds(sec, x, y, w, h);
    AdjustColumn_1404E7EF0(sec, column, x, w);
    return true;
}

struct MenuItemByName
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(MenuItemByName*);
        return (*(Fn*)((uint8_t*)vtable + 0xc0))(this);
    }
    void SetEnabled(bool b)
    {
        typedef void (*Fn)(MenuItemByName*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x1f0))(this, b);
    }
};

struct MenuSlotByName
{
    MenuItemByName* m_pItem;
    uint32_t pad08;
    int32_t m_iNext;
};

struct MenuByName
{
    void** vtable;
    uint8_t pad008[0x290];
    MenuSlotByName* m_pSlots; // +0x298
    uint8_t pad2a0[0x10];
    int32_t m_iHead;       // +0x2b0

};

extern "C" int Compare_140466D30(const char* a, const char* b);

// @decomp va=0x140510900 symbol=Menu_SetItemEnabledByName status=cleaned name=vgui::Menu::SetItemEnabledByName subsys=vgui_and_input
extern "C" void Menu_SetItemEnabledByName(MenuByName* self, const char* name, bool enabled)
{
    for (int i = self->m_iHead; i != -1; i = self->m_pSlots[i].m_iNext)
    {
        if (Compare_140466D30(name, self->m_pSlots[i].m_pItem->GetName()) == 0)
        {
            self->m_pSlots[i].m_pItem->SetEnabled(enabled);
        }
    }
}
} // namespace src_m18

// --- Merged from zqui_menu_navigate.cpp ---
namespace src_m19 {
namespace {
struct ScrollBar {
    struct Methods {
        void* slots[39];
        bool (*Visible)(ScrollBar*);
        void* a[199];
        void (*Set)(ScrollBar*, int);
        int (*Value)(ScrollBar*);
    }* methods;
};
struct Item {
    struct Methods {
        void* slots[39];
        bool (*Enabled)(Item*);
        void* a[199];
        void (*Text)(Item*, wchar_t*, int);
    }* methods;
};
struct Entry {
    Item* item;
    int prev, next;
};
struct Menu {
    struct Methods {
        void* slots[72];
        void (*Invalidate)(Menu*, bool, bool);
    }* methods;
    byte pad[0x284];
    int rows;
    ScrollBar* bar;
    Entry* items;
    byte pad2[0x1c];
    int count;
    byte pad3[0x30];
    int* order;
    byte pad4[16];
    int visible;
    byte pad5[0x4c];
    int active;
    FORCEINLINE int Find(int id, int size)
    {
        int n = size;
        for (int i = 0; i < n; ++i)
            if (order[i] == id)
                return i;
        return -1;
    }
    FORCEINLINE Item* Current() { return items[active].item; }
    FORCEINLINE bool Outside(int index)
    {
        return index > bar->methods->Value(bar) + (rows - 1) || index < bar->methods->Value(bar);
    }
};
extern "C" void Activate_140510D30(Menu*, int);
}

// @decomp va=0x140511160 symbol=Menu_Navigate_140511160 status=cleaned name=vgui::Menu::MoveSelection subsys=vgui_and_input
extern "C" void Menu_Navigate_140511160(Menu* self, int direction, int depth)
{
    if (self->count <= 0)
        return;
    int size = self->visible;
    int active = self->active;
    _ReadBarrier();
    int index = self->Find(active, size);
    _ReadWriteBarrier();
    index += direction;
    if (index > self->visible - 1)
        index = self->bar->methods->Visible(self->bar) ? self->visible - 1 : 0;
    else if (index < 0)
        index = self->bar->methods->Visible(self->bar) ? self->bar->methods->Value(self->bar) : self->visible - 1;
    if (self->bar->methods->Visible(self->bar))
    {
        int bottom = self->bar->methods->Value(self->bar) + (self->rows - 1);
        auto bar = self->bar;
        auto methods = reinterpret_cast<ScrollBar::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)bar->methods)));
        if (index > bottom || index < methods->Value(bar))
        {
            int value = self->bar->methods->Value(self->bar) + direction;
            self->bar->methods->Set(self->bar, value);
            self->methods->Invalidate(self, false, false);
        }
        if (self->Outside(index))
            self->bar->methods->Set(self->bar, index);
    }
    if (index >= 0 && index < self->visible)
        Activate_140510D30(self, self->order[index]);
    if (depth < self->count)
    {
        wchar_t text[256];
        self->Current()->methods->Text(self->Current(), text, 255);
        if (!text[0] || !self->Current()->methods->Enabled(self->Current()))
            Menu_Navigate_140511160(self, direction, depth + 1);
    }
}
} // namespace src_m19

// --- Merged from zqui_menuitem_init.cpp ---
namespace src_m20 {
// VGUI: constructs a vgui::MenuItem control and registers its default handlers.


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct MenuItem
{
    Methods* methods;
    byte pad[0x328];
    int activation;
    byte pad2[0x13c];
    void* subMenu;
    bool checkable;
    byte pad3[0x1f];
    void* icon;
    void* check;
};
extern "C" Methods g_Methods_14137FF08;
extern "C" const char* ClassName_1404BC400();
extern "C" void Button_Init_140496FF0(MenuItem*, void*, const char*, const char*, void*, const char*);
extern "C" void SetupMenuItem_1404BCD20(MenuItem*);
static bool g_MessagesRegistered_1696CC8E1;
static bool g_AnimationsRegistered_1696CC8F0;
static bool g_VariablesRegistered_1696CC901;
extern "C" void MenuClose_1404BDBB0();
static bool g_MenuClose_1696CC8E2;
extern "C" void ArmItem_140496BE8();
static bool g_ArmItem_1696CC900;
extern "C" void DisarmItem_140496C54();
static bool g_DisarmItem_1696CC8E3;
extern "C" void KeyModeSet_140496BF4();
static bool g_KeyModeSet_1696CC8E8;
}

// @decomp va=0x1404bc5d0 symbol=MenuItem_Init_1404BC5D0 status=cleaned name=MenuItem::MenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuItem* MenuItem_Init_1404BC5D0(MenuItem* self, void* parent, const char* name, const char* text, void* subMenu, bool checkable)
{
    Button_Init_140496FF0(self, parent, name, text, nullptr, nullptr);
    self->methods = &g_Methods_14137FF08;
    if (!g_MessagesRegistered_1696CC8E1)
    {
        g_MessagesRegistered_1696CC8E1 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "MenuItem");
        entry->className = ClassName_1404BC400;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
    }

    if (!g_AnimationsRegistered_1696CC8F0)
    {
        g_AnimationsRegistered_1696CC8F0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "MenuItem");
        entry->className = ClassName_1404BC400;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
    }

    if (!g_VariablesRegistered_1696CC901)
    {
        g_VariablesRegistered_1696CC901 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "MenuItem");
        entry->className = ClassName_1404BC400;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
    }

    Install(g_MenuClose_1696CC8E2, "MenuItem", "MenuClose", MenuClose_1404BDBB0);
    Install(g_ArmItem_1696CC900, "MenuItem", "ArmItem", ArmItem_140496BE8);
    Install(g_DisarmItem_1696CC8E3, "MenuItem", "DisarmItem", DisarmItem_140496C54);
    Install(g_KeyModeSet_1696CC8E8, "MenuItem", "KeyModeSet", KeyModeSet_140496BF4);
    self->subMenu = subMenu;
    self->checkable = checkable;
    self->activation = 2;
    self->check = nullptr;
    self->icon = nullptr;
    SetupMenuItem_1404BCD20(self);
    return self;
}
} // namespace src_m20

// --- Merged from zqui_navigate_from.cpp ---
namespace src_m21 {
// VGUI: posts an OnNavigateFrom message for focus navigation in vgui::Panel.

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

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
struct KeyValues
{
    unsigned keyName : 24;
    unsigned symbolLow : 8;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, const char* key, const char* text)
    {
        keyName = 0;
        symbolLow = 0;
        type = flags = 0;
        symbolHigh = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol;
        symbolLow = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto value = FindKey_1404744E0(this, key, true))
            SetString_140474FD0(value, text);
    }
};

struct Tooltip
{
    struct Methods
    {
        void* slots[4];
        void (*Hide)(Tooltip*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[163];
        void (*NavigateFrom)(Panel*);
    }* methods;
    byte pad[0x10];
    int state;
    byte pad2[0x24];
    Tooltip* tooltip;
};
extern "C" void PostMessage_1404C4FB0(Panel*, KeyValues*);
struct Panels
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Panels*, void*);
        void* (*Child)(Panels*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
static FORCEINLINE int ChildCount(Panel* parent)
{
    auto panels = g_Panels_14D40B358;
    if (panels)
    {
        auto methods = panels->methods;
        return methods->Count(panels, parent->methods->Handle(parent));
    }
    return 0;
}
}

// @decomp va=0x1404d34d0 symbol=Panel_NavigateFrom_1404D34D0 status=cleaned name=vgui::Panel::NavigateFrom subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_NavigateFrom_1404D34D0(Panel* self)
{
    for (int i = 0; i < ChildCount(self); ++i)
    {
        auto panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        auto handle = methods->Child(panels, self->methods->Handle(self), i);
        if (auto child = methods->Resolve(panels, handle, g_Module_167F4FAF0))
            child->methods->NavigateFrom(child);
    }
    PostMessage_1404C4FB0(self, new KeyValues("OnNavigateFrom", "panelName", self->methods->Name(self)));
    if (self->tooltip)
        self->tooltip->methods->Hide(self->tooltip);
    self->state = 5;
}
} // namespace src_m21

// --- Merged from zqui_nodes_dtor.cpp ---
namespace src_m22 {
// Destroys VGUI NodeStorage by freeing its backing buffer and walking active linked nodes.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Node
{
    byte data[0x570];
    List items;
    byte extra[0x48];
    int prev, next;
};

struct NodeStorage
{
    void* methods;
    byte base[0x8d0];
    List values;
    byte pad[0x50];
    BufferCleanup::Buffer nodes;
    int head, tail, firstFree, count, allocated, last;
    Node* elements;
    void* owner;
    void* data;
};
extern "C" void* Methods_1413994F0[];
extern "C" void* Methods_141399878[];
}

// @decomp va=0x14051b830 symbol=NodeStorage_Destroy_14051B830 status=cleaned name=NodeStorage_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void NodeStorage_Destroy_14051B830(NodeStorage* self)
{
    self->methods = Methods_1413994F0;
    void* data = self->data;
    if (data)
    {
        using namespace BufferCleanup;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(data);
        self->data = nullptr;
    }
    if (self->last != -1)
    {
        for (int i = self->head; i != -1;)
        {
            auto& node = static_cast<Node*>(self->nodes.data)[i];
            int next = node.next;
            node.items.Destroy();
            node.prev = i;
            node.next = next == -1 ? self->firstFree : next;
            i = next;
        }
        if (self->head != -1)
            self->firstFree = self->head;
        self->head = self->tail = -1;
        self->count = 0;
    }
    BufferCleanup::Purge(self->nodes);
    self->values.Destroy();
    self->methods = Methods_141399878;
}
} // namespace src_m22

// --- Merged from zqui_paint_texture.cpp ---
namespace src_m23 {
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


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Assign_14047FA30(void*, const char*, size_t);
struct Material
{
    struct Table
    {
        void* pad[13];
        void (*Release)(Material*);
        void* slot;
        void (*Change)(Material*, int);
        void* gap[14];
        void (*Destroy)(Material*);
        void* gap2[51];
        void (*Refresh)(Material*);
    }* methods;
};
struct Graphics
{
    struct Table
    {
        void* pad[129];
        Material* (*Create)(Graphics*, const char*, int, int, KeyValues*);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* slot;
        void (*Release)(Manager*, int);
    }* methods;
};
extern "C" Graphics* graphics_14D40B378;
extern "C" Manager manager_141F0B080;
struct Resource
{
    Material* material;
    bool external;
    FORCEINLINE void Release()
    {
        if (material && graphics_14D40B378)
        {
            if (!external)
                material->methods->Release(material);
            material = nullptr;
        }
    }
};
extern "C" void Bind_14032C440(Resource*, Material*);
struct Paint
{
    byte pad[0x60];
    Material* active;
    Resource normal, opaque;
    int first, second;
    byte name[32];
};
static FORCEINLINE void Flag(KeyValues* keys, const char* name)
{
    if (auto entry = FindKey_1404744E0(keys, name, true))
    {
        *reinterpret_cast<int*>(&entry->data) = 1;
        *reinterpret_cast<byte*>(&entry->type) = 2;
    }
}
static FORCEINLINE KeyValues* Basic(const char* texture)
{
    auto keys = new KeyValues("Basic");
    if (auto entry = FindKey_1404744E0(keys, "$basetexture", true))
        SetString_140474FD0(entry, texture);
    Flag(keys, "$nocull");
    Flag(keys, "$nofog");
    Flag(keys, "$ignorez");
    return keys;
}
}

// @decomp va=0x14053D890 symbol=Surface_Texture_14053D890 status=cleaned name=vgui::Surface::Set3DPaintTexture subsys=vgui_and_input
extern "C" void Surface_Texture_14053D890(Paint* self, const char* texture)
{
    self->normal.Release();
    self->opaque.Release();
    char name[512];
    auto keys = Basic(texture);
    Flag(keys, "$translucent");
    Format_14047CBE0(name, sizeof(name), "VGUI_3DPaint_FullScreen_%s", texture);
    Bind_14032C440(&self->normal, graphics_14D40B378->methods->Create(graphics_14D40B378, name, 0, 10, keys));
    self->normal.material->methods->Refresh(self->normal.material);
    keys = Basic(texture);
    Format_14047CBE0(name, sizeof(name), "VGUI_3DPaint_FullScreen_IgnoreAlpha_%s", texture);
    Bind_14032C440(&self->opaque, graphics_14D40B378->methods->Create(graphics_14D40B378, name, 0, 10, keys));
    self->opaque.material->methods->Refresh(self->opaque.material);
    if (self->first != -1)
        manager_141F0B080.methods->Release(&manager_141F0B080, self->first);
    self->first = -1;
    if (self->second != -1)
        manager_141F0B080.methods->Release(&manager_141F0B080, self->second);
    self->second = -1;
    _ReadWriteBarrier();
    if (self->active && graphics_14D40B378)
    {
        self->active->methods->Change(self->active, -1);
        self->active->methods->Destroy(self->active);
        self->active = nullptr;
    }
    auto storage = self->name;
    Assign_14047FA30(storage, texture, texture ? strlen(texture) + 1 : 0);
}
} // namespace src_m23
