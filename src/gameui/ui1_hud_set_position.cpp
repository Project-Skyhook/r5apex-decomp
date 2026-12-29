// Source Engine gameui: CClientScriptHudElement::SetPos implementation.
#include <stdlib.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[24];
        const char* (*Name)(Panel*);
    }* methods;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
};
struct AnimationController
{
    byte reserved[0x2e8];
    u16 xPositionSymbol;
    u16 yPositionSymbol;
};
extern "C" void SetPosition_1404C37E0(Panel*, int, int);
extern "C" AnimationController* AnimationController_1404847A0();
extern "C" void StopAnimation_140487C80(AnimationController*, Panel*, u16, u16);
extern "C" void Report_1408DDB70(const char*, ...);
}

// @decomp va=0x140981580 symbol=HudElement_SetPos_140981580 status=cleaned name=CClientScriptHudElement::SetPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetPos_140981580(HudElement* element, int x, int y)
{
    const int limit = 32768;
    if (abs(x) > limit || abs(y) > limit)
    {
        auto panel = element->panel;
        Report_1408DDB70("Hud element %s position [%d, %d] is out of range [%d, %d]", panel->methods->Name(panel), x, y, limit, limit);
        return;
    }

    SetPosition_1404C37E0(element->panel, x, y);
    auto panel = element->panel;
    auto controller = AnimationController_1404847A0();
    StopAnimation_140487C80(controller, panel, controller->xPositionSymbol, 0xffff);
    panel = element->panel;
    controller = AnimationController_1404847A0();
    StopAnimation_140487C80(controller, panel, controller->yPositionSymbol, 0xffff);
}
