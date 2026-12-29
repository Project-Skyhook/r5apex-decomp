// Source Engine tier1: CanBreakAfter implementation.
#include "tier0/platform.h"

namespace
{
extern "C" int IsAscii_1411BBDDC(wchar_t);
extern "C" int IsAlnum_1411BBDC4(wchar_t);
extern "C" const wchar_t g_NoEnd_141314EA0[51];
extern "C" const wchar_t g_NoBegin_141314940[147];
extern "C" const wchar_t g_NoRepeat_141314514[3];

template<size_t Count>
static FORCEINLINE bool Allowed(wchar_t c, const wchar_t (&excluded)[Count])
{
    for (const wchar_t* p = excluded; intptr_t(p) < intptr_t(excluded + Count); ++p)
        if (c == *p)
            return false;
    return true;
}
}

// @decomp va=0x14047d8f0 symbol=CanBreakAfter_14047D8F0 status=cleaned name=CanBreakAfter subsys=engine_core
extern "C" DECOMP_NOINLINE bool CanBreakAfter_14047D8F0(const wchar_t* text)
{
    if (!text || !text[0] || !text[1])
        return false;
    wchar_t first = text[0];
    wchar_t second = text[1];
    if (IsAscii_1411BBDDC(first) && IsAscii_1411BBDDC(second) &&
        IsAlnum_1411BBDC4(first) && IsAlnum_1411BBDC4(second))
        return false;
    if (!Allowed(first, g_NoEnd_141314EA0) || !Allowed(second, g_NoBegin_141314940))
        return false;
    if (first == second && !Allowed(first, g_NoRepeat_141314514))
        return false;
    return true;
}
