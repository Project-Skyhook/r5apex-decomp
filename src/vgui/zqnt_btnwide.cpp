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

struct Methods;
struct Button
{
    Methods* methods;
    byte pad[0x318];
    u16 flags;
    byte pad2[0x2e];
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
extern "C" void Label_Init_1404AAA00(Button*, void*, const char*, const char*);
extern "C" void Label_Init_1404AAE00(Button*, void*, const char*, const wchar_t*);
extern "C" void SetupButton_140497820(Button*);
extern "C" void SetCommand_140498E80(Button*, const char*);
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
}

// @decomp va=0x140497440 symbol=Button_Wide_140497440 status=cleaned name=Button::Button subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Button* Button_Wide_140497440(Button* self, void* parent, const char* name, const wchar_t* text, void*, const char*)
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
    auto* next = self->states;
    size_t remaining;
    _addcarry_u64(0, 7, 0, &remaining);
    do
    {
        auto& state = *next;
        state.data = nullptr;
        state.capacity = 0;
        state.grow = 0;
        state.count = 0;
        ++next;
    } while (--remaining);
    SetupButton_140497820(self);
    return self;
}

// @decomp va=0x140496ff0 symbol=Button_Init_140496FF0 status=cleaned name=Button::Button subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Button* Button_Init_140496FF0(Button* self, void* parent, const char* name, const char* text, void* target, const char* command)
{
    Label_Init_1404AAA00(self, parent, name, text);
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
    auto* next = self->states;
    size_t remaining;
    _addcarry_u64(0, 7, 0, &remaining);
    do
    {
        auto& state = *next;
        state.data = nullptr;
        state.capacity = 0;
        state.grow = 0;
        state.count = 0;
        ++next;
    } while (--remaining);
    SetupButton_140497820(self);

    if (target && command)
    {
        AddActionSignalTarget_1404C8680(self, target);
        SetCommand_140498E80(self, command);
    }
    return self;
}
