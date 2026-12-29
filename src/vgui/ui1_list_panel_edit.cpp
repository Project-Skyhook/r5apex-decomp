// Source Engine vgui: vgui::ListPanel::IsEditing implementation.
#include "tier0/platform.h"

namespace
{
struct ListPanel
{
    byte reserved[0x408];
    s64 editPanel;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[78];
        void* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE void* ResolveEditPanel(ListPanel* panel)
{
    auto handle = panel->editPanel;
    if (handle != -1)
    {
        auto resolved = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (resolved)
            return g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, resolved, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404b6190 symbol=ListPanel_IsEditing_1404B6190 status=cleaned name=vgui::ListPanel::IsEditing subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ListPanel_IsEditing_1404B6190(ListPanel* panel)
{
    return ResolveEditPanel(panel) != nullptr;
}
