// Console command handler applying option flags to VGUI panels matching a name prefix.
#include <stdlib.h>
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

namespace
{
using Handle = void*;
struct Panel
{
    struct Methods
    {
        Handle (*GetHandle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[52];
        void (*SetFirst)(Panel*, bool);
        void (*SetSecond)(Panel*, bool);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*ChildCount)(Manager*, Handle);
        Handle (*Child)(Manager*, Handle, int);
        void* slots2[43];
        Panel* (*GetPanel)(Manager*, Handle, const char*);
    }* methods;
};
struct List
{
    Handle* data;
    s64 capacity, grow;
    int count;
};
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" void FindPanels_1402850D0(List*, const char*);
struct Command
{
    int pad, count;
    byte bytes[0x408];
    const char* args[64];
    FORCEINLINE const char* Arg(int i) const
    {
        if (i >= count)
            return "";
        return args[i];
    }
};
}

// @decomp va=0x1402852b0 symbol=SetPanelOptions_1402852B0 status=cleaned name=VGui_SetPanelOptions subsys=engine_core
extern "C" void SetPanelOptions_1402852B0(const Command* cmd)
{
    if (cmd->count < 2)
        return;
    bool enabled = false;
    bool second = true;
    bool first = true;
    if (cmd->count == 5)
    {
        enabled = atoi(cmd->Arg(2)) != 0;
        second = atoi(cmd->Arg(3)) != 0;
        first = atoi(cmd->Arg(4)) != 0;
    }
    const char* name = cmd->Arg(1);
    if (!name || !*name)
        return;
    List list;
    list.data = nullptr;
    list.capacity = 0;
    list.grow = 0;
    list.count = 0;
    FindPanels_1402850D0(&list, name);
    if (list.count)
    {
        for (int i = 0; i < list.count; ++i)
        {
            Handle h = list.data[i];
            if (!h)
                continue;
            Panel* panel = g_PanelManager_14D40B358->methods->GetPanel(g_PanelManager_14D40B358, h, "ENGINE");
            if (!panel)
                continue;
            if (second)
                panel->methods->SetSecond(panel, enabled);
            if (first)
                panel->methods->SetFirst(panel, enabled);
        }
    }
    list.count = 0;
    if (list.grow >= 0)
    {
        if (list.data)
        {
            GetMemAlloc()->Free(list.data);
            list.data = nullptr;
        }
        list.capacity = 0;
    }
    if (list.grow >= 0 && list.data)
        GetMemAlloc()->Free(list.data);
}
