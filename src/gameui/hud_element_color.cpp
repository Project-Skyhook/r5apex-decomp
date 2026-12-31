#include "vgui/animation_color_command.h"

namespace
{
static_assert(sizeof(Color32) == 4, "Packed panel color");
struct Panel;
struct HudElement { u8 reserved[0x28]; Panel* panel; };
struct AnimationController { u8 reserved[0x2e4]; u16 foregroundColorSymbol; };
extern "C" void HudWarn_1408DDB70(const char*, ...);
extern "C" AnimationController* GetPanelService_1404847A0();
extern "C" void RemovePanelEntry_140487C80(AnimationController*, Panel*, u16, u16);
}

// @decomp va=0x140986330 symbol=HudElement_AnimateColor_140986330 status=cleaned name=HudElement::AnimateColor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimateColor_140986330(
    HudElement* self, int red, int green, int blue, int alpha, float duration, float delay, int interpolation)
{
    const int mode = interpolation;
    if (static_cast<unsigned>(mode) <= 6)
    {
        Panel* panel = self->panel;
        Color32 color = {static_cast<u8>(red), static_cast<u8>(green), static_cast<u8>(blue), static_cast<u8>(alpha)};
        AnimationController* controller = GetPanelService_1404847A0();
        RemovePanelEntry_140487C80(controller, panel, controller->foregroundColorSymbol, 0xffff);
        controller = GetPanelService_1404847A0();
        AnimController_StartColorCommand(controller, self->panel, "FgColor", color, delay, duration, mode, 1.0f);
    }
    else
    {
        HudWarn_1408DDB70("Invalid animation interpolator (%d).", mode);
    }
}
