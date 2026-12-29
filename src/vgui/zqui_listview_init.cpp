// VGUI: constructs a vgui::ListViewPanel control and registers its default handlers.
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
