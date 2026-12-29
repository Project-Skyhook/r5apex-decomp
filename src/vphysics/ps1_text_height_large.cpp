// Source Engine vphysics: CMatSystemSurface::vfunc_198 (DrawTextHeight) implementation.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

extern "C" __declspec(noalias) void GetCharABC_1405433B0(void*, int, int, int*, int*, int*);

extern "C" int FontTall_140543280(void*, int);
extern "C" __declspec(noalias) void FindBreak_140547BE0(void*, int, const char*, int&, int&);

// @decomp va=0x140547e40 symbol=DrawTextHeight_140547E40 status=cleaned name=CMatSystemSurface::vfunc_198 subsys=physics
extern "C" DECOMP_NOINLINE void DrawTextHeight_140547E40(void* surface, int font, int width, int& height,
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

    int x = 0;
    int y = 0;
    int step = FontTall_140543280(surface, font);
    int count = 0;
    int pixels = 0;
    for (int i = 0; i < int(length); i += count)
    {
        FindBreak_140547BE0(surface, font, text + i, count, pixels);
        if (text[i] == '\n')
        {
            x = 0;
            y += step;
            count = 1;
            continue;
        }
        if (!count)
        {
            count = 1;
            continue;
        }
        if (x + pixels >= width)
        {
            x = 0;
            if (pixels >= width)
                break;
            y += step;
        }

        for (int j = 0; j < count; ++j)
        {
            int a, b, c;
            GetCharABC_1405433B0(surface, font, text[i + j], &a, &b, &c);
            x += a + b + c;
        }
    }
    height = y + step;
}
