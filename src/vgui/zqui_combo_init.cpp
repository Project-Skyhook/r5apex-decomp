// VGUI: constructs a vgui::ComboBox control and registers its default handlers.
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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr, int type = 2)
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
    message.type1 = key ? type : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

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
struct Methods;
struct ComboBox;
struct Menu
{
    struct Table
    {
        void* slots[54];
        void (*SetTarget)(Menu*, ComboBox*);
        void* other[221];
        void (*SetLines)(Menu*, int);
        void (*SetType)(Menu*, int);
    }* methods;
};
struct ArrowButton
{
    struct Table
    {
        void* slots[54];
        void (*SetTarget)(ArrowButton*, ComboBox*);
        void* other[261];
        void (*SetCommand)(ArrowButton*, const char*);
    }* methods;
    byte pad[0x328];
    int activation;
    byte other[0x134];
    int state;
};
struct ComboBox
{
    Methods* methods;
    byte pad[0x768];
    Menu* menu;
    ArrowButton* button;
    bool open;
    int direction, offset;
};
extern "C" ArrowButton::Table g_ArrowMethods_141372690;
extern "C" void TextEntry_Init_1404EF2C0(ComboBox*, void*, const char*);
extern "C" void Button_Init_140496FF0(ArrowButton*, ComboBox*, const char*, const char*, void*, const char*);
extern "C" Menu* Menu_Init_14050C1B0(void*, ComboBox*, const char*);
extern "C" void SetEditable_1404F5150(ComboBox*, bool);
extern "C" void SetMultiline_1404F8520(ComboBox*, bool);
extern "C" Methods g_Methods_1413730A0;
extern "C" const char* ClassName_14049B0A0();
static bool g_MessagesRegistered_1696CC708;
static bool g_AnimationsRegistered_1696CC6FC;
static bool g_VariablesRegistered_1696CC718;
static bool g_ActivateItem_1696CC6FD;
extern "C" void ActivateItem_14049CA34();
static bool g_MenuClose_1696CC70A;
extern "C" void MenuClose_14049CA1C();
static bool g_MenuItemSelected_1696CC709;
extern "C" void MenuItemSelected_14049CA28();
static bool g_SetText_1696CC70B;
extern "C" void SetText_140496BE8();
}

// @decomp va=0x14049b3c0 symbol=ComboBox_Init_14049B3C0 status=cleaned name=ComboBox::ComboBox subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ComboBox* ComboBox_Init_14049B3C0(ComboBox* self, void* parent, const char* name, int lines, bool editable)
{
    TextEntry_Init_1404EF2C0(self, parent, name);
    self->methods = &g_Methods_1413730A0;
    if (!g_MessagesRegistered_1696CC708)
    {
        g_MessagesRegistered_1696CC708 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ComboBox");
        entry->className = ClassName_14049B0A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "TextEntry");
    }

    if (!g_AnimationsRegistered_1696CC6FC)
    {
        g_AnimationsRegistered_1696CC6FC = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ComboBox");
        entry->className = ClassName_14049B0A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "TextEntry");
    }

    if (!g_VariablesRegistered_1696CC718)
    {
        g_VariablesRegistered_1696CC718 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ComboBox");
        entry->className = ClassName_14049B0A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "TextEntry");
    }

    Install(g_ActivateItem_1696CC6FD, "ComboBox", "ActivateItem", ActivateItem_14049CA34, "itemID", 2);
    Install(g_MenuClose_1696CC70A, "ComboBox", "MenuClose", MenuClose_14049CA1C);
    Install(g_MenuItemSelected_1696CC709, "ComboBox", "MenuItemSelected", MenuItemSelected_14049CA28);
    Install(g_SetText_1696CC70B, "ComboBox", "SetText", SetText_140496BE8, "text", 8);
    SetEditable_1404F5150(self, editable);
    SetMultiline_1404F8520(self, false);

    void* memory = Memory()->Allocate(0x598);
    auto menu = memory ? Menu_Init_14050C1B0(memory, self, nullptr) : nullptr;
    self->menu = menu;
    menu->methods->SetTarget(menu, self);
    self->menu->methods->SetType(self->menu, 2);

    auto button = static_cast<ArrowButton*>(Memory()->Allocate(0x470));
    if (button)
    {
        Button_Init_140496FF0(button, self, nullptr, "u", nullptr, nullptr);
        button->methods = &g_ArrowMethods_141372690;
        _ReadWriteBarrier();
        button->state = 0;
        button->activation = 1;
    }
    else
        button = nullptr;
    self->button = button;
    button->methods->SetCommand(button, "ButtonClicked");
    self->button->methods->SetTarget(self->button, self);
    self->menu->methods->SetLines(self->menu, lines);
    self->open = false;
    self->direction = 3;
    self->offset = 0;
    return self;
}


