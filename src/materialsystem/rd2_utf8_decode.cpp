// Source Engine materialsystem: UTF8_DecodeMultibyte implementation.
#include "tier0/platform.h"

namespace
{
static FORCEINLINE bool IsContinuation(u8 byte)
{
    return (byte & 0xc0) == 0x80;
}
}

// @decomp va=0x140437dd0 symbol=UTF8_DecodeMultibyte_140437DD0 status=cleaned name=UTF8_DecodeMultibyte subsys=rendering
extern "C" DECOMP_NOINLINE u32 UTF8_DecodeMultibyte_140437DD0(const char** next, const char* text, u8 lead)
{
    const u8 second = text[1];
    if (!IsContinuation(second))
        return 0;
    text += 2;
    if (lead < 0xe0)
    {
        if (lead < 0xc2)
            return 0;
        *next = text;
        return ((lead & 0x3f) << 6) | (second & 0x3f);
    }

    const char third = *text;
    if (!IsContinuation(third))
        return 0;
    ++text;
    u32 codepoint = ((lead & 0x0f) << 6) | (second & 0x3f);
    codepoint = (codepoint << 6) | (third & 0x3f);
    if (lead < 0xf0)
    {
        if (codepoint - 0xd800 <= 0x7ff)
            return 0;
    }
    else
    {
        const char fourth = *text++;
        if (!IsContinuation(fourth))
            return 0;
        codepoint = (fourth & 0x3f) | (codepoint << 6);
        if (codepoint > 0x10ffff)
            return 0;
    }
    *next = text;
    return codepoint;
}
