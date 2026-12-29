// Source Engine vgui: vgui::AnimatingImagePanel::AddImage, vgui::ImagePanel::ApplySchemeSettings, and vgui::ImagePanel::SetImageName helpers.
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
        void* slots0[72];
        void (*InvalidateLayout)(ImagePanel*, bool, bool);
        void* slots1[167];
        void (*SetImage)(ImagePanel*, Image*);
    }* methods;
    byte reserved[0x280];
    char* imageName;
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
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
        void* slots[3];
        void (*Free)(MemAlloc*, void*);
    }* methods;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" int UtlVecAddU64_1401e97e0(void*, const void*);
extern "C" void W13P_Panel_SetSize(void*, int, int);
extern "C" void ApplyPanelScheme_1404C98C0(ImagePanel*, void*);
}

// @decomp va=0x1404840a0 symbol=AnimatingImagePanel_AddImage_1404840A0 status=cleaned name=vgui::AnimatingImagePanel::AddImage subsys=vgui_and_input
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

// @decomp va=0x1404aa350 symbol=ImagePanel_ApplySchemeSettings_1404AA350 status=cleaned name=vgui::ImagePanel::ApplySchemeSettings subsys=vgui_and_input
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




// @decomp va=0x1404a93e0 symbol=ImagePanel_SetImageName_1404A93E0 status=cleaned name=vgui::ImagePanel::SetImageName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_SetImageName_1404A93E0(ImagePanel* panel, const char* name)
{
    if (name && panel->imageName && !Compare_140466D30(name, panel->imageName))
        return;
    ptrdiff_t size = strlen(name) + 1;
    auto allocator = g_MemAlloc_14D40B538;
    auto oldName = panel->imageName;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, oldName);
    allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto newName = static_cast<char*>(allocator->methods->Allocate(allocator, size));
    panel->imageName = newName;
    Strncpy_1411BD6D0(newName, name, size);
    if (size > 0)
        newName[size - 1] = 0;
    panel->methods->InvalidateLayout(panel, false, true);
}

