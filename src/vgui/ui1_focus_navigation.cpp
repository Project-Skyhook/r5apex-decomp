// Source Engine vgui: vgui::FocusNavGroup::FindHotkey implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[38];
        bool (*IsVisible)(Panel*);
        void* slots1[23];
        bool (*IsEnabled)(Panel*);
        void* slots2[24];
        Panel* (*FindHotkey)(Panel*, u16);
    }* methods;
};
struct FocusNavGroup
{
    byte reserved[0x20];
    Panel* panel;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots1[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
}

// @decomp va=0x1404a1c70 symbol=FocusNavGroup_FindHotkey_1404A1C70 status=cleaned name=vgui::FocusNavGroup::FindHotkey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* FocusNavGroup_FindHotkey_1404A1C70(FocusNavGroup* group, u16 key)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        auto panel = group->panel;
        int count;
        if (manager)
        {
            count = manager->methods->GetChildCount(manager, panel->methods->Handle(panel));
            manager = g_PanelManager_14D40B358;
        }
        else
            count = 0;
        if (index >= count)
            return nullptr;
        panel = group->panel;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child)
        {
            auto target = child->methods->FindHotkey(child, key);
            if (target && target->methods->IsVisible(target) && target->methods->IsEnabled(target))
                return target;
        }
    }
}
