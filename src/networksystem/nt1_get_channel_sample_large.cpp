// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: GetGlyphAdvance implementation.
#include "tier0/platform.h"

namespace
{
struct Glyph
{
    float advance;
    u16 first;
    byte reserved[0x1a];
};

struct KerningPair
{
    u32 previousCodePoint;
    float delta;
};

struct FontAdvanceTable
{
    byte reserved[0x50];
    const Glyph* glyphs;
    const KerningPair* kerning;
};

extern "C" FontAdvanceTable* g_Fonts[];
extern "C" u32 FindFontGlyph_1402F4BC0(const void*, u32);

FORCEINLINE float FindKerningAdjustment(const FontAdvanceTable* font, const Glyph* glyph, u32 previousCodePoint)
{
    const u16 last = glyph[1].first;
    for (u16 i = glyph->first; i < last; ++i)
    {
        if (font->kerning[i].previousCodePoint == previousCodePoint)
            return font->kerning[i].delta;
    }
    return 0.0f;
}
}

// @decomp va=0x1402f5060 symbol=GetGlyphAdvance_1402F5060 status=cleaned name=GetGlyphAdvance subsys=network
extern "C" DECOMP_NOINLINE float GetGlyphAdvance_1402F5060(u32 previousCodePoint, u32 codePoint, u16 fontIndex)
{
    const auto* font = g_Fonts[fontIndex];
    const u32 glyphIndex = FindFontGlyph_1402F4BC0(font, codePoint);
    const auto* glyph = font->glyphs + glyphIndex;
    return FindKerningAdjustment(font, glyph, previousCodePoint) + glyph->advance;
}
