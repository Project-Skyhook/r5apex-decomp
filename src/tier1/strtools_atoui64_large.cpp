// Source Engine tier1: V_atoui64 implementation.
#include "tier0/platform.h"

// @decomp va=0x14047c4b0 symbol=V_atoui64_14047C4B0 status=cleaned name=V_atoui64 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 V_atoui64_14047C4B0(const char* text)
{
    u64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            u64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return value;
        }
    }
    if (text[0] == 39)
        return text[1];
    for (;;)
    {
        u64 c = *text++;
        if (c < '0' || c > '9')
            return value;
        value = value * 10 + c - '0';
    }
}
