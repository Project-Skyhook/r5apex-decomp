// Source Engine gameui: CHudScriptElements::vfunc_5 (HudElements_ClearChildren) and GridButton::vfunc_295 (GridButton_Activate) implementations.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[14];
        void (*RequestFocus)(Panel*, int);
        void* slots1[54];
        bool (*HasFocus)(Panel*);
        bool (*ContainsFocus)(Panel*, Panel*);
        void* slots2[14];
        void (*DeletePanel)(Panel*);
    }* methods;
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
struct Input
{
    struct Methods
    {
        void* slots[4];
        void* (*GetFocus)(Input*);
    }* methods;
};
struct HudScriptElements
{
    byte reserved[0x50];
    Panel panel;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Input* g_Input_14D40B3B8;
extern "C" char g_Module_167F4FAF0[];
extern "C" void ActivateButton_140497E90(Panel*);
}

// @decomp va=0x14099ba90 symbol=HudElements_ClearChildren_14099BA90 status=cleaned name=CHudScriptElements::vfunc_5 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElements_ClearChildren_14099BA90(HudScriptElements* elements)
{
    int index = 0;
    auto panel = &elements->panel;
    for (; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, panel->methods->Handle(panel)) : 0;
        if (index >= count)
            break;
        manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        child->methods->DeletePanel(child);
    }
}

// @decomp va=0x140948440 symbol=GridButton_Activate_140948440 status=cleaned name=GridButton::vfunc_295 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GridButton_Activate_140948440(Panel* button)
{
    if (!button->methods->HasFocus(button))
    {
        auto input = g_Input_14D40B3B8;
        auto manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto focus = methods->Resolve(manager, input->methods->GetFocus(input), "ClientDLL");
        if (!focus || focus->methods->ContainsFocus(focus, button))
            return;
        button->methods->RequestFocus(button, 0);
    }
    ActivateButton_140497E90(button);
}
