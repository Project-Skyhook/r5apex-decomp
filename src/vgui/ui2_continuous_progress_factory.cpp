// Source Engine vgui: ContinuousProgressBar_Create implementation.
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

extern "C" void InitProgressBar_1404D7C00(Panel*, Panel*, const char*);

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
extern "C" Panel::Methods g_ContinuousProgressBarMethods_141383FA0;
extern "C" void* CreateContinuousProgressBar_1404D7BA0();
static bool g_MessagesRegistered_1696CCA28;
static bool g_AnimationsRegistered_1696CCA00;
static bool g_VariablesRegistered_1696CC9F8;
}

// @decomp va=0x1404d83b0 symbol=ContinuousProgressBar_Create_1404D83B0 status=cleaned name=ContinuousProgressBar_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ContinuousProgressBar_Create_1404D83B0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2a8));
    if (self)
    {
        InitProgressBar_1404D7C00(self, nullptr, nullptr);
        self->methods = &g_ContinuousProgressBarMethods_141383FA0;

        if (!g_MessagesRegistered_1696CCA28)
        {
            g_MessagesRegistered_1696CCA28 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ContinuousProgressBar");
            entry->factory = CreateContinuousProgressBar_1404D7BA0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ProgressBar");
        }

        if (!g_AnimationsRegistered_1696CCA00)
        {
            g_AnimationsRegistered_1696CCA00 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ContinuousProgressBar");
            entry->factory = CreateContinuousProgressBar_1404D7BA0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ProgressBar");
        }

        if (!g_VariablesRegistered_1696CC9F8)
        {
            g_VariablesRegistered_1696CC9F8 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ContinuousProgressBar");
            entry->factory = CreateContinuousProgressBar_1404D7BA0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ProgressBar");
        }

        return self;
    }
    return nullptr;
}
