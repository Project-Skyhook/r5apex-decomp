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
    alignas(16) PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 1 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct PanelList;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, PanelList*);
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
extern "C" ScrollBar* ScrollBar_Init_1404E39A0(void*, PanelList*, const char*, bool);
extern "C" void OnItemSelected_1404AE3D0();
static bool registered_1696E98CE;
extern "C" void OnItemAdded_1406BD854();
static bool registered_1696E98BD;
extern "C" void OnItemRemoved_1404AE3DC();
static bool registered_1696E9B78;
extern "C" void ScrollBarSliderMoved_1404E1C9C();
static bool registered_1696E98B4;
extern "C" void ChildResized_1404E1C84();
static bool registered_1696E97DC;
extern "C" const char* ClassName_140927020();
static bool g_MessagesRegistered_1696E9B73;
static bool g_AnimationsRegistered_1696E9B0F;
static bool g_VariablesRegistered_1696E9B79;
extern "C" const char* ClassName_140940940();
static bool g_MessagesRegistered_1696E9B5C;
static bool g_AnimationsRegistered_1696E9898;
static bool g_VariablesRegistered_1696E9B0D;

struct Schemes
{
    struct Table
    {
        void* reserved[4];
        int (*Default)(Schemes*);
        void* gap[10];
        int (*Scale)(Schemes*, int, int);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* reserved[48];
        int (*Scheme)(Panels*, void*);
    }* methods;
};
struct Methods
{
    void* reserved[47];
    void* (*Parent)(PanelList*);
};
struct EditablePanel { Methods* methods; };
struct PanelList
{
    Methods* methods;
    byte base[0xfc];
    int scheme;
    byte flags;
    byte pad[0x1cf];
    int selection;
    byte gap[12];
    void* items;
    s64 capacity, grow;
    int count;
    int extra;
    byte state;
    byte info[0x7f];
    EditablePanel* region;
    void* selected;
    ScrollBar* vertical;
    void* down;
    void* up;
    void* progress;
    int spacing, columns;
    bool wrap, skip, dragging;
    void* focus;
};
extern "C" Methods list_14148B940, region_14148DE50;
extern "C" Schemes* schemes_14D40B3A8;
extern "C" Panels* panels_14D40B358;
extern "C" void InitEditable_14049E5B0(void*, PanelList*, const char*);
extern "C" void* InitLabel_1404AAA00(void*, PanelList*, const char*, const char*);
}

// @decomp va=0x140940A00 symbol=GenericPanelList_Init_140940A00 status=cleaned name=GenericPanelList::GenericPanelList subsys=hud_and_rui
extern "C" PanelList* GenericPanelList_Init_140940A00(PanelList* self)
{
    InitEditable_14049E5B0(self, nullptr, nullptr);
    self->methods = &list_14148B940;
    if (!g_MessagesRegistered_1696E9B73)
    {
        g_MessagesRegistered_1696E9B73 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GenericPanelList");
        entry->className = ClassName_140927020;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }

    if (!g_AnimationsRegistered_1696E9B0F)
    {
        g_AnimationsRegistered_1696E9B0F = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GenericPanelList");
        entry->className = ClassName_140927020;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }

    if (!g_VariablesRegistered_1696E9B79)
    {
        g_VariablesRegistered_1696E9B79 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GenericPanelList");
        entry->className = ClassName_140927020;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    Install(registered_1696E98CE, "GenericPanelList", "OnItemSelected", OnItemSelected_1404AE3D0, "panelName");
    Install(registered_1696E98BD, "GenericPanelList", "OnItemAdded", OnItemAdded_1406BD854, "panelName");
    Install(registered_1696E9B78, "GenericPanelList", "OnItemRemoved", OnItemRemoved_1404AE3DC, "panelName");
    Install(registered_1696E98B4, "GenericPanelList", "ScrollBarSliderMoved", ScrollBarSliderMoved_1404E1C9C);
    Install(registered_1696E97DC, "GenericPanelList", "ChildResized", ChildResized_1404E1C84);

    auto schemes = schemes_14D40B3A8;
    self->items = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->columns = 1;
    self->wrap = false;
    self->skip = false;
    self->state = 0;
    _ReadWriteBarrier();
    self->selected = nullptr;
    int scheme = self->scheme;
    if (!scheme)
    {
        if (self->methods->Parent(self))
        {
            auto panels = panels_14D40B358;
            scheme = panels->methods->Scheme(panels, self->methods->Parent(self));
        }
        else
            scheme = schemes_14D40B3A8->methods->Default(schemes_14D40B3A8);
    }
    self->spacing = schemes->methods->Scale(schemes, scheme, 4);
    auto allocator = g_MemAlloc_14D40B538;
    self->dragging = false;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    auto region = static_cast<EditablePanel*>(allocator->Allocate(0x2d8));
    if (region)
    {
        InitEditable_14049E5B0(region, self, "ListItemRegion");
        region->methods = &region_14148DE50;
        if (!g_MessagesRegistered_1696E9B5C)
        {
            g_MessagesRegistered_1696E9B5C = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel_PassNavigationToParent");
            entry->className = ClassName_140940940;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
        }

        if (!g_AnimationsRegistered_1696E9898)
        {
            g_AnimationsRegistered_1696E9898 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel_PassNavigationToParent");
            entry->className = ClassName_140940940;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
        }

        if (!g_VariablesRegistered_1696E9B0D)
        {
            g_VariablesRegistered_1696E9B0D = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel_PassNavigationToParent");
            entry->className = ClassName_140940940;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
        }

    }
    else
        region = nullptr;
    auto scrollMemory = g_MemAlloc_14D40B538;
    self->region = region;
    if (!scrollMemory)
        g_MemAlloc_14D40B538 = scrollMemory = CreateGlobalMemAlloc_140462930();
    auto memory = scrollMemory->Allocate(0x2c8);
    auto scroll = memory ? ScrollBar_Init_1404E39A0(memory, self, "ScrVerticalScroll", true) : nullptr;
    self->vertical = scroll;
    scroll->methods->SetTarget(scroll, self);
    self->vertical->methods->Visible(self->vertical, false);
    memory = Memory()->Allocate(0x318);
    self->down = memory ? InitLabel_1404AAA00(memory, self, "LblDownArrow", "#GameUI_Icons_DOWN_ARROW") : nullptr;
    memory = Memory()->Allocate(0x318);
    self->up = memory ? InitLabel_1404AAA00(memory, self, "LblUpArrow", "#GameUI_Icons_UP_ARROW") : nullptr;
    memory = Memory()->Allocate(0x318);
    self->progress = memory ? InitLabel_1404AAA00(memory, self, "LblScrollProgress", "") : nullptr;
    self->flags |= 8;
    self->focus = nullptr;
    self->selection = 0;
    return self;
}
