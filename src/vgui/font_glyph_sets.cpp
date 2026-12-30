// @decomp-ltcg
#include "tier0/platform.h"

#include "font_ranges.h"

using namespace VGuiFontRanges;

namespace
{
static DECOMP_NOINLINE void FontList_Add_140531600(FontList* self, Font* font, int low, int high)
{
    AddRange(self, font, low, high);
}

struct CommandLine
{
    struct Methods
    {
        void* pad00[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};

struct FontManager
{
    FontList* lists;
};
extern "C" FontManager g_Manager_1641E62C0;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" Font* GetFont_140532B60(FontManager*, const char*, int, int, int, int, int);
extern "C" Font* GetBitmapFont_140532D00(FontManager*, const char*, float, float, int);
}

// @decomp va=0x1405430d0 symbol=Surface_SetFontGlyphSet status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Surface_SetFontGlyphSet(void*, int font, const char* name, int tall, int weight, int blur, int scanlines, int flags)
{
    auto cmd = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (cmd->methods->FindParm(cmd, "-tools"))
    {
        FontList& list = g_Manager_1641E62C0.lists[font];
        if (list.count > 0)
        {
            list.count = 0;
            list.width = list.height = 0;
        }

        Font* created = GetFont_140532B60(&g_Manager_1641E62C0, name, tall, weight, blur, scanlines, flags);
        g_Manager_1641E62C0.lists[font].tall = tall;
        if (!created)
            return false;
        FontList_Add_140531600(&g_Manager_1641E62C0.lists[font], created, 0, 0xffff);
    }
    else
    {
        g_Manager_1641E62C0.lists[font].tall = tall;
    }
    return true;
}

static FORCEINLINE bool SetBitmap(FontManager* manager, int font, const char* name, float scaleX, float scaleY, int flags)
{
    FontList& list = manager->lists[font];
    if (list.count > 0)
    {
        list.count = 0;
        list.width = list.height = 0;
    }

    Font* created = GetBitmapFont_140532D00(manager, name, scaleX, scaleY, flags);
    if (created)
    {
        FontList_Add_140531600(&manager->lists[font], created, 0, 0xff);
        return true;
    }
    return false;
}

// @decomp va=0x1405431b0 symbol=Surface_SetBitmapFontGlyphSet status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Surface_SetBitmapFontGlyphSet(void*, int font, const char* name, float scaleX, float scaleY, int flags, int tall)
{
    auto cmd = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (cmd->methods->FindParm(cmd, "-tools"))
        return SetBitmap(&g_Manager_1641E62C0, font, name, scaleX, scaleY, flags);
    g_Manager_1641E62C0.lists[font].tall = tall;
    return true;
}

extern "C" int IsSpace_1411BBDEC(wchar_t);

// @decomp va=0x140532e90 symbol=FontManager_GetCharacterWidth status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FontManager_GetCharacterWidth(FontManager* self, int font, int ch)
{
    if (!IsSpace_1411BBDEC(wchar_t(ch)))
    {
        FontList& list = self->lists[font];
        Font* found = nullptr;
        for (int i = 0; i < list.count; ++i)
        {
            Range& range = list.data[i];
            if (ch >= range.low && ch <= range.high)
            {
                found = list.data[i].font;
                break;
            }
        }

        int a, b, c;
        if (found)
            found->methods->GetABC(found, ch, &a, &b, &c);
        else
        {
            a = c = 0;

            b = self->lists[font].width;
        }
        return a + b + c;
    }
    return 0;
}
