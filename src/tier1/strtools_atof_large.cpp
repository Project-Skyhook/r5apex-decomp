// @decomp-flags /fp:precise
// Source Engine tier1: V_atof implementation.
#include "tier0/platform.h"
#include <math.h>

extern "C" s64 V_atoi64_14047C560(const char*);

// @decomp va=0x14047c650 symbol=V_atof_14047C650 status=cleaned name=V_atof subsys=engine_core
extern "C" DECOMP_NOINLINE float V_atof_14047C650(const char* text)
{
    double sign;
    if (*text == '-')
    {
        ++text;
        sign = -1.0;
    }
    else
        sign = 1.0;
    double value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            int c = *text++;
            if (c >= '0' && c <= '9')
                value = value * 16 + (c - '0');
            else if (c >= 'a' && c <= 'f')
                value = value * 16 + (c - 'a' + 10);
            else if (c >= 'A' && c <= 'F')
                value = value * 16 + (c - 'A' + 10);
            else
                return float(value * sign);
        }
    }
    if (*text == 39)
        return float(sign * text[1]);

    int decimal = -1, digits = 0;
    int exponent = 0;
    for (;;)
    {
        int c = *text++;
        if (c == '.')
        {
            decimal = digits;
            continue;
        }
        if (c < '0' || c > '9')
        {
            if (c == 'e')
                exponent = int(V_atoi64_14047C560(text));
            break;
        }
        value = value * 10 + (c - '0');
        ++digits;
    }
    if (exponent)
        value *= exponent == 2 ? 100.0 : pow(10.0, exponent);
    if (decimal == -1)
        return float(value * sign);
    while (digits > decimal)
    {
        value /= 10;
        --digits;
    }
    return float(value * sign);
}
