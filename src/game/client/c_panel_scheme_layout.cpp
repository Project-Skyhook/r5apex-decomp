#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        void* reserved[0x260 / 8];
        void (*SetVisible)(Panel*, bool);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* reserved[3];
        void (*GetSize)(PanelManager*, void*, int*, int*);
        void* slots4[8];
        void (*Query)(PanelManager*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[0x1a8 / 8];
        void (*GetScreenSize)(Surface*, int*, int*);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void Panel_ApplySchemeSettings_1404C98C0(Panel*, void*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void LayoutParent_140724D80(u8*);
}

// @decomp va=0x140725650 symbol=LayoutClientPanel_140725650 status=cleaned name=LayoutClientPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutClientPanel_140725650(Panel* panel, void* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(panel, scheme);
    panel->methods->SetVisible(panel, false);
    auto* manager = g_PanelManager_14D40B358;
    auto* methods = manager->methods;
    auto handle = panel->methods->GetHandle(panel);
    alignas(16) int width;
    alignas(16) int height;
    int screenWidth;
    int screenHeight;
    methods->GetSize(manager, handle, &width, &height);
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    SetBounds_1404C3930(panel, 0, height, screenWidth, screenHeight - height);
    LayoutParent_140724D80(reinterpret_cast<u8*>(panel) - 0x50);
}

// @decomp va=0x14074f030 symbol=MovieDisplay_ApplyScheme_14074F030 status=cleaned name=CMovieDisplayScreen::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void MovieDisplay_ApplyScheme_14074F030(Panel* panel, void* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(panel, scheme);
    auto* manager = g_PanelManager_14D40B358;
    auto* methods = manager->methods;
    void* handle = panel->methods->GetHandle(panel);
    int width, height;
    methods->Query(manager, handle, &width, &height);
}
