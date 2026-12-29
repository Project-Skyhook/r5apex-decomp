// VGUI: constructs a vgui::SectionedListPanel control and registers its default handlers.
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
