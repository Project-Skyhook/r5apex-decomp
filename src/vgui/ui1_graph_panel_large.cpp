// Source Engine vgui: GraphPanel_Create implementation.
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

struct GraphPanel : Panel
{
    void* volatile points;
    volatile size_t capacity, growSize;
    int head, tail, firstFree, count, allocated;
    volatile int lastAlloc;
    void* elements;
    float range, reserved, last;
    bool paused;
    float low, high;
    bool scale;
    void* lines;
    size_t lineCapacity, lineGrow;
    int lineCount;
    int reserved2;
    int xGap, yGap;
};
extern "C" Panel::Methods g_GraphPanelMethods_141379668;
extern "C" void* CreateGraphPanel_1404A82E0();
static bool g_MessagesRegistered_1696CC7A8;
static bool g_AnimationsRegistered_1696CC7B8;
static bool g_VariablesRegistered_1696CC7B9;
}

// @decomp va=0x1404a82f0 symbol=GraphPanel_Create_1404A82F0 status=cleaned name=GraphPanel_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* GraphPanel_Create_1404A82F0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x300));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = &g_GraphPanelMethods_141379668;

        if (!g_MessagesRegistered_1696CC7A8)
        {
            g_MessagesRegistered_1696CC7A8 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GraphPanel");
            entry->factory = CreateGraphPanel_1404A82E0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696CC7B8)
        {
            g_AnimationsRegistered_1696CC7B8 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GraphPanel");
            entry->factory = CreateGraphPanel_1404A82E0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696CC7B9)
        {
            g_VariablesRegistered_1696CC7B9 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GraphPanel");
            entry->factory = CreateGraphPanel_1404A82E0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        auto graph = static_cast<GraphPanel*>(self);
        graph->points = nullptr;
        graph->capacity = 0;
        graph->growSize = 0;
        graph->lastAlloc = -1;
        graph->elements = graph->points;
        graph->head = -1;
        graph->tail = -1;
        graph->firstFree = -1;
        graph->count = graph->allocated = 0;
        graph->lines = nullptr;
        graph->lineCapacity = 0;
        graph->lineGrow = 0;
        graph->lineCount = 0;
        graph->range = 100.0f;
        graph->reserved = 0;
        graph->low = 0;
        graph->high = 1.0f;
        graph->scale = true;
        graph->last = 0;
        graph->paused = false;
        graph->xGap = 2;
        graph->yGap = 2;
    }
    else
        self = nullptr;
    return self;
}
