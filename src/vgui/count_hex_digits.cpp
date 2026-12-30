#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1404ff370 symbol=CountHexDigits_1404FF370 status=cleaned name=CountHexDigits subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CountHexDigits_1404FF370(const wchar_t* text)
{
    int length = 0;
    for (int count = 0; count < 8; ++count)
    {
        const wchar_t c = *text;
        if (!(static_cast<unsigned short>(c - L'0') <= 9 ||
            static_cast<unsigned short>(c - L'A') <= 5 ||
            static_cast<unsigned short>(c - L'a') <= 5))
            return length;
        ++length;
        text = reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(text))));
        ++text;
    }
    return length;
}
