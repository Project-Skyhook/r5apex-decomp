// Client UI: updates menu focus state through input and panel manager interfaces.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Input;
struct PanelManager;
struct PanelRegistry;

struct PanelMethods
{
    long long (*GetHandle)(Panel*);
    void* reserved[(0x170 - 8) / 8];
    Panel* (*GetParent)(Panel*);
};

struct Panel
{
    PanelMethods* methods;
    byte padding[0x3b8 - sizeof(PanelMethods*)];
    void* savedFocus;
};

struct Input
{
    struct Methods
    {
        void* reserved[4];
        void* (*GetFocus)(Input*);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* reserved[0x270 / 8];
        Panel* (*ResolvePanel)(PanelManager*, void*, const char*);
    }* methods;
};

struct PanelRegistry
{
    struct Methods
    {
        void* reserved[0x90 / 8];
        void* (*GetPanelReference)(PanelRegistry*, long long);
    }* methods;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" PanelRegistry* g_PanelRegistry_14D40B3C0;
}

// @decomp va=0x140786680 symbol=UpdateMenu_140786680 status=cleaned name=UpdateMenu subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateMenu_140786680(Panel* menu)
{
    auto* manager = g_PanelManager_14D40B358;
    auto* methods = manager->methods;
    auto* focus = methods->ResolvePanel(manager, g_Input_14D40B3B8->methods->GetFocus(g_Input_14D40B3B8), "ClientDLL");
    if (!focus)
        return;

    auto* ancestor = focus;
    while (ancestor)
    {
        if (ancestor == menu)
        {
            const auto handle = focus->methods->GetHandle(focus);
            auto* registry = g_PanelRegistry_14D40B3C0;
            menu->savedFocus = registry->methods->GetPanelReference(registry, handle);
            return;
        }
        ancestor = ancestor->methods->GetParent(ancestor);
    }
}

