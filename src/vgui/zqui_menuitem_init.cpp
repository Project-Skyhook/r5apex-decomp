// VGUI: constructs a vgui::MenuItem control and registers its default handlers.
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
