// VGUI: constructs a vgui::TreeView control and registers its default handlers.
#include <intrin.h>
#include "tier0/platform.h"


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

struct TreeView;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, TreeView*);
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
extern "C" ScrollBar* ScrollBar_Init_1404E39A0(void*, TreeView*, const char*, bool);
struct Child
{
    struct Table
    {
        void* (*Handle)(Child*);
        void* slots[37];
        void (*Visible)(Child*, bool);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* slots[2];
        void (*Pos)(Panels*, void*, int, int);
    }* methods;
};
extern "C" Child::Table g_ChildMethods_141391FD8;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void InitChild_1404C0570(Child*, TreeView*);
struct TreeView
{
    Methods* methods;
    byte pad[0x274];
    byte key;
    void* items;
    s64 capacity, grow;
    int head, tail, free, count, allocated, last;
    void* elements;
    ScrollBar* horizontal;
    ScrollBar* vertical;
    int rowHeight, spacing;
    void* root;
    void* images;
    void* compare;
    int font;
    void* selected;
    s64 selectedCapacity, selectedGrow;
    int selectedCount;
    Child* content;
    int editing;
    bool multi, focus;
};
extern "C" void Panel_Init_1404C1920(TreeView*, void*, const char*);
extern "C" Methods g_Methods_14138FFA0;
extern "C" const char* ClassName_140281DD0();
static bool g_MessagesRegistered_1696CCC0A;
static bool g_AnimationsRegistered_1696CCC0B;
static bool g_VariablesRegistered_1696CCC1B;
static bool g_Moved_1696CCC1C;
extern "C" void Moved_14050A648();
}

// @decomp va=0x140507610 symbol=TreeView_Init_140507610 status=cleaned name=TreeView::TreeView subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeView* TreeView_Init_140507610(TreeView* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14138FFA0;
    if (!g_MessagesRegistered_1696CCC0A)
    {
        g_MessagesRegistered_1696CCC0A = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TreeView");
        entry->className = ClassName_140281DD0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCC0B)
    {
        g_AnimationsRegistered_1696CCC0B = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TreeView");
        entry->className = ClassName_140281DD0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCC1B)
    {
        g_VariablesRegistered_1696CCC1B = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TreeView");
        entry->className = ClassName_140281DD0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Moved_1696CCC1C, "TreeView", "ScrollBarSliderMoved", Moved_14050A648, "position");
    self->items = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->last = -1;
    _ReadWriteBarrier();
    self->elements = self->items;
    auto allocator = g_MemAlloc_14D40B538;
    self->head = -1;
    self->tail = -1;
    self->free = -1;
    self->count = 0;
    self->allocated = 0;
    self->selected = nullptr;
    self->selectedCapacity = 0;
    self->selectedGrow = 0;
    self->selectedCount = 0;
    self->multi = false;
    self->focus = false;
    self->rowHeight = 20;
    self->spacing = 0;
    self->images = nullptr;
    self->root = nullptr;
    self->compare = nullptr;
    self->font = 0;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    Child* child = (Child*)allocator->Allocate(0x278);
    if (child)
    {
        InitChild_1404C0570(child, self);
        child->methods = &g_ChildMethods_141391FD8;
    }
    else
        child = nullptr;
    self->content = child;
    child->methods->Visible(child, true);
    child = self->content;
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pos(panels, child->methods->Handle(child), 0, 0);
    auto memory = Memory()->Allocate(0x2c8);
    auto horizontal = memory ? ScrollBar_Init_1404E39A0(memory, self, "HorizScrollBar", false) : nullptr;
    self->horizontal = horizontal;
    horizontal->methods->SetTarget(horizontal, self);
    self->horizontal->methods->Visible(self->horizontal, false);
    memory = Memory()->Allocate(0x2c8);
    auto vertical = memory ? ScrollBar_Init_1404E39A0(memory, self, "VertScrollBar", true) : nullptr;
    self->vertical = vertical;
    vertical->methods->Visible(vertical, false);
    self->vertical->methods->SetTarget(self->vertical, self);
    self->editing = -1;
    self->key = 0x48;
    return self;
}
