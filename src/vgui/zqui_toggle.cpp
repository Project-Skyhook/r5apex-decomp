// VGui: initializes a CvarToggleCheckButton control.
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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)())
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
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

struct Variable
{
    byte pad[0x6c];
    int value;
};
struct Reference
{
    void* handle;
    Variable* variable;
};
extern "C" byte g_Invalid_141F0A3A0;
extern "C" void InitReference_140470740(Reference*, const char*);
extern "C" void SetSelected_14049AE00(void*, bool);

struct Methods;
struct ToggleButton
{
    Methods* methods;
    byte pad[0x490];
    Reference reference;
    bool checked;
    bool modified;
};
extern "C" void CheckButton_Init_14049A740(ToggleButton*, void*, const char*, const char*);
extern "C" void Apply_140496C00();
extern "C" void Checked_14049E22C();
static bool g_Apply_1696CC72C;
static bool g_Checked_1696CC72F;
extern "C" Methods g_Methods_141374640;
extern "C" const char* ClassName_14049DD10();
static bool g_MessagesRegistered_1696CC72B;
static bool g_AnimationsRegistered_1696CC72E;
static bool g_VariablesRegistered_1696CC72D;
}

// @decomp va=0x14049DD20 symbol=CvarToggleCheckButton_Init_14049DD20 status=cleaned name=CvarToggleCheckButton_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ToggleButton* CvarToggleCheckButton_Init_14049DD20(ToggleButton* self, void*, const char*, const char*, const char*, bool)
{
    CheckButton_Init_14049A740(self, nullptr, nullptr, "");
    self->methods = &g_Methods_141374640;
    if (!g_MessagesRegistered_1696CC72B)
    {
        g_MessagesRegistered_1696CC72B = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CvarToggleCheckButton");
        entry->className = ClassName_14049DD10;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "CheckButton");
    }

    if (!g_AnimationsRegistered_1696CC72E)
    {
        g_AnimationsRegistered_1696CC72E = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CvarToggleCheckButton");
        entry->className = ClassName_14049DD10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "CheckButton");
    }

    if (!g_VariablesRegistered_1696CC72D)
    {
        g_VariablesRegistered_1696CC72D = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CvarToggleCheckButton");
        entry->className = ClassName_14049DD10;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "CheckButton");
    }

    Install(g_Apply_1696CC72C, "CvarToggleCheckButton", "ApplyChanges", Apply_140496C00);
    Install(g_Checked_1696CC72F, "CvarToggleCheckButton", "CheckButtonChecked", Checked_14049E22C);
    InitReference_140470740(&self->reference, "");
    self->modified = false;
    if (self->reference.handle != &g_Invalid_141F0A3A0)
    {
        self->checked = self->reference.variable->value != 0;
        SetSelected_14049AE00(self, self->checked);
    }
    AddActionSignalTarget_1404C8680(self, self);
    return self;
}

