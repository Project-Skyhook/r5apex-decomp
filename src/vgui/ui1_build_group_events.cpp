// Source Engine vgui: vgui::BuildGroup::SetCapturing, vgui::BuildGroup::OnMouseReleased, and vgui::BuildGroup::OnKeyTyped helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slot;
        void* slots0[14];
        void (*RequestFocus)(Panel*, int);
        void* slots1[30];
        Panel* (*GetParent)(Panel*);
        void* slots2[54];
        void (*OnCommand)(Panel*, const char*);
        void* slots3[142];
        void* (*GetBuildGroup)(Panel*);
    }* methods;
};
struct BuildGroup
{
    struct Methods
    {
        void* slots0[13];
        bool (*MouseReleased)(BuildGroup*, int, Panel*);
        void* slots1[10];
        bool (*KeyTyped)(BuildGroup*, u16, Panel*);
    }* methods;
    byte reserved[4];
    bool capturing;
    byte reserved2[0x1f];
    bool mouseDown;
    byte reserved3[0x23];
    void* dragPanel;
    byte reserved4[0x30];
    s64 dialogHandle;
    byte reserved5[8];
    Panel* focusPanel;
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
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Input* g_Input_14D40B3B8;
extern "C" char g_Module_167F4FAF0[];
extern "C" char g_PanelType_1428825B0[];
extern "C" char g_EditablePanelType_1428825D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);

static FORCEINLINE Panel* ResolveDialog(s64 handle)
{
    if (handle != -1)
    {
        auto resolved = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (resolved)
            return g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, resolved, g_Module_167F4FAF0);
    }
    return nullptr;
}

static FORCEINLINE BuildGroup* GetParentBuildGroup(Panel* panel)
{
    if (panel->methods->GetParent(panel))
    {
        auto parent = panel->methods->GetParent(panel);
        auto editable = DynamicCast_14119FA5C(parent, 0, g_PanelType_1428825B0, g_EditablePanelType_1428825D8, 0);
        if (editable)
            return static_cast<BuildGroup*>(editable->methods->GetBuildGroup(editable));
    }
    return nullptr;
}
}

// @decomp va=0x14048be00 symbol=BuildGroup_SetCapturing_14048BE00 status=cleaned name=vgui::BuildGroup::SetCapturing subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_SetCapturing_14048BE00(BuildGroup* group, bool state)
{
    if (group->capturing != state)
    {
        group->capturing = state;
        group->dragPanel = nullptr;
        if (!state)
        {
            if (ResolveDialog(group->dialogHandle))
            {
                auto dialog = ResolveDialog(group->dialogHandle);
                dialog->methods->OnCommand(dialog, "Close");
            }
            group->focusPanel->methods->RequestFocus(group->focusPanel, 0);
        }
    }
}

// @decomp va=0x14048d930 symbol=BuildGroup_OnMouseReleased_14048D930 status=cleaned name=vgui::BuildGroup::OnMouseReleased subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool BuildGroup_OnMouseReleased_14048D930(BuildGroup* group, int button, Panel* panel)
{
    if (ResolveDialog(group->dialogHandle))
    {
        auto input = g_Input_14D40B3B8;
        group->mouseDown = false;
        input->methods->SetMouseCapture(input, nullptr);
        return true;
    }

    auto target = GetParentBuildGroup(panel);
    if (target && target != group)
        target->methods->MouseReleased(target, button, panel);
    return false;
}

// @decomp va=0x14048da40 symbol=BuildGroup_OnKeyTyped_14048DA40 status=cleaned name=vgui::BuildGroup::OnKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool BuildGroup_OnKeyTyped_14048DA40(BuildGroup* group, u16 key, Panel* panel)
{
    if (ResolveDialog(group->dialogHandle))
        return true;

    auto target = GetParentBuildGroup(panel);
    if (target && target != group)
        target->methods->KeyTyped(target, key, panel);
    return false;
}
