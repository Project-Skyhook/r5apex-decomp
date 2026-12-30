// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"
#include <intrin.h>
#include <string.h>
#include "tier1/utl_tree_clear.h"
#include <stdio.h>

// --- Merged from zqui_scroll_images.cpp ---
namespace src_m0 {
// VGUI: updates button image assignments for vgui::ScrollBar.

namespace
{
struct Image
{
    struct Methods
    {
        void* (*Handle)(Image*);
    }* methods;
    byte reserved[0x1fc];
    float alpha;
};
struct Slider
{
    struct Methods
    {
        void* slots[72];
        void (*Layout)(Slider*, bool, bool);
        void* slots2[14];
        bool (*NeedsLayout)(Slider*);
        void* slots3[157];
        int (*TrackSize)(Slider*);
        void* unused;
        void (*Thumb)(Slider*, int&, int&);
    }* methods;
};
struct ScrollBar
{
    struct Methods
    {
        void* slots[240];
        int (*Value)(ScrollBar*);
        void* slot1;
        void (*Range)(ScrollBar*, int&, int&);
        void* slot2;
        int (*Window)(ScrollBar*);
        bool (*Vertical)(ScrollBar*);
        void* slots2[4];
        Slider* (*GetSlider)(ScrollBar*);
    }* methods;
    byte pad[0x2a0];
    Image* up;
    Image* track;
    Image* down;
    Image* thumb;
};
struct Panels
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Pos(void*, int&, int&) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Size(void*, int&, int&) = 0;

};
extern "C" Panels* g_Panels_14D40B358;
extern "C" void SetBounds_1404C3930(Image*, int, int, int, int);
}

// @decomp va=0x1404e4db0 symbol=ScrollBar_UpdateImages_1404E4DB0 status=cleaned name=vgui::ScrollBar::UpdateImages subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_UpdateImages_1404E4DB0(ScrollBar* self)
{
    if (self->up && self->down)
    {
        int low, high;
        self->methods->Range(self, low, high);
        int value = self->methods->Value(self);
        int maximum = high - self->methods->Window(self);
        self->up->alpha = float(value - low <= 0 ? 90 : 255);
        self->down->alpha = float(value >= (maximum >= 0 ? maximum : 0) ? 90 : 255);
    }
    if (self->track && self->thumb)
    {
        auto slider = self->methods->GetSlider(self);
        if (slider && slider->methods->TrackSize(slider) > 0)
        {
            int x, y, width, height;
            auto track = self->track;
            auto panels = g_Panels_14D40B358;
            panels->Pos(track->methods->Handle(track), x, y);
            panels = g_Panels_14D40B358;
            panels->Size(track->methods->Handle(track), width, height);
            if (slider->methods->NeedsLayout(slider))
                slider->methods->Layout(slider, true, false);
            int start, end;
            slider->methods->Thumb(slider, start, end);
            if (self->methods->Vertical(self))
                SetBounds_1404C3930(self->thumb, x, y + start, width, end - start);
            else
                SetBounds_1404C3930(self->thumb, x + start, 0, end - start, height);
        }
    }
}
} // namespace src_m0

// --- Merged from zqui_scroll_scheme.cpp ---
namespace src_m1 {
// VGUI: applies scheme colors and dimensions to vgui::ScrollBar.

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot;
        const char* (*Setting)(Scheme*, const char*);
    }* methods;
};
struct Arrow
{
    struct Methods
    {
        void* slots[243];
        void (*SetInset)(Arrow*, int, int);
        void (*GetInset)(Arrow*, int&, int&);
    }* methods;
};
struct Slider
{
    struct Methods
    {
        void* slots[241];
        bool (*Vertical)(Slider*);
    }* methods;
};
struct ScrollBar
{
    struct Methods
    {
        void* (*Handle)(ScrollBar*);
        void* slots[25];
        int (*GetScheme)(ScrollBar*);
        bool (*Proportional)(ScrollBar*);
        void* slots2[217];
        bool (*Vertical)(ScrollBar*);
        void* slots3[14];
        void (*Layout)(ScrollBar*);
    }* methods;
    byte pad[0x278];
    Arrow* up;
    Arrow* down;
    Slider* slider;
};
struct Panels
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(Panels*, void*, int, int);
        void (*GetSize)(Panels*, void*, int&, int&);
    }* methods;
};
struct Schemes
{
    struct Methods
    {
        void* slots[15];
        int (*Scale)(Schemes*, int, int);
    }* methods;
};
extern "C" Schemes* g_Schemes_14D40B3A8;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void ApplyPanel_1404C98C0(ScrollBar*, Scheme*);
extern "C" int Height_1404C8D40(ScrollBar*);
extern "C" void SetSize_1404C3890(ScrollBar*, int, int);
extern "C" int ParseInt_1411ADD80(const char*);
static FORCEINLINE int Scaled(ScrollBar* self, const char* value)
{
    int size = ParseInt_1411ADD80(value);
    if (self->methods->Proportional(self))
    {
        auto schemes = g_Schemes_14D40B3A8;
        auto methods = schemes->methods;
        size = methods->Scale(schemes, self->methods->GetScheme(self), size);
    }
    return size;
}
}

// @decomp va=0x1404e4140 symbol=ScrollBar_ApplyScheme_1404E4140 status=cleaned name=vgui::ScrollBar::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_ApplyScheme_1404E4140(ScrollBar* self, Scheme* scheme)
{
    ApplyPanel_1404C98C0(self, scheme);
    if (auto value = scheme->methods->Setting(scheme, "ScrollBar.Wide"))
    {
        int size = Scaled(self, value);
        if (self->slider && self->slider->methods->Vertical(self->slider))
            SetSize_1404C3890(self, size, Height_1404C8D40(self));
        else
        {
            int width, height;
            auto panels = g_Panels_14D40B358;
            auto methods = panels->methods;
            methods->GetSize(panels, self->methods->Handle(self), width, height);
            panels = g_Panels_14D40B358;
            methods = panels->methods;
            int original = width;
            methods->SetSize(panels, self->methods->Handle(self), original, size);
        }
    }
    auto inset = scheme->methods->Setting(scheme, "ScrollBar.VerticalButtonInsetX");
    if (inset && self->methods->Vertical(self))
    {
        int x, y;
        int offset = Scaled(self, inset);
        self->up->methods->GetInset(self->up, x, y);
        self->up->methods->SetInset(self->up, offset, y);
        self->down->methods->GetInset(self->down, x, y);
        self->down->methods->SetInset(self->down, offset, y);
    }
    self->methods->Layout(self);
}
} // namespace src_m1

// --- Merged from zqui_section_dtor.cpp ---
namespace src_m2 {
// Destroys a VGUI SectionedListPanel, purging item/column lists and calling the base Panel destructor.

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

struct ItemList
{
    BufferCleanup::Buffer storage;
    int head, tail, free, count, allocated, last;
    void* elements;
};

struct SectionedListPanel
{
    struct Methods* methods;
    byte base[0x290];
    List columns;
    ItemList items, freeItems;
    List sorted;
};
extern "C" Methods Methods_14138C548;
extern "C" void ClearItems_1404BA520(ItemList*);
extern "C" void ClearColumns_1404EC190(List*);
extern "C" void Panel_Destroy_1404C3050(SectionedListPanel*);
}

// @decomp va=0x1404e8530 symbol=SectionedListPanel_Destroy_1404E8530 status=cleaned name=SectionedListPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_Destroy_1404E8530(SectionedListPanel* self)
{
    self->methods = &Methods_14138C548;
    self->sorted.Destroy();
    ClearItems_1404BA520(&self->freeItems);
    BufferCleanup::Purge(self->freeItems.storage);
    ClearItems_1404BA520(&self->items);
    BufferCleanup::Purge(self->items.storage);
    ClearColumns_1404EC190(&self->columns);
    self->columns.Release();
    Panel_Destroy_1404C3050(self);
}
} // namespace src_m2

