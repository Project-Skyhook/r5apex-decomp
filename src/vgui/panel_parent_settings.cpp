// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[46];
        void* (*Parent)(Panel*);
        void* slots1[16];
        bool (*KeepsOwnSettings)(Panel*);
        void* slots2[76];
        void (*SetVisible)(Panel*, bool);
        void (*SetMouseInput)(Panel*, bool);
        void (*SetKeyboardInput)(Panel*, bool);
        bool (*MouseInputEnabled)(Panel*);
        bool (*KeyboardInputEnabled)(Panel*);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* slots0[32];
        void (*SetParent)(PanelManager*, void*, void*);
        void* slots1[16];
        bool (*IsVisible)(PanelManager*, void*);
        void* slots2[4];
        bool (*IsKeyboardInputEnabled)(PanelManager*, void*);
        bool (*IsMouseInputEnabled)(PanelManager*, void*);
        void* slots3[28];
        int (*GetStyle)(PanelManager*, void*);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void SetPanelStyle_1404C4B70(Panel*, int);
extern "C" void RefreshPanel_1404C9710(Panel*);

template <typename Value>
FORCEINLINE Value ParentProperty(Panel* panel, Value (*PanelManager::Methods::* member)(PanelManager*, void*))
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    return (methods->*member)(manager, panel->methods->Parent(panel));
}

template <typename Value>
FORCEINLINE void ApplyParentProperty(Panel* panel, Value (*PanelManager::Methods::* source)(PanelManager*, void*),
    void (*Panel::Methods::* destination)(Panel*, Value))
{
    auto manager = g_PanelManager_14D40B358;
    auto panelMethods = panel->methods;
    auto methods = manager->methods;
    const Value value = (methods->*source)(manager, panelMethods->Parent(panel));
    (panelMethods->*destination)(panel, value);
}
}

// @decomp va=0x1404c49b0 symbol=Panel_SetParentAndApplySettings_1404C49B0 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetParentAndApplySettings_1404C49B0(Panel* panel, void* parent)
{
    union { decltype(g_PanelManager_14D40B358) manager; u64 address; };
    manager = g_PanelManager_14D40B358;
    const auto panelMethods = panel->methods;

    if (parent)
    {
        manager->methods->SetParent(manager, panelMethods->Handle(panel), parent);
    }
    else
        manager->methods->SetParent(manager, panelMethods->Handle(panel), nullptr);

    if (panel->methods->Parent(panel) && !panel->methods->KeepsOwnSettings(panel))
    {
        ApplyParentProperty(panel, &PanelManager::Methods::IsVisible, &Panel::Methods::SetVisible);
        if (ParentProperty(panel, &PanelManager::Methods::IsKeyboardInputEnabled) != panel->methods->KeyboardInputEnabled(panel))
            ApplyParentProperty(panel, &PanelManager::Methods::IsKeyboardInputEnabled, &Panel::Methods::SetKeyboardInput);
        if (ParentProperty(panel, &PanelManager::Methods::IsMouseInputEnabled) != panel->methods->MouseInputEnabled(panel))
            ApplyParentProperty(panel, &PanelManager::Methods::IsMouseInputEnabled, &Panel::Methods::SetMouseInput);
    }
    if (panel->methods->Parent(panel))
        SetPanelStyle_1404C4B70(panel, ParentProperty(panel, &PanelManager::Methods::GetStyle));
    RefreshPanel_1404C9710(panel);
}
