// Client UI: tears down the root, active, and viewport VGui panels on shutdown.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[39];
        bool (*IsVisible)(Panel*);
    }* methods;
};
struct ClientPanel
{
    struct Methods
    {
        void* reserved[268];
        void (*Close)(ClientPanel*);
    }* methods;
    byte reserved08[0x414];
    int kind;
};
struct Viewport
{
    byte reserved00[0x308];
    s64 children[4];
    byte reserved328[0x10];
    int active;
    byte reserved33C[4];
    int specialPanelA;
    int specialPanelB;
    byte reserved348[0x33];
    bool updating;
};
struct VGui
{
    struct Methods
    {
        void* reserved[19];
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* reserved[78];
        ClientPanel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" Viewport* g_Viewport_14D4DCFE8;
extern "C" Panel* g_ActivePanel_14D4DCFD8;
extern "C" Panel* g_RootPanel_14D4DCFE0;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" bool g_SuppressShutdownCallbacks_14D46CBD9;
extern "C" void* g_OnClose_14171FF68;
extern "C" void* g_OnShutdown_14171FF48;
extern "C" void* g_VM_14D4151F0;
extern "C" void CloseActivePanel_14093BD40(Panel*, bool);
extern "C" bool CallScript_141055BF0(void*, void*, const void*, int, void*, void*);
extern "C" void NotifyRootPanel_14092B8C0(Panel*);
}

// @decomp va=0x1405c2890 symbol=ShutdownClientPanels_1405C2890 status=cleaned name=CHLClient::ShutdownClientPanels subsys=client_entities
extern "C" DECOMP_NOINLINE void ShutdownClientPanels_1405C2890(void*)
{
    Viewport* viewport = g_Viewport_14D4DCFE8;
    Panel* active = g_ActivePanel_14D4DCFD8;
    const bool wasUpdating = viewport->updating;
    viewport->updating = true;
    if (active && active->methods->IsVisible(active))
    {
        active = g_ActivePanel_14D4DCFD8;
        g_ActivePanel_14D4DCFD8 = nullptr;
        CloseActivePanel_14093BD40(active, false);
    }

    s64* child = viewport->children;
    for (size_t remaining = 4; remaining; --remaining, ++child)
    {
        const s64 handle = *child;
        if (handle == -1)
            continue;
        void* item = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (!item)
            continue;
        ClientPanel* panel = g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, item, g_Module_167F4FAF0);
        if (!panel)
            continue;

        switch (panel->kind)
        {
        case 1:
            goto closePanel;
        case 4:
            viewport->specialPanelA = 0;
            break;
        case 5:
            viewport->specialPanelB = 0;
            break;
        default:
        closePanel:
            panel->methods->Close(panel);
            *child = -1;
            break;
        }
    }

    Panel* root = g_RootPanel_14D4DCFE0;
    viewport->active = 0;
    viewport->updating = wasUpdating;
    if (!g_SuppressShutdownCallbacks_14D46CBD9)
    {
        if (void* script = g_OnClose_14171FF68)
        {
            CallScript_141055BF0(g_VM_14D4151F0, script, nullptr, 0, nullptr, nullptr);
            if (g_SuppressShutdownCallbacks_14D46CBD9)
                goto notifyRoot;
        }
        if (void* script = g_OnShutdown_14171FF48)
            CallScript_141055BF0(g_VM_14D4151F0, script, nullptr, 0, nullptr, nullptr);
    }

notifyRoot:
    NotifyRootPanel_14092B8C0(root);
}