// --- Merged from zqui_section_init.cpp ---
namespace src_m3 {
// VGUI: constructs a vgui::SectionedListPanel control and registers its default handlers.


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

struct SectionedListPanel;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, SectionedListPanel*);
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
extern "C" ScrollBar* ScrollBar_Init_1404E39A0(void*, SectionedListPanel*, const char*, bool);
extern "C" int Compare_1404B7DE0(void*, void*);
struct List
{
    void* items;
    s64 capacity, grow;
    int head, tail, free, count, allocated, last;
    void* elements;
    FORCEINLINE void Init()
    {
        items = nullptr;
        capacity = 0;
        grow = 0;
        last = -1;
        _ReadWriteBarrier();
        elements = items;
        head = -1;
        tail = -1;
        free = -1;
        count = 0;
        allocated = 0;
    }
};
struct SectionedListPanel
{
    Methods* methods;
    byte pad[0x280];
    s64 current;
    void* image;
    void* sections;
    s64 capacity, grow;
    int count;
    List items, freeItems;
    void* selected;
    s64 selectedCapacity, selectedGrow;
    int selectedCount;
    s64 editing;
    void* editor;
    int reserved;
    int rowHeight;
    ScrollBar* bar;
    void* images;
    bool showColumns;
    byte flags[4];
    void* data;
    void* unused;
    void* callback;
    int cursor;
    void* filter;
    int size;
};
struct AnimatedProperty
{
    const char* key;
    const char* field;
    const char* type;
    const char* initial;
    bool proportional;
    void (*accessor)();
};
extern "C" void ShowColumns_1404E6190();
extern "C" void AddProperty_1404A8040(Animations*, AnimatedProperty*);
extern "C" void Panel_Init_1404C1920(SectionedListPanel*, void*, const char*);
extern "C" Methods g_Methods_14138C548;
extern "C" const char* ClassName_1404E6160();
static bool g_MessagesRegistered_1696CCB8C;
static bool g_AnimationsRegistered_1696CCB50;
static bool g_VariablesRegistered_1696CCB68;
static bool g_Moved_1696CCB78;
static bool g_Columns_1696CCB51;
extern "C" void Moved_1404EC4A8();
}

static FORCEINLINE void InitStorage(SectionedListPanel* self)
{
    _ReadBarrier();
    self->current = -1;
    self->sections = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->items.Init();
    self->freeItems.Init();
    self->selected = nullptr;
    self->selectedCapacity = 0;
    self->selectedGrow = 0;
    self->selectedCount = 0;
    self->editing = -1;
}

// @decomp va=0x1404e8150 symbol=SectionedListPanel_Init_1404E8150 status=cleaned name=SectionedListPanel::SectionedListPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE SectionedListPanel* SectionedListPanel_Init_1404E8150(SectionedListPanel* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14138C548;
    if (!g_MessagesRegistered_1696CCB8C)
    {
        g_MessagesRegistered_1696CCB8C = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "SectionedListPanel");
        entry->className = ClassName_1404E6160;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB50)
    {
        g_AnimationsRegistered_1696CCB50 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "SectionedListPanel");
        entry->className = ClassName_1404E6160;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB68)
    {
        g_VariablesRegistered_1696CCB68 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "SectionedListPanel");
        entry->className = ClassName_1404E6160;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Moved_1696CCB78, "SectionedListPanel", "ScrollBarSliderMoved", Moved_1404EC4A8);
    if (!g_Columns_1696CCB51)
    {
        InitStorage(self);
        g_Columns_1696CCB51 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "SectionedListPanel");
        AnimatedProperty property;
        property.key = "show_columns";
        property.field = "m_bShowColumns";
        property.type = "bool";
        property.initial = "false";
        property.proportional = false;
        property.accessor = ShowColumns_1404E6190;
        AddProperty_1404A8040(map, &property);
    }
    else
    {
        InitStorage(self);
    }
    auto memory = Memory()->Allocate(0x2c8);
    auto bar = memory ? ScrollBar_Init_1404E39A0(memory, self, "SectionedScrollBar", true) : nullptr;
    self->bar = bar;
    bar->methods->Visible(bar, false);
    self->bar->methods->SetTarget(self->bar, self);
    self->editor = nullptr;
    self->images = nullptr;
    self->showColumns = false;
    self->data = nullptr;
    self->callback = nullptr;
    self->cursor = 0;
    self->size = 0;
    self->filter = nullptr;
    self->image = nullptr;
    *reinterpret_cast<__unaligned unsigned*>(self->flags) = 0x01010100;
    self->rowHeight = 20;
    return self;
}
} // namespace src_m3

