// Source Engine engine: WriteU32 implementation.
#include "tier0/platform.h"

extern "C" const char g_DigitPairs_141325FA0[200];

// @decomp va=0x1401f3490 symbol=WriteU32_1401F3490 status=cleaned name=WriteU32 subsys=engine_core
extern "C" DECOMP_NOINLINE char* WriteU32_1401F3490(u32 value, char* buffer)
{
    const char* digits = g_DigitPairs_141325FA0;
    if (value < 10000)
    {
        const u32 pair1 = (value / 100) * 2;
        const u32 pair2 = (value % 100) * 2;
        if (value >= 1000)
            *buffer++ = digits[pair1];
        if (value >= 100)
            *buffer++ = digits[pair1 + 1];
        if (value >= 10)
            *buffer++ = digits[pair2];
        *buffer++ = digits[pair2 + 1];
    }
    else if (value < 100000000)
    {
        const u32 first = value / 10000;
        const u32 last = value % 10000;
        const u32 pair1 = (first / 100) * 2;
        const u32 pair2 = (first % 100) * 2;
        const u32 pair3 = (last / 100) * 2;
        const u32 pair4 = (last % 100) * 2;
        if (value >= 10000000)
            *buffer++ = digits[pair1];
        if (value >= 1000000)
            *buffer++ = digits[pair1 + 1];
        if (value >= 100000)
            *buffer++ = digits[pair2];
        *buffer++ = digits[pair2 + 1];
        *buffer++ = digits[pair3];
        *buffer++ = digits[pair3 + 1];
        *buffer++ = digits[pair4];
        *buffer++ = digits[pair4 + 1];
    }
    else
    {
        const u32 leading = value / 100000000;
        value %= 100000000;
        if (leading >= 10)
        {
            const u32 index = leading * 2;
            *buffer++ = digits[index];
            *buffer++ = digits[index + 1];
        }
        else
        {
            *buffer++ = char('0' + leading);
        }

        const u32 first = value / 10000;
        const u32 last = value % 10000;
        const u32 pair1 = (first / 100) * 2;
        const u32 pair2 = (first % 100) * 2;
        const u32 pair3 = (last / 100) * 2;
        const u32 pair4 = (last % 100) * 2;
        *buffer++ = digits[pair1];
        *buffer++ = digits[pair1 + 1];
        *buffer++ = digits[pair2];
        *buffer++ = digits[pair2 + 1];
        *buffer++ = digits[pair3];
        *buffer++ = digits[pair3 + 1];
        *buffer++ = digits[pair4];
        *buffer++ = digits[pair4 + 1];
    }
    return buffer;
}
