#pragma once

#include "tier0/platform.h"

namespace ButtonCode
{
static FORCEINLINE int RemapJoystick(int code)
{
    if (code >= 0x73 && code <= 0xF2)
        return ((code - 0x73) % 32) + 0x73;
    if (code >= 0xF3 && code <= 0x102)
        return ((code - 0xF3) % 4) + 0xF3;
    if (code >= 0x103 && code <= 0x132)
        return ((code - 0x103) % 12) + 0x103;
    return code;
}
}
