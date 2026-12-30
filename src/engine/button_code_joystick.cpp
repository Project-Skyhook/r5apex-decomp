// @decomp-ltcg
#include "tier0/platform.h"
#include "button_code_remap.h"

namespace
{
static DECOMP_NOINLINE int RemapJoystick_1402298B0(int code)
{
    return ButtonCode::RemapJoystick(code);
}
}

// @decomp va=0x140229970 symbol=ButtonCode_ForJoystick status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int ButtonCode_ForJoystick(int code, int pad)
{
    if (code < 0x73 || code > 0x134 || pad == 0)
        return code;
    if (pad < 0)
        pad = 0;
    else if (pad > 3)
        pad = 3;
    int mapped = RemapJoystick_1402298B0(code);
    if (mapped >= 0x73 && mapped <= 0xf2)
        return mapped + pad * 32;
    if (mapped >= 0xf3 && mapped <= 0x102)
        return mapped + pad * 4;
    if (mapped >= 0x103 && mapped <= 0x132)
        return mapped + pad * 12;
    return mapped;
}
