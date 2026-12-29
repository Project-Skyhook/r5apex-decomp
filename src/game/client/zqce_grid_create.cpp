// Client UI: constructs and initializes a GridButton panel control.
#include "tier0/platform.h"

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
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

static FORCEINLINE void Install(bool& installed, const char* event, void (*handler)())
{
    struct Registration
    {
        const char* event;
        bool* installed;
        PanelMethod method;
    } registration;
    registration.event = event;
    registration.installed = &installed;
    if (*registration.installed)
        return;
    *registration.installed = true;
    auto& raw = registration.method;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), "GridButton");
    PanelMessage message;
    message.name = registration.event;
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

struct GridButton {
    const void* methods;
    byte pad008[0x778 - 8];
    int index;
    bool placeholder;
};
extern "C" void RuiButton_Create_140938BD0(GridButton*, void*, const char*, const char*);
extern "C" const char g_EmptyString_141324120[];
extern "C" const byte g_GridButtonMethods_141484800[];
extern "C" void OnSetFocus_1404D6260();
extern "C" void OnButtonSelected_140496BF4();
static bool g_MessagesRegistered_1696E98A2;
extern "C" bool g_AnimationsRegistered_1696E9B01;
extern "C" bool g_VariablesRegistered_1696E98CC;
extern "C" bool g_SetFocusRegistered_1696E9B29;
extern "C" bool g_ButtonSelectedRegistered_1696E98A3;
}

// @decomp va=0x14092ea00 symbol=GridButton_Create status=cleaned name=GridButton_Create subsys=client_entities
extern "C" DECOMP_NOINLINE GridButton* GridButton_Create(GridButton* button, void* parent, const char* name, int index, bool placeholder) {
    RuiButton_Create_140938BD0(button, parent, name, g_EmptyString_141324120);
    button->methods = g_GridButtonMethods_141484800;
    const Factory factory = reinterpret_cast<Factory>(GridButton_Create);
    if (!g_MessagesRegistered_1696E98A2) {
        g_MessagesRegistered_1696E98A2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GridButton");
        entry->factory = factory;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiButton");
    }
    if (!g_AnimationsRegistered_1696E9B01) {
        g_AnimationsRegistered_1696E9B01 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GridButton");
        entry->factory = factory;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "RuiButton");
    }
    if (!g_VariablesRegistered_1696E98CC) {
        g_VariablesRegistered_1696E98CC = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GridButton");
        entry->factory = factory;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "RuiButton");
    }
    Install(g_SetFocusRegistered_1696E9B29, "SetFocus", OnSetFocus_1404D6260);
    Install(g_ButtonSelectedRegistered_1696E98A3, "ButtonSelected", OnButtonSelected_140496BF4);
    button->placeholder = placeholder;
    button->index = index;
    return button;
}

