#include <intrin.h>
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
extern "C" bool Less_140206820(const int&, const int&);
struct ControllerMap : Panel
{
    struct Tree
    {
        bool (*compare)(const int&, const int&);
        void* volatile nodes;
        volatile size_t capacity, growSize;
        volatile unsigned rootAndCount, freeAndLast;
        void* volatile elements;
    } tree;
};
extern "C" Panel::Methods g_CControllerMapMethods_141373E68;
extern "C" void* CreateCControllerMap_14049CB40();
static bool g_MessagesRegistered_1696CC72A;
static bool g_AnimationsRegistered_1696CC728;
static bool g_VariablesRegistered_1696CC729;
}

// @decomp va=0x14049d1f0 symbol=CControllerMap_Create_14049D1F0 status=cleaned name=CControllerMap_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* CControllerMap_Create_14049D1F0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2b0));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = &g_CControllerMapMethods_141373E68;

        if (!g_MessagesRegistered_1696CC72A)
        {
            g_MessagesRegistered_1696CC72A = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CControllerMap");
            entry->factory = CreateCControllerMap_14049CB40;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }

        if (!g_AnimationsRegistered_1696CC728)
        {
            g_AnimationsRegistered_1696CC728 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CControllerMap");
            entry->factory = CreateCControllerMap_14049CB40;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }

        if (!g_VariablesRegistered_1696CC729)
        {
            g_VariablesRegistered_1696CC729 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CControllerMap");
            entry->factory = CreateCControllerMap_14049CB40;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }

        auto& tree = static_cast<ControllerMap*>(self)->tree;
        tree.compare = nullptr;
        tree.nodes = nullptr;
        tree.capacity = 0;
        tree.growSize = 0;
        tree.rootAndCount = 0xffff;
        tree.freeAndLast = 0xffffffff;
        tree.elements = nullptr;
        if (!tree.compare)
        {
            _ReadWriteBarrier();
            tree.compare = Less_140206820;
        }
        return self;
    }
    return nullptr;
}