// --- Merged from zqui_section_narrow.cpp ---
namespace src_m4 {
// VGUI: adds a section with a narrow-string title to vgui::SectionedListPanel.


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

struct CSectionHeader;
struct Methods
{
    void* (*Handle)(CSectionHeader*);
    void* slots[277];
    void (*Ensure)(CSectionHeader*, int);
};
struct ImageSlot
{
    void* image;
    int spacing;
};
struct CSectionHeader
{
    Methods* methods;
    byte pad[0x90];
    unsigned flags;
    byte pad2[0x1f4];
    ImageSlot* images;
    byte pad3[0x10];
    int count;
    byte pad4[0x18];
    int textIndex;
    byte pad5[0x54];
    int id;
    unsigned color[1];
    void* owner;
};
struct Surface
{
    struct Table
    {
        void* slots[112];
        void (*Register)(Surface*, void*, bool);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* slots[30];
        void (*Visible)(Panels*, void*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void Panel_UpdateSibling_1404C9710(CSectionHeader*);
extern "C" void Label_Init_1404AAA00(CSectionHeader*, void*, const char*, const char*);
extern "C" void SetText_1404AB7F0(CSectionHeader*, const wchar_t*, bool);
extern "C" void AddSection_1404E99B0(void*, int, CSectionHeader*, void*);
struct Allocator
{
    struct Table
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
    FORCEINLINE void* Allocate(size_t size) { return methods->Allocate(this, size); }
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
extern "C" Methods g_Methods_14138BC78;
extern "C" const char* ClassName_1404E62A0();
static bool g_MessagesRegistered_1696CCB6B;
static bool g_AnimationsRegistered_1696CCB69;
static bool g_VariablesRegistered_1696CCB80;
}

// @decomp va=0x1404e9550 symbol=SectionedList_AddSection_1404E9550 status=cleaned name=vgui::SectionedListPanel::AddSection subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedList_AddSection_1404E9550(void* owner, int id, const char* name, void* sort)
{
    auto self = static_cast<CSectionHeader*>(Memory()->Allocate(sizeof(CSectionHeader)));
    if (self)
    {
        Label_Init_1404AAA00(self, owner, name, "");
        self->methods = &g_Methods_14138BC78;
        if (!g_MessagesRegistered_1696CCB6B)
        {
            g_MessagesRegistered_1696CCB6B = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        }
    
        if (!g_AnimationsRegistered_1696CCB69)
        {
            g_AnimationsRegistered_1696CCB69 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        }
    
        if (!g_VariablesRegistered_1696CCB80)
        {
            g_VariablesRegistered_1696CCB80 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        }
    
        self->color[0] = 0;
        self->owner = owner;
        self->id = id;
        if (self->textIndex != -1)
        {
            self->methods->Ensure(self, -1);
            if (self->textIndex >= 0)
                self->images[self->textIndex].image = nullptr;
            self->textIndex = -1;
        }
        self->count = 0;
        self->textIndex = -1;
        _WriteBarrier();
        self->flags &= ~8u;
    }
    else
        self = nullptr;
    Panel_UpdateSibling_1404C9710(self);
    auto surface = g_Surface_14D40B3B0;
    auto methods = surface->methods;
    methods->Register(surface, self->methods->Handle(self), true);
    AddSection_1404E99B0(owner, id, self, sort);
}
} // namespace src_m4

// --- Merged from zqui_section_select.cpp ---
namespace src_m5 {
namespace {
struct Panel {
    struct Methods {
        void* a[5];
        void (*Repaint)(Panel*);
        void* b[9];
        void (*State)(Panel*, bool);
        void* c[56];
        void (*Invalidate)(Panel*, bool, bool);
    }* methods;
    byte pad[0x320];
    int id;
    byte unused[0x5c];
    byte selected;
};
struct VGui {
    struct Methods {
        void* slots[19];
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
struct PanelSystem {
    struct Methods {
        void* slots[33];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
struct KeySystem {
    struct Methods {
        void* first;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" void* Init_140472FB0(void*, const char*, const char*, int);
}
static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

struct List {
    struct Methods {
        void* a[5];
        void (*Repaint)(List*);
        void* b[50];
        void (*Post)(List*, void*);
    }* methods;
    byte pad[0x280];
    s64 selected;
};
extern "C" void Assign_1404CDEF0(s64*, Panel*);

// @decomp va=0x1404eb0a0 symbol=Section_Select_1404EB0A0 status=cleaned name=vgui::SectionedListPanel::SetSelectedItem subsys=vgui_and_input
extern "C" void Section_Select_1404EB0A0(List* self, Panel* row)
{
    auto& target = self->selected;
    if (Resolve(target) == row)
        return;
    if (Resolve(target))
    {
        auto panel = Resolve(target);
        if (panel->selected)
        {
            panel->selected = 0;
            panel->methods->Invalidate(panel, false, false);
            panel->methods->Repaint(panel);
        }
    }
    Assign_1404CDEF0(&target, row);
    if (Resolve(target))
    {
        auto panel = Resolve(target);
        if (panel->selected != 1)
        {
            panel->methods->State(panel, false);
            panel->selected = 1;
            panel->methods->Invalidate(panel, false, false);
            panel->methods->Repaint(panel);
        }
    }
    self->methods->Repaint(self);
    auto memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 0x50);
    auto message = memory ? Init_140472FB0(memory, "ItemSelected", "itemID", Resolve(target) ? Resolve(target)->id : -1) : nullptr;
    self->methods->Post(self, message);
}
} // namespace src_m5

// --- Merged from zqui_section_wide.cpp ---
namespace src_m6 {
// VGUI: adds a section with a wide-string title to vgui::SectionedListPanel.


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

struct CSectionHeader;
struct Methods
{
    void* (*Handle)(CSectionHeader*);
    void* slots[277];
    void (*Ensure)(CSectionHeader*, int);
};
struct ImageSlot
{
    void* image;
    int spacing;
};
struct CSectionHeader
{
    Methods* methods;
    byte pad[0x90];
    unsigned flags;
    byte pad2[0x1f4];
    ImageSlot* images;
    byte pad3[0x10];
    int count;
    byte pad4[0x18];
    int textIndex;
    byte pad5[0x54];
    int id, color;
    void* owner;
};
struct Surface
{
    struct Table
    {
        void* slots[112];
        void (*Register)(Surface*, void*, bool);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* slots[30];
        void (*Visible)(Panels*, void*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void Panel_UpdateSibling_1404C9710(CSectionHeader*);
extern "C" void Label_Init_1404AAA00(CSectionHeader*, void*, const char*, const char*);
extern "C" void SetText_1404AB7F0(CSectionHeader*, const wchar_t*, bool);
extern "C" void AddSection_1404E99B0(void*, int, CSectionHeader*, void*);
struct Allocator
{
    struct Table
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
    FORCEINLINE void* Allocate(size_t size) { return methods->Allocate(this, size); }
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
extern "C" Methods g_Methods_14138BC78;
extern "C" const char* ClassName_1404E62A0();
static bool g_MessagesRegistered_1696CCB6B;
static bool g_AnimationsRegistered_1696CCB69;
static bool g_VariablesRegistered_1696CCB80;
}

// @decomp va=0x1404e9760 symbol=SectionedList_AddSection_1404E9760 status=cleaned name=vgui::SectionedListPanel::AddSection subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedList_AddSection_1404E9760(void* owner, int id, const wchar_t* name, void* sort)
{
    auto self = static_cast<CSectionHeader*>(Memory()->Allocate(sizeof(CSectionHeader)));
    if (self)
    {
        Label_Init_1404AAA00(self, owner, "SectionHeader", "");
        self->methods = &g_Methods_14138BC78;
        if (!g_MessagesRegistered_1696CCB6B)
        {
            g_MessagesRegistered_1696CCB6B = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        }
    
        if (!g_AnimationsRegistered_1696CCB69)
        {
            g_AnimationsRegistered_1696CCB69 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        }
    
        if (!g_VariablesRegistered_1696CCB80)
        {
            g_VariablesRegistered_1696CCB80 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CSectionHeader");
            entry->className = ClassName_1404E62A0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        }
    
        self->color = 0;
        SetText_1404AB7F0(self, name, false);
        auto panels = g_Panels_14D40B358;
        auto table = panels->methods;
        table->Visible(panels, self->methods->Handle(self), false);
        self->owner = owner;
        self->id = id;
        if (self->textIndex != -1)
        {
            self->methods->Ensure(self, -1);
            if (self->textIndex >= 0)
                self->images[self->textIndex].image = nullptr;
            self->textIndex = -1;
        }
        self->count = 0;
        self->textIndex = -1;
    }
    else
        self = nullptr;
    Panel_UpdateSibling_1404C9710(self);
    auto surface = g_Surface_14D40B3B0;
    auto methods = surface->methods;
    methods->Register(surface, self->methods->Handle(self), true);
    AddSection_1404E99B0(owner, id, self, sort);
}
} // namespace src_m6

// --- Merged from zqui_shutdown.cpp ---
namespace src_m7 {
// Shuts down VGUI state by destroying fonts, clearing panel maps, and shutting down the font manager.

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

using Tree = ContainerPurge::Tree<int>;
using SmallTree = ContainerPurge::Tree<u16>;
struct Node
{
    u16 left, right;
    byte data[16];
};
extern "C" Node* GetNode_14054C540(SmallTree*, u16);
extern "C" void ResetPanelMap_14052CF00(SmallTree*);
extern "C" void ClearPanelMap_14052DE30(SmallTree*);
extern "C" void ResetRegistry_140224560(Tree*);
extern "C" void ClearRegistry_140224700(Tree*);
extern "C" void* g_Graphics_14D40B378;
extern "C" byte Table_14139AA18[], Table_14139A188[], Table_14139A288[], Base_141324A78[];

struct Texture
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Texture*);
        void* reserved;
        void (*Bind)(Texture*, int);
        void* extra[14];
        void (*Destroy)(Texture*);
    }* methods;
};

struct Resource
{
    Texture* texture;
    bool external;

