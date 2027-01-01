#include "vgui/animation_color_command.h"

namespace
{
static_assert(sizeof(Color32) == 4, "Packed panel color");
struct Panel
{
    struct Methods
    {
        void* pad0[0x628 / 8];
        bool (*UsesDynamicColor)(Panel*);
        void* pad1[(0x790 - 0x630) / 8];
        void (*GetColor)(Panel*, Color32*);
    }* methods;
    byte pad[0xe0 - 8];
    Color32 color;
};
struct HudElement { u8 reserved[0x28]; Panel* panel; };
struct AnimationController { u8 reserved[0x2e4]; u16 foregroundColorSymbol; };
extern "C" void HudWarn_1408DDB70(const char*, ...);
extern "C" AnimationController* GetPanelService_1404847A0();
extern "C" void RemovePanelEntry_140487C80(AnimationController*, Panel*, u16, u16);
}

// @decomp va=0x140986540 symbol=HudElement_AnimateAlpha_140986540 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimateAlpha_140986540(
    HudElement* self, int alpha, float duration, float delay, int interpolation)
{
    const int mode = interpolation;
    if (static_cast<unsigned>(mode) <= 6)
    {
        const bool dynamic = self->panel->methods->UsesDynamicColor(self->panel);
        Panel* panel = self->panel;
        Color32 current;
        if (dynamic)
        {
            panel->methods->GetColor(panel, &current);
            panel = self->panel;
        }
        else
            current = panel->color;
        Color32 color = {current.r, current.g, current.b, static_cast<u8>(alpha)};
        AnimationController* controller = GetPanelService_1404847A0();
        RemovePanelEntry_140487C80(controller, panel, controller->foregroundColorSymbol, 0xffff);
        controller = GetPanelService_1404847A0();
        AnimController_StartColorCommand(controller, self->panel, "FgColor", color, delay, duration, mode, 1.0f);
    }
    else
        HudWarn_1408DDB70("Invalid animation interpolator (%d).", mode);
}
