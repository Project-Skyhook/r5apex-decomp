// Source Engine gameui: CMouseMovementCapturePanel_Create implementation.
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
extern "C" Panel::Methods g_CMouseMovementCapturePanelMethods_14148FB18;
extern "C" void* CreateCMouseMovementCapturePanel_140979A90();
static bool g_MessagesRegistered_1696E9C79;
static bool g_AnimationsRegistered_1696E9C7A;
static bool g_VariablesRegistered_1696E9BC6;
}

// @decomp va=0x140979c90 symbol=CMouseMovementCapturePanel_Create_140979C90 status=cleaned name=CMouseMovementCapturePanel_Create subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Panel* CMouseMovementCapturePanel_Create_140979C90()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x288));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = &g_CMouseMovementCapturePanelMethods_14148FB18;

        if (!g_MessagesRegistered_1696E9C79)
        {
            g_MessagesRegistered_1696E9C79 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CMouseMovementCapturePanel");
            entry->factory = CreateCMouseMovementCapturePanel_140979A90;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696E9C7A)
        {
            g_AnimationsRegistered_1696E9C7A = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CMouseMovementCapturePanel");
            entry->factory = CreateCMouseMovementCapturePanel_140979A90;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696E9BC6)
        {
            g_VariablesRegistered_1696E9BC6 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CMouseMovementCapturePanel");
            entry->factory = CreateCMouseMovementCapturePanel_140979A90;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        reinterpret_cast<byte*>(self)[0x284] = 0;
        return self;
    }
    return nullptr;
}
