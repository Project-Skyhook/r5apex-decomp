// Source Engine vgui: CVGui::ActivateContext implementation.
#include "tier0/platform.h"

namespace
{
struct Context
{
    int inputContext;
    u16 previous;
    u16 next;
};

struct ContextList
{
    Context* contexts;
    s64 capacity;
    s64 growSize;
    u16 head;
    u16 tail;
    u16 free;
    u16 count;
    u16 allocated;
    u16 last;
    Context* memory;
};

struct VGui
{
    struct Methods
    {
        void* reserved[29];
        void (*ActivateContext)(VGui*, int);
    }* methods;
    byte fields[0x58];
    int dispatchDepth;
    byte internals[0x24];
    ContextList list;
    int active;
    Context defaultContext;
};

struct Input
{
    struct Methods
    {
        void* reserved[74];
        void (*RunFrame)(Input*);
        void* others[16];
        void (*DestroyContext)(Input*, int);
        void* unused;
        void (*ActivateContext)(Input*, int);
    }* methods;
};
extern "C" Input g_Input_1641E58D0;
extern "C" void DispatchMessages_140528B40(VGui*);
}

// @decomp va=0x140528140 symbol=ActivateGuiContext_140528140 status=cleaned name=CVGui::ActivateContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ActivateGuiContext_140528140(VGui* gui, int index)
{
    if (gui->active == index)
        return;
    if (gui->dispatchDepth <= 0)
        DispatchMessages_140528B40(gui);
    gui->active = index;

    Context* context = index == -1 ? &gui->defaultContext : &gui->list.contexts[static_cast<u16>(index)];
    g_Input_1641E58D0.methods->ActivateContext(&g_Input_1641E58D0, context->inputContext);
    if (index != -1 && gui->dispatchDepth <= 0)
        g_Input_1641E58D0.methods->RunFrame(&g_Input_1641E58D0);
}
