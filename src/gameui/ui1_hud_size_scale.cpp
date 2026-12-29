// Source Engine gameui: HudElement::GetWidthScaleRatio and HudElement::GetHeightScaleRatio implementations.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
    byte reserved[0x13c];
    int widthScale, heightScale;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE float Ratio(int size, int scale)
{
    return static_cast<float>(size) / static_cast<float>(scale);
}
}

// @decomp va=0x140985130 symbol=HudMethod_140985130 status=cleaned name=HudElement::GetWidthScaleRatio subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudMethod_140985130(HudElement* element)
{
    auto panel = element->panel;
    auto manager = g_PanelManager_14D40B358;
    auto panelMethods = manager->methods;
    int width, height;
    panelMethods->GetSize(manager, panel->methods->Handle(panel), &width, &height);
    return Ratio(width, element->panel->widthScale);
}

// @decomp va=0x1409851e0 symbol=HudMethod_1409851E0 status=cleaned name=HudElement::GetHeightScaleRatio subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudMethod_1409851E0(HudElement* element)
{
    auto panel = element->panel;
    auto manager = g_PanelManager_14D40B358;
    auto panelMethods = manager->methods;
    int height, width;
    panelMethods->GetSize(manager, panel->methods->Handle(panel), &width, &height);
    return Ratio(height, element->panel->heightScale);
}

