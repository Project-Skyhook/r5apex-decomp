// Source Engine vgui: vgui::ScalableImagePanel::LayoutScalableImage implementation.
#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* options[3];
        void (*GetTextureSize)(Surface*, int, int*, int*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

struct Panel
{
    byte base[0x27c];
    int verticalInset;
    int horizontalInset;
    int extraInsets[2];
    int textureId;
    float uInset;
    float vInset;
    const char* textureName;
};
}

// @decomp va=0x1404e3390 symbol=LayoutScalableImage_1404E3390 status=cleaned name=vgui::ScalableImagePanel::LayoutScalableImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LayoutScalableImage_1404E3390(Panel* panel)
{
    if (panel->textureName)
        g_Surface_14D40B3B0->methods->SetTextureFile(g_Surface_14D40B3B0, panel->textureId, panel->textureName, 1, false);
    int width, height;
    g_Surface_14D40B3B0->methods->GetTextureSize(g_Surface_14D40B3B0, panel->textureId, &width, &height);
    panel->uInset = width > 0 ? static_cast<float>(panel->horizontalInset) / static_cast<float>(width) : 0.0f;
    panel->vInset = height > 0 ? static_cast<float>(panel->verticalInset) / static_cast<float>(height) : 0.0f;
}
