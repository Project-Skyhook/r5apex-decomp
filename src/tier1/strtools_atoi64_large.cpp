// Source Engine tier1: V_atoi64 implementation.
#include "tier0/platform.h"

// @decomp va=0x14047c560 symbol=V_atoi64_14047C560 status=cleaned name=V_atoi64 subsys=engine_core
extern "C" DECOMP_NOINLINE s64 V_atoi64_14047C560(const char* text)
{
    s64 sign;
    if (*text == '-')
    {
        sign = -1;
        ++text;
    }
    else
        sign = 1;
    s64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            s64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return sign * value;
        }
    }
    if (text[0] == 39)
        return sign * text[1];
    for (;;)
    {
        s64 c = *text++;
        if (c < '0' || c > '9')
            return sign * value;
        value = value * 10 + c - '0';
    }
}
