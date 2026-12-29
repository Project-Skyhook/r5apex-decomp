// @decomp-flags /d2SSAOptimizer-
// Source Engine materialsystem: UTF8_Validate implementation.
#include "tier0/platform.h"

namespace
{
static FORCEINLINE bool IsContinuation(u8 byte)
{
    return (byte & 0xc0) == 0x80;
}
}

// @decomp va=0x140437e90 symbol=UTF8_Validate_140437E90 status=cleaned name=UTF8_Validate subsys=rendering
extern "C" DECOMP_NOINLINE bool UTF8_Validate_140437E90(const char* text)
{
    for (;;)
    {
        const char* start = text;
        const char lead = *text++;
        if (lead >= 0)
        {
            if (!lead)
                return true;
            continue;
        }

        const char second = *text;
        if (!IsContinuation(second))
            return false;
        text = start + 2;
        if (static_cast<u8>(lead) < 0xe0)
        {
            if (static_cast<u8>(lead) < 0xc2)
                return false;
            continue;
        }

        const char third = *text;
        u32 codepoint = ((static_cast<u8>(lead) & 0x0f) << 6) | (second & 0x3f);
        codepoint = (codepoint << 6) | (third & 0x3f);
        if (!IsContinuation(third))
            return false;
        ++text;
        if (static_cast<u8>(lead) < 0xf0)
        {
            if (codepoint - 0xd800 <= 0x7ff)
                return false;
        }
        else
        {
            const char fourth = *text;
            if (!IsContinuation(fourth))
                return false;
            codepoint = (fourth & 0x3f) | (codepoint << 6);
            if (codepoint > 0x10ffff)
                return false;
            ++text;
        }
    }
}

