// VGui: panel sibling navigation, width/height setters, and EditablePanel traversal.
#include "tier0/platform.h"

namespace
{
struct FocusGroup
{
    struct Methods
    {
        void* slots[6];
        bool (*Next)(FocusGroup*, void*);
        bool (*Previous)(FocusGroup*, void*);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[31];
        const char* (*Module)(Panel*);
        void* slots1[14];
        void* (*Parent)(Panel*);
        void* slots2[135];
        void (*Next)(Panel*);
        void (*Previous)(Panel*);
    }* methods;
    byte reserved[0x100];
    byte flags;
    byte pad[0x17f];
    FocusGroup group;
};

struct PanelManager
{
    struct Methods
    {
        void* slots0[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int&, int&);
        void* slots1[59];
        void* (*Next)(PanelManager*, void*, void*);
        void* (*Previous)(PanelManager*, void*, void*);
        void* slots2[4];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
}


// @decomp va=0x1404C8480 symbol=Panel_Next_1404C8480 status=cleaned name=Panel_Next subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_Next_1404C8480(Panel* panel)
{
    auto parent = panel->methods->Parent(panel);
    if (parent)
    {
        auto manager = g_PanelManager_14D40B358;
        return manager->methods->Next(manager, panel->methods->Parent(panel), panel->methods->Handle(panel));
    }
    return parent;
}

// @decomp va=0x1404C8500 symbol=Panel_Previous_1404C8500 status=cleaned name=Panel_Previous subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_Previous_1404C8500(Panel* panel)
{
    auto parent = panel->methods->Parent(panel);
    if (parent)
    {
        auto manager = g_PanelManager_14D40B358;
        return manager->methods->Previous(manager, panel->methods->Parent(panel), panel->methods->Handle(panel));
    }
    return parent;
}

// @decomp va=0x1404C8CD0 symbol=Panel_SetWide_1404C8CD0 status=cleaned name=Panel_SetWide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetWide_1404C8CD0(Panel* panel, int value)
{
    int wide, tall;
    auto manager = g_PanelManager_14D40B358;
    manager->methods->GetSize(manager, panel->methods->Handle(panel), wide, tall);
    const int original = tall;
    manager->methods->SetSize(manager, panel->methods->Handle(panel), value, original);
}

// @decomp va=0x1404C8D80 symbol=Panel_SetTall_1404C8D80 status=cleaned name=Panel_SetTall subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetTall_1404C8D80(Panel* panel, int value)
{
    int wide, tall;
    auto manager = g_PanelManager_14D40B358;
    manager->methods->GetSize(manager, panel->methods->Handle(panel), wide, tall);
    const int original = wide;
    manager->methods->SetSize(manager, panel->methods->Handle(panel), original, value);
}

// @decomp va=0x14049F770 symbol=EditablePanel_Previous_14049F770 status=cleaned name=EditablePanel_Previous subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool EditablePanel_Previous_14049F770(Panel* panel, void* handle)
{
    bool result = panel->group.methods->Previous(&panel->group, handle);
    if (!result && (panel->flags & 8) && handle)
    {
        auto manager = g_PanelManager_14D40B358;
        auto child = manager->methods->Resolve(manager, handle, panel->methods->Module(panel));
        child->methods->Previous(child);
    }
    return result;
}

// @decomp va=0x14049F810 symbol=EditablePanel_Next_14049F810 status=cleaned name=EditablePanel_Next subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool EditablePanel_Next_14049F810(Panel* panel, void* handle)
{
    bool result = panel->group.methods->Next(&panel->group, handle);
    if (!result && (panel->flags & 8) && handle)
    {
        auto manager = g_PanelManager_14D40B358;
        auto child = manager->methods->Resolve(manager, handle, panel->methods->Module(panel));
        child->methods->Next(child);
    }
    return result;
}

