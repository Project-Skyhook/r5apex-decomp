// HUD script bindings: button selection/decoration flags and ImagePanel image setter.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots0[24];
        const char* (*Name)(Panel*);
        void* slots1[169];
        bool (*IsButton)(Panel*);
        void* slots2[2];
        bool (*IsImage)(Panel*);
        void* slots3[41];
        void (*SetImage)(Panel*, void*);
        void* slots4[46];
        void (*SetSelected)(Panel*, bool);
        void* slots5[22];
        void (*SetDecoration)(Panel*, int, bool);
    }* methods;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
};
extern "C" void Report_1408DDB70(const char*, ...);

template<int Decoration>
static FORCEINLINE void SetButtonDecoration(HudElement* element, bool enabled)
{
    bool isButton = element->panel->methods->IsButton(element->panel);
    auto panel = element->panel;
    if (!isButton)
        Report_1408DDB70("Hud element is not a button. (%s)", panel->methods->Name(panel));
    else
        panel->methods->SetDecoration(panel, Decoration, enabled);
}
}

// @decomp va=0x140984620 symbol=HudElem_Impl_140984620 status=cleaned name=HudElem_SetButtonSelected subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_140984620(HudElement* element, bool enabled)
{
    bool isButton = element->panel->methods->IsButton(element->panel);
    auto panel = element->panel;
    if (!isButton)
        Report_1408DDB70("Hud element is not a button. (%s)", panel->methods->Name(panel));
    else
        panel->methods->SetSelected(panel, enabled);
}

// @decomp va=0x1409846d0 symbol=HudElem_Impl_1409846d0 status=cleaned name=HudElem_SetButtonDecoration6 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_1409846d0(HudElement* element, bool enabled)
{
    SetButtonDecoration<6>(element, enabled);
}

// @decomp va=0x140984790 symbol=HudElem_Impl_140984790 status=cleaned name=HudElem_SetButtonDecoration5 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_140984790(HudElement* element, bool enabled)
{
    SetButtonDecoration<5>(element, enabled);
}

// @decomp va=0x140981270 symbol=HudElem_Impl_140981270 status=cleaned name=HudElem_SetImage subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_140981270(HudElement* element, void* image)
{
    bool isImage = element->panel->methods->IsImage(element->panel);
    auto panel = element->panel;
    if (!isImage)
        Report_1408DDB70("No ImagePanel element with name '%s'.", panel->methods->Name(panel));
    else
        panel->methods->SetImage(panel, image);
}