    FORCEINLINE void Clear()
    {
        if (texture && g_Graphics_14D40B378)
        {
            if (!external)
                texture->methods->Release(texture);
            texture = nullptr;
        }
    }
};
struct VGuiState
{
    byte* tables[3];
    byte pad[0x38];
    Resource background;
    Texture* current;
    Resource primary, secondary;
    void* data;
    BufferCleanup::Buffer buffer;
    s64 size;
    byte gap[0x20];
    List events, pending;
    byte unused[0x14];
    int index;
    byte storage[0x10088];
    List queues[3];
    Tree registry;
    byte extra[16];
    SmallTree panels;
    byte other[0x20];
    SmallTree controls;
    void* nodes;
    struct
    {
        void** volatile handles;
        s64 capacity, grow;
        int count;
    } slots;
};

struct Font
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(Font*, int);
    }* methods;
};
struct FontEntry
{
    u16 left, right, parent, color;
    void* name;
    Font* font;
};
struct FontManager
{
    struct Methods
    {
        void* slots[2];
        void (*Shutdown)(FontManager*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[31];
        void (*SetTarget)(Surface*, void*);
    }* methods;
};
struct Events
{
    struct Methods
    {
        void* slots[11];
        void (*Remove)(Events*, int);
    }* methods;
};
extern "C" FontEntry* Links_14052F460(SmallTree*, u16);
extern "C" FontManager g_FontManager_141F0B080;
extern "C" Surface* g_Surface_14D40B310;
extern "C" Events* g_Events_14D40B348;
extern "C" bool g_Registered_14D40BB0A;
extern "C" int g_Handler_14171C19C;
extern "C" __declspec(dllimport) int RemoveFontMemResourceEx(void*);

static FORCEINLINE u16 First(SmallTree* tree, u16 i)
{
    while (Links_14052F460(tree, i)->left != 0xffff)
        i = Links_14052F460(tree, i)->left;
    return i;
}

static FORCEINLINE u16 Next(SmallTree* tree, u16 i)
{
    if (Links_14052F460(tree, i)->right != 0xffff)
        return First(tree, Links_14052F460(tree, i)->right);
    u16 parent = Links_14052F460(tree, i)->parent;
    while (Links_14052F460(tree, Links_14052F460(tree, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = Links_14052F460(tree, i)->parent;
    }
    return parent;
}
}

// @decomp va=0x14053e1f0 symbol=VGuiState_Shutdown_14053E1F0 status=cleaned name=VGuiState_Shutdown subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiState_Shutdown_14053E1F0(VGuiState* self)
{
    auto tree = &self->panels;
    for (int i = First(tree, tree->root); i != 0xffff; i = Next(tree, u16(i)))
    {
        auto font = static_cast<FontEntry*>(self->panels.memory.data)[u16(i)].font;
        if (font)
            font->methods->Destroy(font, 1);
    }
    ResetPanelMap_14052CF00(tree);
    g_FontManager_141F0B080.methods->Shutdown(&g_FontManager_141F0B080);
    self->index = -1;
    self->background.Clear();
    self->primary.Clear();
    self->secondary.Clear();
    if (self->current && g_Graphics_14D40B378)
    {
        self->current->methods->Bind(self->current, -1);
        self->current->methods->Destroy(self->current);
        self->current = nullptr;
    }
    self->queues[0].count = 0;
    BufferCleanup::Purge(self->queues[0].storage);
    self->pending.count = 0;
    BufferCleanup::Purge(self->pending.storage);
    for (int i = 0; i < self->slots.count; ++i)
        RemoveFontMemResourceEx(self->slots.handles[i]);
    self->slots.count = 0;
    self->queues[1].count = 0;
    self->queues[2].count = 0;
    ResetRegistry_140224560(&self->registry);
    g_Surface_14D40B310->methods->SetTarget(g_Surface_14D40B310, nullptr);
    if (g_Events_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Events_14D40B348->methods->Remove(g_Events_14D40B348, g_Handler_14171C19C);
        g_Handler_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
}
} // namespace src_m7

// --- Merged from zqui_slider_init.cpp ---
namespace src_m8 {
// VGUI: constructs a vgui::Slider control and registers its default handlers.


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

struct Slider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Slider*);
    void* slots2[255];
    void (*GetTrackRect)(Slider*, int&, int&, int&, int&);
    void (*Position)(Slider*, int, float&);
};
struct Drag
{
    byte pad[0x78];
    bool enabled;
};
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);
struct Slider
{
    Methods* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0x243];
    bool dragging;
    int thumb[2];
    byte pad3[0x10];
    int range[2];
    int custom[2];
    int value, step;
    void* leftLabel;
    void* rightLabel;
    float thumbWidth;
    void* track;
    void* knob;
    unsigned colors[4];
    int ticks;
    int unused;
    byte flags;
};
extern "C" void Panel_Init_1404C1920(Slider*, void*, const char*);
extern "C" Methods g_Methods_14138D830;
extern "C" const char* ClassName_1404EC5C0();
static bool g_MessagesRegistered_1696CCB9C;
static bool g_AnimationsRegistered_1696CCB94;
static bool g_VariablesRegistered_1696CCB95;
}

// @decomp va=0x1404ec620 symbol=Slider_Init_1404EC620 status=cleaned name=Slider::Slider subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Slider* Slider_Init_1404EC620(Slider* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14138D830;
    if (!g_MessagesRegistered_1696CCB9C)
    {
        g_MessagesRegistered_1696CCB9C = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Slider");
        entry->className = ClassName_1404EC5C0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB94)
    {
        g_AnimationsRegistered_1696CCB94 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Slider");
        entry->className = ClassName_1404EC5C0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB95)
    {
        g_VariablesRegistered_1696CCB95 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Slider");
        entry->className = ClassName_1404EC5C0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    self->colors[0] = 0;
    self->colors[1] = 0;
    self->colors[2] = 0;
    self->colors[3] = 0;
    self->flags &= ~1;
    self->dragging = false;
    self->value = 0;
    self->step = 0;
    self->range[0] = 0;
    self->range[1] = 0;
    self->leftLabel = nullptr;
    self->rightLabel = nullptr;
    self->ticks = 10;
    self->track = nullptr;
    self->knob = nullptr;
    self->thumbWidth = 8.f;
    int x, y, width, height;
    self->methods->GetTrackRect(self, x, y, width, height);
    float position;
    self->methods->Position(self, self->value, position);
    self->thumb[0] = int(position);
    self->thumb[1] = int(position + self->thumbWidth);
    int right = x + width;
    if (self->thumb[1] > right)
    {
        self->thumb[0] = right - int(self->thumbWidth);
        self->thumb[1] = right;
    }
    self->methods->Repaint(self);
    AddActionSignalTarget_1404C8680(self, self);
    self->drag->enabled = true;
    self->custom[0] = 0;
    self->custom[1] = 0;
    self->flags &= ~14;
    return self;
}
} // namespace src_m8

// --- Merged from zqui_slider_ticks.cpp ---
namespace src_m9 {
// VGUI: draws tick marks along a vgui::Slider track.

namespace
{
struct Slider
{
    struct Methods
    {
        void* slots[63];
        bool (*Enabled)(Slider*);
        void* slots2[197];
        void (*GetTrackRect)(Slider*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x2b8];
    float thumbWidth;
    byte pad2[0x14];
    unsigned tickColor, reserved, highlight, shadow;
    int ticks;
};
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, unsigned);
        void* slots2[2];
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

static FORCEINLINE void DrawTicks(Slider* self, int& top, float spacing, float start, unsigned color, int offset)
{
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    for (int i = 0; i <= self->ticks; ++i)
    {
        int x = int(i * spacing + start);
        g_Surface_14D40B3B0->methods->Fill(g_Surface_14D40B3B0, x + offset, top + offset, x + offset + 1, top + offset + 5);
    }
}
}

// @decomp va=0x1404ed350 symbol=Slider_DrawTicks_1404ED350 status=cleaned name=vgui::Slider::DrawTicks subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_DrawTicks_1404ED350(Slider* self)
{
    int x, y, width, height;
    self->methods->GetTrackRect(self, x, y, width, height);
    float start = self->thumbWidth * 0.5f;
    float spacing = (width - self->thumbWidth) / self->ticks;
    y += int(self->thumbWidth);
    if (self->methods->Enabled(self))
        DrawTicks(self, y, spacing, start, self->tickColor, 0);
    else
    {
        DrawTicks(self, y, spacing, start, self->highlight, 1);
        DrawTicks(self, y, spacing, start, self->shadow, 0);
    }
}
} // namespace src_m9

// --- Merged from zqui_state_cleanup.cpp ---
namespace src_m10 {
// Destroys VGUI state tables, controls, slots, and panel map buffers.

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

using Tree = ContainerPurge::Tree<int>;
using SmallTree = ContainerPurge::Tree<u16>;
using Controls = UtlTree::CUtlRBTree<u16, 20>;
extern "C" UtlTree::RBNode<u16, 20>* GetNode_14054C540(Controls*, u16);
extern "C" void ResetPanelMap_14052CF00(SmallTree*);
extern "C" void ClearPanelMap_14052DE30(SmallTree*);
extern "C" void ResetRegistry_140224560(Tree*);
extern "C" void ClearRegistry_140224700(Tree*);
extern "C" void* g_Graphics_14D40B378;
extern "C" byte Table_14139AA18[], Table_14139A188[], Table_14139A288[], Base_141324A78[];

struct Texture
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Texture*);
        void* reserved;
        void (*Bind)(Texture*, int);
        void* extra[14];
        void (*Destroy)(Texture*);
    }* methods;
};

struct Resource
{
    Texture* texture;
    bool external;

