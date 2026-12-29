// Source Engine networksystem: FindFontGlyph implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Font
{
    const char* name;
    byte reserved[6];
    u16 blockCount;
    byte pad[4];
    u32 firstCodePoint;
    byte indicesPad[0x18];
    const u16* blocks;
    const u16* glyphOffsets;
    const u64* occupancy;
};

extern "C" void ReportError_1401EAF50(int, const char*, ...);
}

// @decomp va=0x1402f4bc0 symbol=FindFontGlyph_1402F4BC0 status=cleaned name=FindFontGlyph subsys=network
extern "C" DECOMP_NOINLINE u32 FindFontGlyph_1402F4BC0(const void* object, u32 codePoint)
{
    const auto* font = static_cast<const Font*>(object);
    const u32 first = font->firstCodePoint;
    const u32 count = font->blockCount;
    constexpr u32 MissingGlyph = 0x25a1;

    for (;;)
    {
        const u32 index = codePoint - first;
        const u32 block = index >> 6;
        if (block < count)
        {
            const u16 entry = font->blocks[block];
            const u64 occupied = font->occupancy[entry];
            const u64 bit = 1ull << (index & 63);
            if (occupied & bit)
                return font->glyphOffsets[entry] + static_cast<u32>(__popcnt64(occupied & (bit - 1)));
        }
        if (codePoint == MissingGlyph)
            break;
        codePoint = MissingGlyph;
    }

    ReportError_1401EAF50(5, "Font %s doesn't have the code point U+%04X which is required to display a missing glyph.\n",
        font->name, MissingGlyph);
    return ~0u;
}
