// VGUI: constructs a vgui::MenuItem control and registers its default handlers (wide-string text).
// @decomp-ltcg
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

struct Methods;
struct Button
{
    Methods* methods;
    byte pad[0x318];
    u16 flags;
    byte pad2[0xe];
    int activation;
    byte gapToImages[0x1c];
    void* images[4];
    byte pad3[0x10];
    struct State
    {
        void* data;
        long long capacity;
        long long grow;
        int count;
    } states[7];
};
extern "C" Methods g_Methods_141370EA0;
extern "C" const char* ClassName_140496F80();
extern "C" void Label_Init_1404AAE00(Button*, void*, const char*, const wchar_t*);
extern "C" void SetupButton_140497820(Button*);

static bool g_MessagesRegistered_1696CC6E2;
static bool g_AnimationsRegistered_1696CC6E1;
static bool g_VariablesRegistered_1696CC6E8;
extern "C" void PressButton_14049A320();
static bool g_PressButton_1696CC6D5;
extern "C" void Hotkey_14049A308();
static bool g_Hotkey_1696CC6D6;
extern "C" void SetAsDefaultButton_14049A314();
static bool g_SetAsDefaultButton_1696CC6D4;
extern "C" void SetAsCurrentDefaultButton_14049A32C();
static bool g_SetAsCurrentDefaultButton_1696CC6D7;
extern "C" void SetState_140496C48();
static bool g_SetState_1696CC6E0;

extern "C"
{
// The wide constructor takes the same optional target and command as the narrow overload.
static DECOMP_NOINLINE Button* Button_Wide_140497440(Button* self, void* parent, const char* name, const wchar_t* text, void*, const char*)
{
    Label_Init_1404AAE00(self, parent, name, text);
    self->methods = &g_Methods_141370EA0;
    if (!g_MessagesRegistered_1696CC6E2)
    {
        g_MessagesRegistered_1696CC6E2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
    }

    if (!g_AnimationsRegistered_1696CC6E1)
    {
        g_AnimationsRegistered_1696CC6E1 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
    }

    if (!g_VariablesRegistered_1696CC6E8)
    {
        g_VariablesRegistered_1696CC6E8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
    }

    Install(g_PressButton_1696CC6D5, "Button", "PressButton", PressButton_14049A320);
    Install(g_Hotkey_1696CC6D6, "Button", "Hotkey", Hotkey_14049A308);
    Install(g_SetAsDefaultButton_1696CC6D4, "Button", "SetAsDefaultButton", SetAsDefaultButton_14049A314, "state");
    Install(g_SetAsCurrentDefaultButton_1696CC6D7, "Button", "SetAsCurrentDefaultButton", SetAsCurrentDefaultButton_14049A32C, "state");
    Install(g_SetState_1696CC6E0, "Button", "SetState", SetState_140496C48, "state");
    self->flags = 0;
    self->images[0] = nullptr;
    self->images[1] = nullptr;
    self->images[2] = nullptr;
    self->images[3] = nullptr;
    for (auto* next = self->states; next != self->states + 7; ++next)
    {
        auto& state = *next;
        state.data = nullptr;
        state.capacity = 0;
        state.grow = 0;
        state.count = 0;
    }
    SetupButton_140497820(self);
    return self;
}
}

struct MenuItem : Button
{
    byte gap[16];
    void* subMenu;
    bool checkable;
    byte pad3[0x1f];
    void* icon;
    void* check;
};
extern "C" Methods g_Methods_14137FF08;
extern "C" const char* ClassName_1404BC400();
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

// @decomp va=0x1404bc9f0 symbol=MenuItem_Wide_1404BC9F0 status=cleaned name=MenuItem::MenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuItem* MenuItem_Wide_1404BC9F0(MenuItem* self, void* parent, const char* name, const wchar_t* text, void* subMenu, bool checkable)
{
    Button_Wide_140497440(self, parent, name, text, nullptr, nullptr);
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