    FORCEINLINE void Clear()
    {
        if (texture && g_Graphics_14D40B378)
        {
            if (!external)
                texture->methods->Release(texture);
            texture = nullptr;
        }
    }
};
struct VGuiState
{
    byte* tables[3];
    byte pad[0x38];
    Resource background;
    Texture* current;
    Resource primary, secondary;
    void* data;
    BufferCleanup::Buffer buffer;
    s64 size;
    byte gap[0x20];
    List events, pending;
    byte storage[0x100a0];
    List queues[3];
    Tree registry;
    byte extra[16];
    SmallTree panels;
    byte other[0x20];
    Controls controls;
    void* nodes;
    List slots;
};

using namespace UtlTree;
template<typename Index, typename Count, size_t Size,
    RBNode<Index, Size>* (*Links)(CUtlRBTree<Index, Size>*, Index)>
static FORCEINLINE void RemoveControls(CUtlRBTree<Index, Size>* tree)
{
    constexpr Index invalid = static_cast<Index>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    Index index = 0;
    index = static_cast<Count>(index) >= static_cast<Count>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            // The left and right links occupy the first two index slots of each node.
            static_assert(Size % sizeof(Index) == 0, "Node stride must be a multiple of the index size");
            const size_t offset = index * (Size / sizeof(Index));
            tree->m_pElements[index].m_Right = tree->m_FirstFree;
            reinterpret_cast<Index*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        Index candidate = index + 1;
        if (sizeof(Index) == 2)
        {
            Index next = invalid;
            if (static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated))
                next = candidate;
            index = next;
        }
        else
            index = static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated) ? candidate : invalid;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}

static FORCEINLINE void ReleaseControls(Controls& tree)
{
    RemoveControls<u16, u16, 20, GetNode_14054C540>(&tree);
    tree.m_FirstFree = 0xffff;
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(&tree.m_pElements);
    BufferCleanup::Purge(memory);
    tree.m_LastAlloc = 0xffff;
    BufferCleanup::Purge(memory);
}
}

// @decomp va=0x14053d010 symbol=VGuiState_Destroy_14053D010 status=cleaned name=VGuiState_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiState_Destroy_14053D010(VGuiState* self)
{
    self->tables[0] = Table_14139AA18;
    self->tables[1] = Table_14139A188;
    self->tables[2] = Table_14139A288;
    self->slots.Destroy();
    ReleaseControls(self->controls);
    auto& panels = self->panels;
    ResetPanelMap_14052CF00(&panels);
    ClearPanelMap_14052DE30(&panels);
    ClearPanelMap_14052DE30(&panels);
    BufferCleanup::Purge(panels.memory);
    auto& registry = self->registry;
    ResetRegistry_140224560(&registry);
    ClearRegistry_140224700(&registry);
    ClearRegistry_140224700(&registry);
    BufferCleanup::Purge(registry.memory);
    self->queues[2].Destroy();
    self->queues[1].Destroy();
    self->queues[0].Destroy();
    self->pending.Destroy();
    self->events.Destroy();
    self->size = 0;
    BufferCleanup::Purge(self->buffer);
    self->secondary.Clear();
    self->primary.Clear();
    if (self->current && g_Graphics_14D40B378)
    {
        self->current->methods->Bind(self->current, -1);
        self->current->methods->Destroy(self->current);
        self->current = nullptr;
    }
    self->background.Clear();
    self->tables[1] = Base_141324A78;
    self->tables[0] = Base_141324A78;
}
} // namespace src_m10

// --- Merged from zqui_submenu_position.cpp ---
namespace src_m11 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[7];
        void (*Insets)(Panel*, int&, int&, int&, int&);
        void* slots9[29];
        void (*Show)(Panel*, bool);
        void* slots39[8];
        void* (*Parent)(Panel*);
        void* slots48[17];
        void (*Front)(Panel*);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[6];
        void (*Absolute)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[117];
        void (*Workspace)(Surface*, int&, int&, int&, int&);
    }* methods;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;

static FORCEINLINE void GetSize(Panel* panel, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), w, h);
}
static FORCEINLINE void GetBounds(Panel* panel, int& x, int& y, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->GetPos(panels, panel->methods->Handle(panel), x, y);
    GetSize(panel, w, h);
}
static FORCEINLINE void SetPos(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}
}

static FORCEINLINE void ParentToScreen(Panel* self, int& px, int& py)
{
    int dx, dy;
    auto panels = panels_14D40B358;
    panels->methods->Absolute(panels, self->methods->Parent(self), dx, dy);
    px += dx;
    py += dy;
}

// @decomp va=0x14050e8a0 symbol=Menu_Cascade_14050E8A0 status=cleaned name=vgui::Menu::PositionCascadingMenu subsys=vgui_and_input
extern "C" void Menu_Cascade_14050E8A0(Panel* self)
{
    int pw, ph, px, py;
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, self->methods->Parent(self), pw, ph);
    panels = panels_14D40B358;
    panels->methods->GetPos(panels, self->methods->Parent(self), px, py);
    px += pw;
    py = 0;
    ParentToScreen(self, px, py);
    SetPos(self, px, py);

    int x, y, w, h;
    GetBounds(self, x, y, w, h);
    int sx, sy, sw, sh;
    surface_14D40B3B0->methods->Workspace(surface_14D40B3B0, sx, sy, sw, sh);
    if (x + w > sx + sw)
        x -= w + pw + 2;
    else
        ++x;
    if (y + h > sy + sh)
        y = sy + sh - h - 2;
    else
        --y;
    SetPos(self, x, y);
    self->methods->Front(self);
}
} // namespace src_m11

// --- Merged from zqui_surface_tree.cpp ---
namespace src_m12 {
// VGUI: allocates and initializes a index tree slot, growing pool storage when empty.

// ---------------------------------------------------------------------------
// Source Engine CUtlRBTree node allocation
// ---------------------------------------------------------------------------

struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    int index;

    Tree_Iterator(int i) : index(i) {}
};

template<typename Elem>
struct SurfaceTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    int root;
    int count;
    int m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

    FORCEINLINE bool valid(const Tree_Iterator& i) const
    {
        return i.index < int(m_nAllocationCount);
    }

    FORCEINLINE Tree_Iterator next(const Tree_Iterator& i) const
    {
        int idx = i.index;
        ++idx;
        return valid(idx) ? Tree_Iterator(idx) : Tree_Iterator(-1);
    }

    FORCEINLINE Tree_Iterator first() const
    {
        return valid(0) ? Tree_Iterator(0) : Tree_Iterator(-1);
    }
};

