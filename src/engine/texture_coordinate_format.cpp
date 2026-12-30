// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" const char* const g_TextureFormatNames_14133B9F0[];
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

// @decomp va=0x14027b300 symbol=FormatTextureCoordinates status=cleaned name=FormatTextureCoordinates subsys=engine_core
extern "C" void FormatTextureCoordinates(u64 format)
{
    char text[256];
    s32 index = 0;
    for (s32 shift = 24; shift < 64; shift += 4)
    {
        const u64 bits = format >> _mm_cvtsi128_si32(_mm_cvtsi32_si128(shift));
        if (static_cast<u8>(bits) & 15)
            Format_14047CBE0(text, sizeof(text), "%s(%d)|", g_TextureFormatNames_14133B9F0[bits & 15], index);
        ++index;
    }
}
