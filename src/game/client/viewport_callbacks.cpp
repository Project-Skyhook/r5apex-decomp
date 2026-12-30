#include "tier0/platform.h"

namespace
{
struct ViewportManager;
struct ViewportMethods
{
    void* reserved[0x2a0 / 8];
    void (*Unregister)(ViewportManager*, const char*);
};
struct ViewportManager { ViewportMethods* methods; };
extern "C" ViewportManager* g_ViewportManager_14D40B358;
struct Panel;
struct PanelMethods
{
    void* reserved[4];
    void (*Close)(Panel*);
    void* reserved28[7];
    bool (*CanClose)(Panel*);
};
struct Panel { PanelMethods* methods; };
struct Viewport
{
    u8 reserved[0x58];
    Panel** panels;
    u8 reserved60[0x10];
    s32 panelCount;
};
}

// @decomp va=0x140a6c1e0 size=128 symbol=FullscreenViewport_Shutdown_140A6C1E0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FullscreenViewport_Shutdown_140A6C1E0(Viewport* self)
{
    ViewportManager* mgr = g_ViewportManager_14D40B358;
    const auto* methods = mgr->methods;
    u8* base = reinterpret_cast<u8*>(self) - 0x2d0;
    using GetName = const char* (*)(u8*);
    const char* name = reinterpret_cast<GetName>(**reinterpret_cast<void***>(base))(base);
    methods->Unregister(mgr, name);

    for (s32 i = 0; i < self->panelCount; ++i)
    {
        Panel* panel = self->panels[i];
        if (panel->methods->CanClose(panel))
            panel->methods->Close(panel);
    }
}
