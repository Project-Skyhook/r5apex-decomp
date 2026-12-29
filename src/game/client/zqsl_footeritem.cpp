#include <wchar.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Layout
{
    byte pad[0xcc];
    int start;
    byte rest[8];
};
struct Panel : Object
{
    byte pad[0x714 - 8];
    int index;
    Layout layouts[3];
    byte gap[0x9d0 - 0x718 - 3 * 0xd8];
    int iconFont, textFont;
    byte gap2[0xc];
    int iconGap, unused, spacing, rowHeight;
    int reserved;
    unsigned foreground, altForeground;
};

extern "C"
{
    extern Object* g_Localize_14D40B388;
    extern Object* g_Surface_14D40B3B0;
    extern Object* g_Panels_14D40B358;
    extern Object* g_Engine_14D415040;
}

static FORCEINLINE int Width(Panel* panel)
{
    int width, height;
    Object* panels = g_Panels_14D40B358;
    void** methods = panels->methods;
    reinterpret_cast<void (*)(Object*, void*, int*, int*)>(methods[12])(panels, Call<0, void*>(panel), &width, &height);
    return width;
}
}

// @decomp va=0x14093ed00 symbol=FooterItem_14093ED00 status=cleaned name=DrawFooterItem subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterItem_14093ED00(Panel* panel, int* x, int* y, const char* icon, const char* label, bool nextRow)
{
    Layout& layout = panel->layouts[panel->index];
    int iconLength = 0;
    int font = panel->textFont;
    wchar_t iconBuffer[128] = {};
    const wchar_t* glyph = nullptr;
    if (icon)
    {
        glyph = Call<0x58, const wchar_t*>(g_Localize_14D40B388, icon);
        if (!glyph)
        {
            iconLength = Call<0x68, s64>(g_Localize_14D40B388, icon, iconBuffer, sizeof(iconBuffer));
            glyph = iconBuffer;
        }
        else
            iconLength = int(wcslen(glyph));
    }
    int screenWidth, screenHeight;
    Call<0x1a8, void>(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    int iconWidth = 0, iconHeight = 0;
    if (glyph)
        Call<0x2e8, void>(g_Surface_14D40B3B0, panel->iconFont, glyph, &iconWidth, &iconHeight);
    int advance = iconWidth + panel->iconGap;
    int textWidth = 0, textHeight = 0;
    const wchar_t* text = reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    int length = 0;
    wchar_t textBuffer[256];
    if (label && *label)
    {
        text = Call<0x58, const wchar_t*>(g_Localize_14D40B388, label);
        if (!text)
        {
            Call<0x68, s64>(g_Localize_14D40B388, label, textBuffer, sizeof(textBuffer));
            text = textBuffer;
        }
        length = int(wcslen(text));
        Call<0x2e8, void>(g_Surface_14D40B3B0, font, text, &textWidth, &textHeight);
        advance += textWidth + panel->spacing;
    }
    if (*x != layout.start && (nextRow || *x + advance > Width(panel)))
    {
        *x = layout.start;
        *y += panel->rowHeight;
    }
    if (glyph)
    {
        Call<0xb0, void>(g_Surface_14D40B3B0, panel->iconFont);
        Call<0xd0, void>(g_Surface_14D40B3B0, *x, *y);
        Call<0xc8, void>(g_Surface_14D40B3B0, 255, 255, 255, 255);
        Call<0xf0, void>(g_Surface_14D40B3B0, glyph, s64(iconLength));
    }
    if (text)
    {
        int left = *x + panel->iconGap + iconWidth;
        Call<0xb0, void>(g_Surface_14D40B3B0, font);
        Call<0xd0, void>(g_Surface_14D40B3B0, left, *y);
        const char* level = Call<0x690, const char*>(g_Engine_14D415040);
        unsigned color = level && *level && !Call<0x818, bool>(g_Engine_14D415040) ? panel->altForeground : panel->foreground;
        Call<0xc0, void>(g_Surface_14D40B3B0, color);
        Call<0xf0, void>(g_Surface_14D40B3B0, text, s64(length));
    }
    *x += advance;
}
