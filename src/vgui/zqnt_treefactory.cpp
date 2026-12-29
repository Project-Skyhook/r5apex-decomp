#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    void** methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
    void* volatile root;
    struct Items
    {
        void* volatile data;
        volatile u64 capacity;
        volatile s64 growth;
        volatile int count;
    } rows;
    volatile int topRow;
    volatile int rowHeight;
    Items selection;
    volatile int currentRow;
};
static_assert(sizeof(Panel) == 0x2d8, "Tree view list size");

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
extern "C" void* g_CTreeViewListControlMethods_1413931D0[];
extern "C" void* CreateCTreeViewListControl_14050A760();
static bool g_MessagesRegistered_1696CCC2D;
static bool g_AnimationsRegistered_1696CCC38;
static bool g_VariablesRegistered_1696CCC2C;
}

// @decomp va=0x14050a770 symbol=CTreeViewListControl_Create_14050A770 status=cleaned name=CTreeViewListControl_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* CTreeViewListControl_Create_14050A770()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2d8));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = g_CTreeViewListControlMethods_1413931D0;

        if (!g_MessagesRegistered_1696CCC2D)
        {
            g_MessagesRegistered_1696CCC2D = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CTreeViewListControl");
            entry->factory = CreateCTreeViewListControl_14050A760;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696CCC38)
        {
            g_AnimationsRegistered_1696CCC38 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CTreeViewListControl");
            entry->factory = CreateCTreeViewListControl_14050A760;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696CCC2C)
        {
            g_VariablesRegistered_1696CCC2C = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CTreeViewListControl");
            entry->factory = CreateCTreeViewListControl_14050A760;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        self->rows.data = nullptr;
        self->rows.capacity = 0;
        self->rows.growth = 0;
        self->rows.count = 0;
        self->selection.data = nullptr;
        self->selection.capacity = 0;
        self->selection.growth = 0;
        self->selection.count = 0;
        self->root = nullptr;
        self->currentRow = -1;
        self->topRow = 0;
        self->rowHeight = 20;
        self = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->flags |= 0x20;
        return self;
    }
    return nullptr;
}
