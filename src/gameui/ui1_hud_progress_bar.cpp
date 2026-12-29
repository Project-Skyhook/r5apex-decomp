// Source Engine gameui: vgui::CHudProgressBar::vfunc_134 (HudProgressBar_PaintBackground) implementation.
#include "tier0/platform.h"

namespace
{
struct ProgressBar
{
    struct Methods
    {
        void* (*Handle)(ProgressBar*);
    }* methods;
    byte reserved1[0xdc];
    u32 color;
    byte reserved2[0x2d0];
    int textureIds[4];
    void* textureData[4];
    int textureSizes[4];
};
struct PanelManager
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots0[13];
        void (*SetColor)(Surface*, u32);
        void* slots1[2];
        void (*FilledRect)(Surface*, int, int, int, int);
        void* slots2[26];
        void (*BindTexture)(Surface*, int);
        void* slot;
        void (*TexturedRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelManager* g_PanelManager_14D40B358;
}

// @decomp va=0x140977730 symbol=HudProgressBar_PaintBackground_140977730 status=cleaned name=vgui::CHudProgressBar::vfunc_134 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudProgressBar_PaintBackground_140977730(ProgressBar* bar)
{
    int height, width;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, bar->methods->Handle(bar), &width, &height);
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, bar->color);
    int texture = bar->textureIds[0];
    auto surface = g_Surface_14D40B3B0;
    if (texture == -1)
    {
        surface->methods->FilledRect(surface, 0, 0, width, height);
        return;
    }
    int alternateTexture = bar->textureIds[1];
    surface->methods->BindTexture(surface, alternateTexture == -1 ? texture : alternateTexture);
    g_Surface_14D40B3B0->methods->TexturedRect(g_Surface_14D40B3B0, 0, 0, width, height);
}

