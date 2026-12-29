// Client entities: configures split-screen viewport state.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace ClientSplitScreen
{
struct Viewport
{
    int x, y, width, height;
    int reserved[2];

    void Set(int left, int top, int w, int h)
    {
        x = left;
        y = top;
        width = w;
        height = h;
    }
};

struct Slots
{
    int* ids;
    s64 capacity, growth;
    int count;
};
struct ConVar { byte pad[0x6C]; int value; };
struct Allocator { void** methods; };

extern "C" {
extern int g_PlayerCount_14171FDAC;
extern Viewport g_Viewports_16859ABF0[];
extern Viewport g_Screen_16859ACC0;
extern ConVar* g_SingleView_1422D9018;
extern ConVar* g_Vertical_1422E0A78;
extern Allocator* g_Allocator_14D40B538;
Allocator* GetAllocator_140462930();
void UtlMem4_Grow(Slots*, s64);
}

// @decomp va=0x14074cae0 symbol=Client_SetSplitScreen status=cleaned name=Client_SetSplitScreen subsys=client_entities
extern "C" void Client_SetSplitScreen(void*, int, int, int width, int height)
{
    int players = g_PlayerCount_14171FDAC;
    g_Screen_16859ACC0.Set(0, 0, width, height);
    Slots slots;
    slots.ids = nullptr;
    slots.capacity = 0;
    slots.growth = 0;
    slots.count = 0;
    UtlMem4_Grow(&slots, 1);
    int* ids = slots.ids;
    ids[0] = 0;

    auto* views = g_Viewports_16859ABF0;
    switch (players)
    {
    case 2:
        if (g_SingleView_1422D9018->value)
        {
            views[ids[0]].Set(0, 0, width, height);
            views[ids[1]].Set(width, height, 1, 1);
        }
        else if (g_Vertical_1422E0A78->value)
        {
            int w = width / 2;
            views[ids[0]].Set(0, 0, w, height);
            views[ids[1]].Set(w, 0, w, height);
        }
        else
        {
            int h = height / 2;
            views[ids[0]].Set(0, 0, width, h);
            views[ids[1]].Set(0, h, width, h);
        }
        break;
    case 3:
    {
        int w = width / 2, h = height / 2;
        views[ids[0]].Set((width - w) / 2, 0, w, h);
        views[ids[1]].Set(0, h, w, h);
        views[ids[2]].Set(w, h, w, h);
    }
        break;
    default:
        views[ids[0]].Set(0, 0, width, height);
        break;
    case 4:
    {
        int w = width / 2, h = height / 2;
        views[ids[0]].Set(0, 0, w, h);
        views[ids[1]].Set(w, 0, w, h);
        views[ids[2]].Set(0, h, w, h);
        views[ids[3]].Set(w, h, w, h);
    }
        break;
    }

    if (slots.growth >= 0)
    {
        Allocator* alloc = g_Allocator_14D40B538;
        if (!alloc)
            g_Allocator_14D40B538 = alloc = GetAllocator_140462930();
        reinterpret_cast<void(*)(Allocator*, int*)>(alloc->methods[5])(alloc, ids);
    }
}
}
