// Recursively collects VGUI popup panels whose names match a given prefix.
#include "tier0/platform.h"
#include <string.h>

namespace
{
using Handle = void*;
struct Surface
{
    struct Methods
    {
        void* slots[9];
        Handle (*Root)(Surface*);
        void* slots2[94];
        int (*Count)(Surface*);
        Handle (*Popup)(Surface*, int);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        Handle (*GetHandle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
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
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" void UtlVec8_AddToTail(List*);
extern "C" void FindChildren_140284F70(List*, Handle, const char*);

static FORCEINLINE bool StartsWith(const char* text, const char* prefix, s64 n)
{
    while (n > 0)
    {
        char c = *text;
        --n;
        if (c != *prefix)
            return false;
        if (!c)
            break;
        ++text;
        ++prefix;
    }
    return true;
}
}

// @decomp va=0x1402850d0 symbol=FindPanels_1402850D0 status=cleaned name=VGui_FindPanels subsys=engine_core
extern "C" void FindPanels_1402850D0(List* list, const char* prefix)
{
    Handle root = g_Surface_14D40B3B0->methods->Root(g_Surface_14D40B3B0);
    for (int i = g_Surface_14D40B3B0->methods->Count(g_Surface_14D40B3B0) - 1; i >= 0; --i)
    {
        Handle popup = g_Surface_14D40B3B0->methods->Popup(g_Surface_14D40B3B0, i);
        if (!popup || root == popup)
            continue;
        Panel* panel = g_PanelManager_14D40B358->methods->GetPanel(g_PanelManager_14D40B358, popup, "ENGINE");
        if (!panel)
            continue;
        s64 n = strlen(prefix);
        if (StartsWith(panel->methods->Name(panel), prefix, n))
        {
            Handle item = panel->methods->GetHandle(panel);
            int index = list->count;
            UtlVec8_AddToTail(list);
            list->data[index] = item;
        }
        Manager* manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->ChildCount(manager, panel->methods->GetHandle(panel)) : 0;
        manager = g_PanelManager_14D40B358;
        for (int j = 0; j < count; )
        {
            Panel* child = manager->methods->GetPanel(manager,
                manager->methods->Child(manager, panel->methods->GetHandle(panel), j), g_Module_167F4FAF0);
            FindChildren_140284F70(list, child->methods->GetHandle(child), prefix);
            if (++j >= count)
                break;
            manager = g_PanelManager_14D40B358;
        }
    }
    FindChildren_140284F70(list, root, prefix);
}
