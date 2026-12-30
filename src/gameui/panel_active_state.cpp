#include "tier0/platform.h"

namespace
{
struct PanelState
{
    byte pad[0x2E8];
    int first;
    byte pad2EC[0x1C];
    int second;
};
}

// @decomp va=0x140975580 symbol=Panel_HasActiveState_140975580 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool Panel_HasActiveState_140975580(const PanelState* self)
{
    return self->first || self->second;
}
