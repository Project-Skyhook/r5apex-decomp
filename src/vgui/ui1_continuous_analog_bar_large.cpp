// Source Engine vgui: ContinuousAnalogBar_Create implementation.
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
extern "C" void AnalogBar_Init_140482F60(Panel*);
extern "C" Panel::Methods g_ContinuousAnalogBarMethods_14136C6F0;
extern "C" void* CreateContinuousAnalogBar_140482F00();
static bool g_MessagesRegistered_1696CC604;
static bool g_AnimationsRegistered_1696CC60B;
static bool g_VariablesRegistered_1696CC606;
}

// @decomp va=0x1404839c0 symbol=ContinuousAnalogBar_Create_1404839C0 status=cleaned name=ContinuousAnalogBar_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ContinuousAnalogBar_Create_1404839C0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2b0));
    if (self)
    {
        AnalogBar_Init_140482F60(self);
        self->methods = &g_ContinuousAnalogBarMethods_14136C6F0;

        if (!g_MessagesRegistered_1696CC604)
        {
            g_MessagesRegistered_1696CC604 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ContinuousAnalogBar");
            entry->factory = CreateContinuousAnalogBar_140482F00;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "AnalogBar");
        }

        if (!g_AnimationsRegistered_1696CC60B)
        {
            g_AnimationsRegistered_1696CC60B = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ContinuousAnalogBar");
            entry->factory = CreateContinuousAnalogBar_140482F00;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnalogBar");
        }

        if (!g_VariablesRegistered_1696CC606)
        {
            g_VariablesRegistered_1696CC606 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ContinuousAnalogBar");
            entry->factory = CreateContinuousAnalogBar_140482F00;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "AnalogBar");
        }

        return self;
    }
    return nullptr;
}
