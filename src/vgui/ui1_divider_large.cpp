// Source Engine vgui: Divider_Init implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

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

extern "C" Panel::Methods g_DividerMethods_1413750B8;
extern "C" void* CreateDivider_14049E340();
static bool g_MessagesRegistered_1696CC744;
static bool g_AnimationsRegistered_1696CC750;
static bool g_VariablesRegistered_1696CC734;
}

// @decomp va=0x14049e3a0 symbol=Divider_Init_14049E3A0 status=cleaned name=Divider_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Divider_Init_14049E3A0(Panel* self, Panel* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_DividerMethods_1413750B8;

    if (!g_MessagesRegistered_1696CC744)
    {
        g_MessagesRegistered_1696CC744 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Divider");
        entry->factory = CreateDivider_14049E340;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC750)
    {
        g_AnimationsRegistered_1696CC750 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Divider");
        entry->factory = CreateDivider_14049E340;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC734)
    {
        g_VariablesRegistered_1696CC734 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Divider");
        entry->factory = CreateDivider_14049E340;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    auto manager = g_PanelManager_14D40B358;
    manager->methods->SetSize(manager, self->methods->Handle(self), 128, 2);
    return self;
}