struct SurfaceNode
{
    int left;
    int right;
    u8 data[24];
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(SurfaceTree<Elem>* self, int& limit, int& last)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((int)nNewAlloc < nNewSize)
    {
        if ((int)nNewAlloc == 0 && nNewSize <= -1)
        {
            --nNewAlloc;
        }
        else
        {
            if ((int)nNewSize != nNewSize)
                return;
            while ((int)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = int(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}


extern SurfaceTree<SurfaceNode> g_Tree_141F0B0D0;

// @decomp va=0x14053c050 symbol=AllocTreeNode_14053C050 status=cleaned name=AllocTreeNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int AllocTreeNode_14053C050()
{
    auto self = &g_Tree_141F0B0D0;
    int elem;
    int first = self->m_FirstFree;
    if (first == -1)
    {
        int last = self->m_LastAlloc.index;
        int limit = int(self->m_nAllocationCount);
        auto next = [=](int index, int limit) -> Tree_Iterator {
            if (u32(index) < u32(limit))
            {
                ++index;
                s64 value = -1;
                if (u32(index) < u32(limit)) value = index;
                return Tree_Iterator(int(value));
            }
            unsigned result = first;
            if (limit)
            {
                result = 0;
            }
            return Tree_Iterator(int(result));
        };
        Tree_Iterator candidate = next(last, limit);
        if (u32(candidate.index) >= u32(limit))
        {
            Tree_Grow<SurfaceNode, 1>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[int(elem)].right;
    }
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_m12

// --- Merged from zqui_system_shortcut.cpp ---
namespace src_m13 {
namespace {
struct Persist {
    struct Methods {
        void* slots[2];
        unsigned (*Release)(Persist*);
        void* slots3[3];
        int (*Save)(Persist*, const wchar_t*, int);
    }* methods;
};
struct Link {
    struct Methods {
        int (*Query)(Link*, const void*, Persist**);
        void* addRef;
        unsigned (*Release)(Link*);
        void* slots3[6];
        int (*SetWorkingDirectory)(Link*, const char*);
        void* getArguments;
        int (*SetArguments)(Link*, const char*);
        void* slots12[5];
        int (*SetIcon)(Link*, const char*, int);
        void* slots18[2];
        int (*SetPath)(Link*, const char*);
    }* methods;
};
extern "C" int FileStat_1411BA30C(const char*, void*);
extern "C" const byte linkIID_1412A5700[];
extern "C" const byte linkClass_1412ECD40[];
extern "C" const byte persistIID_1412ECD20[];
extern "C" __declspec(dllimport) int CoCreateInstance(const void*, void*, unsigned, const void*, Link**);
extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned, unsigned, const char*, int, wchar_t*, int);
}

// @decomp va=0x140512af0 symbol=System_Shortcut_140512AF0 status=cleaned name=vgui::System::CreateShortcut subsys=vgui_and_input
extern "C" bool System_Shortcut_140512AF0(void*, const char* name, const char* path, const char* arguments, const char* directory, const char* icon)
{
    bool saved = false;
    char filename[260];
    strcpy(filename, name);
    byte info[56];
    if (FileStat_1411BA30C(name, info) != -1)
        return false;
    Link* link;
    if (CoCreateInstance(linkClass_1412ECD40, nullptr, 1, linkIID_1412A5700, &link) >= 0)
    {
        link->methods->SetPath(link, path);
        link->methods->SetArguments(link, arguments);
        if (directory && *directory)
            link->methods->SetWorkingDirectory(link, directory);
        if (icon && *icon)
            link->methods->SetIcon(link, icon, 0);
        Persist* persist;
        if (link->methods->Query(link, persistIID_1412ECD20, &persist) >= 0)
        {
            wchar_t wide[260];
            MultiByteToWideChar(0, 1, filename, -1, wide, 260);
            if (persist->methods->Save(persist, wide, 1) >= 0)
                saved = true;
            persist->methods->Release(persist);
        }
        link->methods->Release(link);
    }
    return saved;
}
} // namespace src_m13

// --- Merged from zqui_text_size.cpp ---
namespace src_m14 {
namespace {
struct Localize {
    struct Methods {
        void* slots[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
extern "C" Localize* localize_14D40B388;
extern "C" int Measure_140543750(void*, u16, wchar_t*, int, bool, int*, int*);
}

// @decomp va=0x1405438c0 symbol=Text_Size_1405438C0 status=cleaned name=CMatSystemSurface::GetFormattedTextSize subsys=vgui_and_input
extern "C" int Text_Size_1405438C0(void* self, u16 font, int size, bool wrap, int* width, int* height, const char* format, va_list args)
{
    struct Buffers { char adjusted[8192], text[8192]; wchar_t wide[8192]; } buffers;
    auto& adjusted = buffers.adjusted;
    auto& text = buffers.text;
    auto& wide = buffers.wide;
    if (size_t(_vsnprintf(text, sizeof(text), format, args)) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    size_t n = 0;
    auto out = reinterpret_cast<uintptr_t>(adjusted);
    for (auto p = text; *p; ++p)
    {
        switch (*p)
        {
        case 9:
            if (n >= 8192 - 4)
                goto finish;
            *reinterpret_cast<char*>(out++) = ' ';
            ++n;
            *reinterpret_cast<char*>(out++) = ' ';
            ++n;
            *reinterpret_cast<char*>(out++) = ' ';
            ++n;
            *reinterpret_cast<char*>(out) = ' ';
            break;
        case 13:
            --out;
            --n;
            break;
        case '%':
            if (n >= 8192 - 2)
                goto finish;
            *reinterpret_cast<char*>(out++) = '%';
            ++n;
            *reinterpret_cast<char*>(out) = '%';
            break;
        default:
            *reinterpret_cast<char*>(out) = *p != 96 ? *p : 39;
        }
        ++out;
        if (++n >= 8191)
            goto finish;
    }
    _ReadWriteBarrier();
    if (n > 8191)
        n = 8191;
finish:
    adjusted[n] = 0;
    localize_14D40B388->methods->Convert(localize_14D40B388, adjusted, wide, 8192);
    return Measure_140543750(self, font, wide, size, wrap, width, height);
}
} // namespace src_m14

// --- Merged from zqui_texture_upload.cpp ---
namespace src_m15 {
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

struct Material {
    struct Methods {
        void* slots[13];
        void (*Release)(Material*);
        void* slots14[68];
        void (*Refresh)(Material*);
    }* methods;
};
struct Texture {
    struct Methods {
        void* slots[15];
        void (*Release)(Texture*, int);
    }* methods;
};
struct MaterialSystem {
    struct Methods {
        void* slots[101];
        Material* (*CreateMaterial)(MaterialSystem*, const char*, int, KeyValues*);
        void* slots102[11];
        Texture* (*CreateTexture)(MaterialSystem*, const char*, int, int, int, int, int);
    }* methods;
};
struct TextureEntry {
    byte pad[0x10];
    Material* material;
    byte pad2[0x14];
    int width, height;
    int reserved;
    byte flags;
};
extern "C" int textureCounter_1696CCD38;
extern "C" MaterialSystem* materials_14D40B320;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Bind_140539A40(TextureEntry*, Material*);
extern "C" void Update_140539980(TextureEntry*, int, int, const void*, int, int, int);
static FORCEINLINE void SetFlag(KeyValues* keys, const char* name)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        *reinterpret_cast<int*>(&key->data) = 1;
        *reinterpret_cast<byte*>(&key->type) = 2;
    }
}
}

// @decomp va=0x1405396d0 symbol=VGuiTexture_Upload_1405396D0 status=cleaned name=vgui::Texture::Upload subsys=vgui_and_input
extern "C" void VGuiTexture_Upload_1405396D0(TextureEntry* self, const void* data, int width, int height, int format, int filter)
{
    if (!(self->flags & 1))
        return;
    if (!self->material)
    {
        char name[64];
        Format_14047CBE0(name, sizeof(name), "__vgui_texture_%d", textureCounter_1696CCD38);
        ++textureCounter_1696CCD38;
        auto system = materials_14D40B320;
        auto texture = system->methods->CreateTexture(system, name, 4, width, height, format, 0xc0b0c + (filter == 2));
        auto keys = new KeyValues("Basic");
        SetFlag(keys, "$vertexcolor");
        SetFlag(keys, "$vertexalpha");
        SetFlag(keys, "$ignorez");
        SetFlag(keys, "$no_fullbright");
        SetFlag(keys, "$translucent");
        if (auto key = FindKey_1404744E0(keys, "$basetexture", true))
            SetString_140474FD0(key, name);
        system = materials_14D40B320;
        auto material = system->methods->CreateMaterial(system, name, 0, keys);
        material->methods->Refresh(material);
        texture->methods->Release(texture, -1);
        Bind_140539A40(self, material);
        self->height = height;
        self->width = width;
        material->methods->Release(material);
    }
    Update_140539980(self, 0, 0, data, width, height, format);
}
} // namespace src_m15

// --- Merged from zqui_toggle.cpp ---
namespace src_m16 {
// VGui: initializes a CvarToggleCheckButton control.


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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)())
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 0;
    message.type1 = 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Variable
{
    byte pad[0x6c];
    int value;
};
struct Reference
{
    void* handle;
    Variable* variable;
};
extern "C" byte g_Invalid_141F0A3A0;
extern "C" void InitReference_140470740(Reference*, const char*);
extern "C" void SetSelected_14049AE00(void*, bool);

struct Methods;
struct ToggleButton
{
    Methods* methods;
    byte pad[0x490];
    Reference reference;
    bool checked;
    bool modified;
};
extern "C" void CheckButton_Init_14049A740(ToggleButton*, void*, const char*, const char*);
extern "C" void Apply_140496C00();
extern "C" void Checked_14049E22C();
static bool g_Apply_1696CC72C;
static bool g_Checked_1696CC72F;
extern "C" Methods g_Methods_141374640;
extern "C" const char* ClassName_14049DD10();
static bool g_MessagesRegistered_1696CC72B;
static bool g_AnimationsRegistered_1696CC72E;
static bool g_VariablesRegistered_1696CC72D;
}

// @decomp va=0x14049DD20 symbol=CvarToggleCheckButton_Init_14049DD20 status=cleaned name=CvarToggleCheckButton_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ToggleButton* CvarToggleCheckButton_Init_14049DD20(ToggleButton* self, void*, const char*, const char*, const char*, bool)
{
    CheckButton_Init_14049A740(self, nullptr, nullptr, "");
    self->methods = &g_Methods_141374640;
    if (!g_MessagesRegistered_1696CC72B)
    {
        g_MessagesRegistered_1696CC72B = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CvarToggleCheckButton");
        entry->className = ClassName_14049DD10;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "CheckButton");
    }

    if (!g_AnimationsRegistered_1696CC72E)
    {
        g_AnimationsRegistered_1696CC72E = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CvarToggleCheckButton");
        entry->className = ClassName_14049DD10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "CheckButton");
    }

    if (!g_VariablesRegistered_1696CC72D)
    {
        g_VariablesRegistered_1696CC72D = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CvarToggleCheckButton");
        entry->className = ClassName_14049DD10;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "CheckButton");
    }

    Install(g_Apply_1696CC72C, "CvarToggleCheckButton", "ApplyChanges", Apply_140496C00);
    Install(g_Checked_1696CC72F, "CvarToggleCheckButton", "CheckButtonChecked", Checked_14049E22C);
    InitReference_140470740(&self->reference, "");
    self->modified = false;
    if (self->reference.handle != &g_Invalid_141F0A3A0)
    {
        self->checked = self->reference.variable->value != 0;
        SetSelected_14049AE00(self, self->checked);
    }
    AddActionSignalTarget_1404C8680(self, self);
    return self;
}
} // namespace src_m16

