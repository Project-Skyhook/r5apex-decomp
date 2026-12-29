// Client UI: constructs and initializes a URL button control.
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

struct Methods;
struct Button
{
    Methods* methods;
    byte pad[0x316];
    bool pressed, armed;
    byte reserved[20];
    int x, y;
};
extern "C" void Button_Init_1404AAA00(Button*, void*, const char*, const char*);
extern "C" void Setup_140925730(Button*);
extern "C" void Press_140511930();
extern "C" void Hotkey_1409268F4();
extern "C" void SetState_1404A81C8();
static bool g_Press_1696E9778;
static bool g_Hotkey_1696E9769;
static bool g_SetState_1696E9780;
extern "C" Methods g_Methods_14147E550;
extern "C" const char* Create_140925390();
static bool g_MessagesRegistered_1696E97B5;
static bool g_AnimationsRegistered_1696E97A2;
static bool g_VariablesRegistered_1696E97A0;
}

// @decomp va=0x140925400 symbol=URLButton_Init_140925400 status=cleaned name=URLButton_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Button* URLButton_Init_140925400(Button* self, void* parent = nullptr,
    const char* name = nullptr, const char* text = "URLButton", void* target = nullptr, const char* command = nullptr)
{
    Button_Init_1404AAA00(self, nullptr, nullptr, "URLButton");
    self->methods = &g_Methods_14147E550;
    if (!g_MessagesRegistered_1696E97B5)
    {
        g_MessagesRegistered_1696E97B5 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "URLButton");
        entry->className = Create_140925390;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
    }

    if (!g_AnimationsRegistered_1696E97A2)
    {
        g_AnimationsRegistered_1696E97A2 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "URLButton");
        entry->className = Create_140925390;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
    }

    if (!g_VariablesRegistered_1696E97A0)
    {
        g_VariablesRegistered_1696E97A0 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "URLButton");
        entry->className = Create_140925390;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
    }

    Install(g_Press_1696E9778, "URLButton", "PressButton", Press_140511930);
    Install(g_Hotkey_1696E9769, "URLButton", "Hotkey", Hotkey_1409268F4);
    Install(g_SetState_1696E9780, "URLButton", "SetState", SetState_1404A81C8, "state");
    self->pressed = self->armed = false;
    _WriteBarrier();
    self->x = self->y = 0;
    Setup_140925730(self);
    return self;
}
