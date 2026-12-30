#pragma once

#include "tier0/platform.h"

#ifdef JOYSTICK_CODE_LOCAL
static
#else
extern "C"
#endif
DECOMP_NOINLINE s32 ButtonCode_GetJoystickForCode(s32 code)
{
    const s32 offset0 = code - 0x73;
    if ((u32)offset0 > 0xC1)
        return 0;
    if ((u32)offset0 <= 0x7F)
        return offset0 / 32;
    const s32 offset1 = code - 0xF3;
    if ((u32)offset1 <= 0x0F)
        return offset1 / 4;
    const s32 offset2 = code - 0x103;
    if ((u32)offset2 <= 0x2F)
        return offset2 / 12;
    return 0;
}
