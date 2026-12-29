#include <intrin.h>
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
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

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
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* event, void (*handler)(), int type, const char* key)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "AnalogBar");
    message.name = event;
    message.method = raw;
    message.count = 1;
    message.type1 = type;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    UtlVec96_AddToTail(map, &message);
}

struct AnalogBar
{
    void** methods;
    byte panel[0xd8];
    u32 foreground;
    byte padding[0x19c];
    int segment;
    u32 progressBits;
    int gap;
    int segmentWidth;
    int inset;
    const char* variable;
    union { u64 style; struct { float multiple; u32 color; }; };
};
extern "C" void Panel_Init_1404C1920(AnalogBar*, void*, const char*);
extern "C" void SetAnalogValue_140483CA8();
extern "C" void DialogVariables_140483CB4();
extern "C" bool g_SetAnalogValueRegistered_1696CC60A;
extern "C" bool g_DialogVariablesRegistered_1696CC605;
extern "C" void* g_Methods_14136BF58[];
extern "C" void* Create_140482DF0();
static bool g_MessagesRegistered_1696CC609;
extern "C" bool g_AnimationsRegistered_1696CC607;
extern "C" bool g_VariablesRegistered_1696CC608;
}

// @decomp va=0x140482f60 symbol=InitAnalogBar_140482F60 status=cleaned name=AnalogBar::AnalogBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnalogBar* InitAnalogBar_140482F60(AnalogBar* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = g_Methods_14136BF58;
    if (!g_MessagesRegistered_1696CC609)
    {
        g_MessagesRegistered_1696CC609 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "AnalogBar");
        entry->factory = Create_140482DF0;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC607)
    {
        g_AnimationsRegistered_1696CC607 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnalogBar");
        entry->factory = Create_140482DF0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC608)
    {
        g_VariablesRegistered_1696CC608 = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "AnalogBar");
        entry->factory = Create_140482DF0;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_SetAnalogValueRegistered_1696CC60A, "SetAnalogValue", SetAnalogValue_140483CA8, 4, "analogValue");
    Install(message, g_DialogVariablesRegistered_1696CC605, "DialogVariables", DialogVariables_140483CB4, 7, nullptr);
    u32 color = self->foreground;
    static_cast<volatile AnalogBar*>(self)->progressBits = 0;
    self->variable = nullptr;
    self->segment = 0;
    static_cast<volatile AnalogBar*>(self)->style = 0x40000000;
    self->gap = 2;
    self->segmentWidth = 6;
    self->inset = 0;
    static_cast<volatile AnalogBar*>(self)->color = color;
    return self;
}