// --- Merged from zqui_tree_clear.cpp ---
namespace src_m17 {
using namespace UtlTree;

extern "C" RBNode<u16, 16>* RBTree_Links_140481d30(CUtlRBTree<u16, 16>*, u16);
// @decomp va=0x1404810a0 symbol=TreeRemoveAll_1404810A0 status=cleaned name=sub_1404810a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1404810A0(CUtlRBTree<u16, 16>* tree)
{
    RemoveAll<u16, u16, 16, RBTree_Links_140481d30>(tree);
}
} // namespace src_m17

// --- Merged from zqui_tree_edit.cpp ---
namespace src_m18 {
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

    FORCEINLINE KeyValues(const char* name, const char* key, const char* text, const char* key2, const char* text2)
    {
        keyName = 0;
        symbolLow = 0;
        *reinterpret_cast<unsigned*>(&type) = 0;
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
        if (auto value = FindKey_1404744E0(this, key2, true))
            SetString_140474FD0(value, text2);
    }
};

struct Tree
{
    byte reserved[0x27c];
    byte flags;
};
struct Label
{
    struct Methods
    {
        void* slots[46];
        Label* (*Parent)(Label*);
        void* slots47[9];
        void (*PostActionSignal)(Label*, KeyValues*);
        void* slots57[11];
        void (*SetCursor)(Label*, int);
        void* slots69[3];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots73[166];
        void (*SetText)(Label*, const char*);
        void* slots240[2];
        void (*GetText)(Label*, char*, int);
        void* slots243[42];
        void (*SetEditable)(Label*, bool);
    }* methods;
    byte reserved[0x764];
    bool editing;
    byte pad[3];
    byte original[0x30];
    Tree* tree;
};
extern "C" const char* String_14047FB40(void*);
}

// @decomp va=0x140504310 symbol=TreeLabel_Finish_140504310 status=cleaned name=vgui::TreeNodeText::FinishEditing subsys=vgui_and_input
extern "C" void TreeLabel_Finish_140504310(Label* self, bool cancel)
{
    if (!self->editing)
        return;
    self->tree->flags &= ~0x10;
    self->methods->SetEditable(self, false);
    self->methods->SetCursor(self, 2);
    self->editing = false;
    char text[1024];
    self->methods->GetText(self, text, sizeof(text));
    if (!strcmp(text, String_14047FB40(self->original)))
        return;
    if (cancel)
    {
        self->methods->SetText(self, String_14047FB40(self->original));
        auto parent = self->methods->Parent(self);
        parent->methods->InvalidateLayout(parent, false, false);
    }
    else
    {
        auto message = new KeyValues("LabelChanged", "original", String_14047FB40(self->original), "changed", text);
        self->methods->PostActionSignal(self, message);
    }
}
} // namespace src_m18

// --- Merged from zqui_tree_expand.cpp ---
namespace src_m19 {
namespace {
struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Tree {
    struct Methods {
        void* slots[72];
        void (*Layout)(Tree*, bool, bool);
        void* slots73[179];
        void (*Select)(Tree*, int, bool, bool, bool);
        void* slots253[6];
        int (*FirstSelected)(Tree*);
        void* slots260[35];
        void (*Expand)(Tree*, int);
        void* slots296[3];
        void (*ClearChildren)(Tree*, int);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
};
struct Node {
    struct Methods {
        void* slots[239];
        void (*Navigate)(Node*, Node*);
    }* methods;
    byte pad[0x274];
    int id, parent;
    byte unused[0x24];
    int children;
    int reserved;
    bool expanded;
    byte pad2[0x17];
    void* image;
    byte pad3[16];
    Tree* tree;
    int spare;
    byte flags;
};
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);
extern "C" void Update_140505C90(Node*);
}

// @decomp va=0x140505a20 symbol=Tree_Expand_140505A20 status=cleaned name=vgui::TreeNode::SetExpanded subsys=vgui_and_input
extern "C" void Tree_Expand_140505A20(Node* self, bool expanded)
{
    self->expanded = expanded;
    if (expanded)
    {
        if (self->children < 1)
        {
            self->tree->methods->Expand(self->tree, self->id);
            if (self->children < 1)
            {
                self->flags &= ~1;
                self->expanded = false;
                goto layout;
            }
        }
        SetText_1404FEE10(self->image, "-", nullptr, 0);
    }
    else
    {
        SetText_1404FEE10(self->image, "+", nullptr, 0);
        if ((self->flags & 1) && self->children > 0)
            self->tree->methods->ClearChildren(self->tree, self->id);
        int selected = self->tree->methods->FirstSelected(self->tree);
        if (selected != -1)
        {
            auto tree = self->tree;
            auto node = tree->entries[selected].node;
            {
                Tree* owner = node->tree;
                int index = node->parent;
                if (unsigned(index) >= owner->limit || index > owner->last)
                    goto update;
                s64 slot = index;
                if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
                    owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
                    goto update;
                node = owner->entries[slot].node;
            }
            while (node)
            {
                if (node == self)
                {
                    tree->methods->Select(tree, self->id, true, true, true);
                    break;
                }
                Tree* owner = node->tree;
                int index = node->parent;
                if (unsigned(index) >= owner->limit || index > owner->last)
                    goto update;
                if (owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].prev == index &&
                    owner->entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].next != index)
                    goto update;
                node = owner->entries[index].node;
            }
        }
    }
update:
    Update_140505C90(self);
