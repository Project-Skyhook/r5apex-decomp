#include "tier0/platform.h"

namespace
{
struct Button
{
    byte pad00[0x320];
    u16 flags;
    byte pad322[0x32];
    u32 normal;
    byte pad358[0x4];
    u32 pressed;
    byte pad360[0x4];
    u32 armed;
};
}

// @decomp va=0x140498410 symbol=Button_GetFgColor status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* Button_GetFgColor(Button* self, u32* out)
{
    u16 flags = self->flags;
    if (byte(flags >> 1) & 1)
    {
        *out = self->armed;
        return out;
    }
    if (flags & 1)
    {
        *out = self->pressed;
        return out;
    }
    *out = self->normal;
    return out;
}
