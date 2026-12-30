#include "tier0/platform.h"

namespace
{
struct LoadingPanel;
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[0x770 / 8];
        void (*LoadControlSettings)(LoadingPanel*, const char*, void*, void*, void*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[2];
        void (*SetPosition)(PanelManager*, void*, int, int);
        void* slots1[8];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE void GetSize(Panel* panel, int* width, int* height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, panel->methods->Handle(panel), width, height);
}

struct Surface
{
    struct Methods
    {
        void* reserved[0x1a8 / 8];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};

struct LoadingPanel : Panel
{
    byte reserved[0x2d8];
    int screenWidth, screenHeight;
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void ApplyBaseScheme_1404C98C0(LoadingPanel*, void*);
}

// @decomp va=0x14074da30 symbol=ApplyLoadingPanelScheme_14074DA30 status=cleaned name=ApplyLoadingPanelScheme subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyLoadingPanelScheme_14074DA30(LoadingPanel* self, void* scheme)
{
    ApplyBaseScheme_1404C98C0(self, scheme);
    int screenWidth, unusedHeight, unusedWidth, screenHeight, width, height;
    auto surface = g_Surface_14D40B3B0;
    surface->methods->GetScreenSize(surface, screenWidth, unusedHeight);
    int wide = screenWidth;
    surface = g_Surface_14D40B3B0;
    surface->methods->GetScreenSize(surface, unusedWidth, screenHeight);
    int tall = screenHeight;
    if (wide != self->screenWidth || tall != self->screenHeight)
    {
        self->screenWidth = wide;
        self->screenHeight = tall;
        self->methods->LoadControlSettings(self, "resource/LoadingDiscPanel.res", nullptr, nullptr, nullptr);
    }
    GetSize(self, &width, &height);
    int top = (tall - height) / 2;
    int left = (wide - width) / 2;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetPosition(manager, self->methods->Handle(self), left, top);
}
