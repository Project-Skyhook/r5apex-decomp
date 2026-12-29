#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CvarToggle_Create.
// ---------------------------------------------------------------------------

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
struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Methods;
struct Toggle
{
    Methods* methods;
    byte pad[0x490];
    void* variable;
};
extern "C" void CheckButton_Init_14049A740(Toggle*, void*, const char*, const char*);
extern "C" void Checked_140496C00();
static bool g_Checked_1696E9788;
extern "C" Methods g_Methods_14147D908;
extern "C" void* Create_140923460();
static bool g_MessagesRegistered_1696E97C4;
static bool g_AnimationsRegistered_1696E97C5;
static bool g_VariablesRegistered_1696E9789;
}

// @decomp va=0x140923470 symbol=CvarToggle_Create_140923470 status=cleaned name=CvarToggle_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Toggle* CvarToggle_Create_140923470()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Toggle*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x4a8));
    if (self)
    {
        CheckButton_Init_14049A740(self, nullptr, nullptr, "CvarToggleCheckButton");
        self->methods = &g_Methods_14147D908;
        if (!g_MessagesRegistered_1696E97C4)
        {
            g_MessagesRegistered_1696E97C4 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CCvarToggleCheckButton");
            entry->factory = Create_140923460;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::CheckButton");
        }

        if (!g_AnimationsRegistered_1696E97C5)
        {
            g_AnimationsRegistered_1696E97C5 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CCvarToggleCheckButton");
            entry->factory = Create_140923460;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::CheckButton");
        }

        if (!g_VariablesRegistered_1696E9789)
        {
            g_VariablesRegistered_1696E9789 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CCvarToggleCheckButton");
            entry->factory = Create_140923460;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::CheckButton");
        }

        Install(g_Checked_1696E9788, "CCvarToggleCheckButton", "CheckButtonChecked", Checked_140496C00);
        self->variable = nullptr;
        AddActionSignalTarget_1404C8680(self, self);
    }
    else
    {
        self = nullptr;
    }
    return self;
}
