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
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "ProgressBar");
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

struct ProgressBar
{
    void** methods;
    byte panel[0x278];
    int segment;
    u32 progressBits;
    int gap;
    int segmentWidth;
    s64 inset;
    const char* variable;
};
extern "C" void Panel_Init_1404C1920(ProgressBar*, void*, const char*);
extern "C" void SetProgress_140483CA8();
extern "C" void DialogVariables_140483CB4();
extern "C" bool g_SetProgressRegistered_1696CCA18;
extern "C" bool g_DialogVariablesRegistered_1696CC9E8;
extern "C" void* g_Methods_141384738[];
extern "C" void* Create_1404D7A90();
static bool g_MessagesRegistered_1696CC9E9;
extern "C" bool g_AnimationsRegistered_1696CCA08;
extern "C" bool g_VariablesRegistered_1696CCA30;
}

// @decomp va=0x1404d7c00 symbol=InitProgressBar_1404D7C00 status=cleaned name=ProgressBar::ProgressBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ProgressBar* InitProgressBar_1404D7C00(ProgressBar* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = g_Methods_141384738;
    if (!g_MessagesRegistered_1696CC9E9)
    {
        g_MessagesRegistered_1696CC9E9 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "ProgressBar");
        entry->factory = Create_1404D7A90;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCA08)
    {
        g_AnimationsRegistered_1696CCA08 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ProgressBar");
        entry->factory = Create_1404D7A90;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCA30)
    {
        g_VariablesRegistered_1696CCA30 = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "ProgressBar");
        entry->factory = Create_1404D7A90;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_SetProgressRegistered_1696CCA18, "SetProgress", SetProgress_140483CA8, 4, "progress");
    Install(message, g_DialogVariablesRegistered_1696CC9E8, "DialogVariables", DialogVariables_140483CB4, 7, nullptr);
    static_cast<volatile ProgressBar*>(self)->progressBits = 0;
    self->variable = nullptr;
    self->segment = 0;
    self->gap = 4;
    self->segmentWidth = 8;
    self->inset = 4;
    return self;
}
