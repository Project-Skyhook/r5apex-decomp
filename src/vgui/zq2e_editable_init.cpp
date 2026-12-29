#include "tier0/platform.h"
#include <intrin.h>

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
    message.type1 = key ? 10 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct EditablePanel
{
    Methods* methods;
    byte reserved[0x280];
    Methods* focusMethods;
    long long current, defaultButton, active;
    EditablePanel* owner;
    bool enabled;
};
// Keep the focus manager's initial handle writes separate from its reset.
FORCEINLINE EditablePanel* Focus(EditablePanel* self)
{
    return reinterpret_cast<EditablePanel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(self))));
}

extern "C" Methods g_Methods_141376200;
extern "C" void Panel_Init_1404C1920(EditablePanel*, void*, const char*);
extern "C" void Setup_14049E8B0(EditablePanel*);
extern "C" void Default_1404A08E0();
extern "C" void Current_1404A08D4();
extern "C" void Find_1404A08EC();
static bool g_Default_1696CC753;
static bool g_Current_1696CC755;
static bool g_Find_1696CC752;
extern "C" Methods g_Methods_141375858;
extern "C" const char* ClassName_140281CC0();
static bool g_MessagesRegistered_1696CC754;
static bool g_AnimationsRegistered_1696CC751;
static bool g_VariablesRegistered_1696CC756;
}

// @decomp va=0x14049e5b0 symbol=EditablePanel_Init_14049E5B0 status=cleaned name=vgui::EditablePanel::EditablePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE EditablePanel* EditablePanel_Init_14049E5B0(EditablePanel* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_141375858;
    if (!g_MessagesRegistered_1696CC754)
    {
        g_MessagesRegistered_1696CC754 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "EditablePanel");
        entry->className = ClassName_140281CC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC751)
    {
        g_AnimationsRegistered_1696CC751 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "EditablePanel");
        entry->className = ClassName_140281CC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC756)
    {
        g_VariablesRegistered_1696CC756 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "EditablePanel");
        entry->className = ClassName_140281CC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Default_1696CC753, "EditablePanel", "DefaultButtonSet", Default_1404A08E0, "button");
    Install(g_Current_1696CC755, "EditablePanel", "CurrentDefaultButtonSet", Current_1404A08D4, "button");
    Install(g_Find_1696CC752, "EditablePanel", "FindDefaultButton", Find_1404A08EC);
    self->focusMethods = &g_Methods_141376200;
    Focus(self)->current = -1;
    Focus(self)->defaultButton = -1;
    self->active = -1;
    Focus(self)->owner = self;
    Focus(self)->active = -1;
    self->enabled = false;
    self->current = -1;
    self->defaultButton = -1;
    Setup_14049E8B0(self);
    return self;
}