layout:
    self->tree->methods->Layout(self->tree, false, false);
}
} // namespace src_m19

// --- Merged from zqui_tree_getrange.cpp ---
namespace src_m20 {
namespace
{
struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Picks {
    BufferCleanup::Buffer storage;
    int count;
    FORCEINLINE ~Picks()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
struct Node
{
    byte pad[0x27c];
    int id;
    byte gap[0x10];
    Node** children;
    byte gap2[0x10];
    int count, reserved;
    bool expanded;
};
struct Tree
{
    byte pad[0x2d8];
    Node* root;
};
struct Output
{
    int* data;
    s64 capacity, grow;
    int count;
};
extern "C" void Grow_1401E9C50(Output*, s64);
extern "C" void Append_14029F440(Picks*);
extern "C" void Range_140507180(Node*, Picks*, bool&, bool&, int, int);
}

// @decomp va=0x140509aa0 symbol=Tree_GetRange_140509AA0 status=cleaned name=vgui::TreeView::GetItemsInRange subsys=vgui_and_input
extern "C" void Tree_GetRange_140509AA0(Tree* tree, int start, int target, Output* out)
{
    auto root = tree->root;
    struct Selection {
        bool finished;
        Picks picks;
    } selection;
    auto& picks = selection.picks;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage.data), _mm_setzero_si128());
    picks.storage.growSize = 0;
    picks.count = 0;
    {
        bool done = false;
        auto& finished = selection.finished;
        finished = done;
        alignas(16) bool started = false;
        if (root->id == start || root->id == target) {
            started = true;
            Append_14029F440(&picks);
            *static_cast<Node**>(picks.storage.data) = root;
            if (start == target)
                goto select;
        }
        if (root->expanded) {

            int count = root->count;
            for (int i = 0; i < count; ++i) {
                if (!done) {
                    Range_140507180(root->children[i], &picks, finished, started, start, target);
                    done = finished;
                }
            }
        }
    }
select:
    int count = picks.count;
    for (int i = 0; i < count; ++i) {
        auto item = static_cast<Node**>(picks.storage.data)[i];
        int index = out->count;
        s64 extra = index + 1 - out->capacity;
        if (extra > 0)
            Grow_1401E9C50(out, extra);
        ++out->count;
        out->data[index] = item->id;
    }
}
} // namespace src_m20

// --- Merged from zqui_tree_insert.cpp ---
namespace src_m21 {
// VGui: inserts an entry into a 32-bit indexed panel red-black tree.

namespace
{
using Entry = void*;

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* RBTree_Links32_1404966d0(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void UtlTree_InsertRebalance_140496760(Tree*, int);
}

// @decomp va=0x1404964a0 symbol=InsertPanelTreeEntry_1404964A0 status=cleaned name=InsertPanelTreeEntry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int InsertPanelTreeEntry_1404964A0(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = RBTree_Links32_1404966d0(tree, index)->left;
            left = true;
        }
        else
        {
            index = RBTree_Links32_1404966d0(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1401F88A0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    UtlTree_InsertRebalance_140496760(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}
} // namespace src_m21

// --- Merged from zqui_tree_layout.cpp ---
namespace src_m22 {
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
struct Node : Panel
{
    byte pad[0x274];
    int id;
    byte reserved[8];
    KeyValues* data;
    byte pad2[0x24];
    int width;
    byte pad3[8];
    Panel* label;
    byte pad4[16];
    Panel* divider;
    Panel* tree;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" void BaseLayout_1404C91E0(Node*);
extern "C" void SizeToContents_1404FC770(Panel*);
extern "C" void UpdateNode_140505C90(Node*);
}

// @decomp va=0x140505690 symbol=TreeNode_Layout_140505690 status=cleaned name=vgui::TreeNode::PerformLayout subsys=vgui_and_input
extern "C" void TreeNode_Layout_140505690(Node* self)
{
    BaseLayout_1404C91E0(self);
    int x = GetInt(self->data, "SelectedImage") || GetInt(self->data, "Image") ? 40 : 20;
    auto system = panels_14D40B358;
    system->methods->SetPos(system, self->label->methods->Handle(self->label), x, 0);
    SizeToContents_1404FC770(self->label);
    int w, h;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->label->methods->Handle(self->label), w, h);
    w += 10;
    const int height = self->tree->methods->GetRowHeight(self->tree, self->id);
    const int width = w;
    system = panels_14D40B358;
    Panel* label = self->label;
    auto panels = system;
    panels->methods->SetSize(panels, label->methods->Handle(label), width, height);
    x += w;
    const int nodeHeight = self->tree->methods->GetRowHeight(self->tree, self->id);
    system = panels_14D40B358;
    system->methods->SetSize(system, self->methods->Handle(self), x, nodeHeight);
    if (self->divider)
    {
        system = panels_14D40B358;
        system->methods->SetSize(system, self->divider->methods->Handle(self->divider), x, 3);
    }
    self->width = x;
    UpdateNode_140505C90(self);
}
} // namespace src_m22

// --- Merged from zqui_tree_parent.cpp ---
namespace src_m23 {
namespace {
struct Node;
struct Entry {
    Node* node;
    int prev, next;
};
struct Tree {
    struct Methods {
        void* slots[72];
        void (*Layout)(Tree*, bool, bool);
        void* slots73[179];
        void (*Select)(Tree*, int, bool, bool, bool);
        void* slots253[6];
        int (*FirstSelected)(Tree*);
        void* slots260[35];
        void (*Expand)(Tree*, int);
        void* slots296[3];
        void (*ClearChildren)(Tree*, int);
    }* methods;
    byte pad[0x278];
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    FORCEINLINE Node* Get(int index)
    {
        if (unsigned(index) >= limit || index > last)
            return nullptr;
        s64 slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index));
        if (entries[index].prev == index && entries[index].next != index)
            return nullptr;
        return entries[slot].node;
    }
    FORCEINLINE Node* Lookup(int index)
    {
        if (unsigned(index) >= limit || index > last)
            return nullptr;
        if (entries[index].prev == index && entries[index].next != index)
            return nullptr;
        return entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))].node;
    }
};
struct Node {
    struct Methods {
        void* slots[239];
        void (*Navigate)(Node*, Node*);
    }* methods;
    byte pad[0x274];
    int id, parent;
    byte unused[0x24];
    int children;
    int reserved;
    bool expanded;
    byte pad2[0x17];
    void* image;
    byte pad3[16];
    Tree* tree;
    int spare;
    byte flags;
    FORCEINLINE Node* Parent()
    {
        return tree->Get(parent);
    }
};
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);
extern "C" void Update_140505C90(Node*);
extern "C" void Reveal_140506180(Node*, Node*);
}

// @decomp va=0x1405067d0 symbol=TreeNode_RevealParent status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_RevealParent(Node* node, bool navigate)
{
    auto parent = node->tree->Lookup(node->parent);
    if (!parent)
        return;
    Reveal_140506180(node->Parent(), node);
    if (navigate)
        node->methods->Navigate(node, parent);
}

// @decomp va=0x140506610 symbol=Tree_Parent_140506610 status=cleaned name=vgui::TreeNode::SelectParent subsys=vgui_and_input
extern "C" void Tree_Parent_140506610(Node* node, bool navigate)
{
    auto self = node->Parent();
    if (!self)
        return;
    node->tree->methods->Select(node->tree, self->id, true, true, true);
    if (self->tree->Lookup(self->parent))
        Reveal_140506180(self->tree->Lookup(self->parent), self);
    if (navigate)
        node->methods->Navigate(node, self);
    else
    {
        self->expanded = true;
        if (self->children < 1)
        {
            self->tree->methods->Expand(self->tree, self->id);
            if (self->children < 1)
            {
                self->flags &= ~1;
                self->expanded = false;
                goto layout;
            }
        }
        SetText_1404FEE10(self->image, "-", nullptr, 0);
        Update_140505C90(self);
    layout:
        self->tree->methods->Layout(self->tree, false, false);
    }
}
} // namespace src_m23
