#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[3];
        void (*GetSize)(Image*, int*, int*);
    }* methods;
};
struct AnimatingImagePanel
{
    byte reserved[0x288];
    void* frames;
    byte reserved2[0x22];
    bool scaleImage;
};
struct ImagePanel
{
    struct Methods
    {
        void* slots[240];
        void (*SetImage)(ImagePanel*, Image*);
    }* methods;
    byte reserved[0x280];
    const char* imageName;
    byte reserved2[0x10];
    bool hardwareFilter;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[7];
        Image* (*GetImage)(SchemeManager*, const char*, bool);
    }* methods;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void UtlVecAddU64_1401e97e0(void*, const void*);
extern "C" void W13P_Panel_SetSize(void*, int, int);
extern "C" void ApplyPanelScheme_1404C98C0(ImagePanel*, void*);
}

// @decomp va=0x1404840a0 symbol=AnimatingImagePanel_AddImage_1404840A0 status=matched name=vgui::AnimatingImagePanel::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnimatingImagePanel_AddImage_1404840A0(AnimatingImagePanel* panel, Image* image)
{
    auto geometry = image;
    UtlVecAddU64_1401e97e0(&panel->frames, &image);
    if (!panel->scaleImage && geometry)
    {
        int height, width;
        geometry->methods->GetSize(geometry, &width, &height);
        W13P_Panel_SetSize(panel, width, height);
    }
}

// @decomp va=0x1404aa350 symbol=ImagePanel_ApplySchemeSettings_1404AA350 status=matched name=vgui::ImagePanel::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_ApplySchemeSettings_1404AA350(ImagePanel* panel, void* scheme)
{
    ApplyPanelScheme_1404C98C0(panel, scheme);
    auto imageName = panel->imageName;
    if (imageName && strlen(imageName))
    {
        auto methods = panel->methods;
        auto manager = g_SchemeManager_14D40B3A8;
        auto image = manager->methods->GetImage(manager, imageName, panel->hardwareFilter);
        methods->SetImage(panel, image);
    }
}


