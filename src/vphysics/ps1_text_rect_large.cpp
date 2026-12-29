// Source Engine vphysics: CMatSystemSurface::vfunc_197 (DrawColoredTextRect) implementation.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>


extern "C" int FontTall_140543280(void*, int);
extern "C" __declspec(noalias) void FindBreak_140547BE0(void*, int, const char*, int&, int&);


#include <string.h>
#include <wchar.h>

namespace
{
struct Localize
{
    struct Methods
    {
        void* reserved[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Surface
{
    byte pad[0x40];
    int x, y;
    byte state[0xc8];
    int font;
};
static Localize* g_Localize_14D40B388;
extern "C" void SetColor_140544AA0(Surface*, int, int, int, int);
extern "C" void PrintText_1405450C0(Surface*, const wchar_t*, int);
}

// @decomp va=0x140548040 symbol=DrawColoredTextRect_140548040 status=cleaned name=CMatSystemSurface::vfunc_197 subsys=physics
extern "C" DECOMP_NOINLINE void DrawColoredTextRect_140548040(Surface* surface, int font, int x, int y,
                                                              int width, int height, int r, int g, int b, int a,
                                                              const char* format, ...)
{
    if (!font)
        return;
    char text[8192];
    va_list args;
    va_start(args, format);
    s64 length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (size_t(length) > sizeof(text) - 1)
    {
        length = sizeof(text) - 1;
        text[length] = 0;
    }

    surface->x = x;
    surface->y = y;
    SetColor_140544AA0(surface, r, g, b, a);
    surface->font = font;
    int step = FontTall_140543280(surface, font);
    int start = x;
    int right = x + width;
    int bottom = y + height;
    int count = 0;
    int pixels = 0;
    char word[512];
    for (int i = 0; i < int(length); i += count)
    {
        FindBreak_140547BE0(surface, font, text + i, count, pixels);
        if (text[i] == '\n')
        {
            x = start;
            y += step;
            count = 1;
            continue;
        }
        if (x + pixels >= right)
        {
            x = start;
            if (x + pixels >= right)
                break;
            y += step;
        }
        if (y + step >= bottom)
            break;
        if (count <= 0)
        {
            ++count;
            continue;
        }
        s64 size = count + 1;
        strncpy(word, text + i, size);
        if (size > 0)
            word[size - 1] = 0;
        surface->x = x;
        surface->y = y;
        wchar_t localized[1024];
        g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, word, localized, 1024);
        PrintText_1405450C0(surface, localized, int(wcslen(localized)));
        x += pixels;
    }
}
