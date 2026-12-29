// Source Engine vphysics: CMatSystemSurface::vfunc_199 (GetFontWidth) implementation.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

extern "C" void GetCharABC_1405433B0(void*, int, int, int*, int*, int*);

// @decomp va=0x140548400 symbol=GetFontWidth_140548400 status=cleaned name=CMatSystemSurface::vfunc_199 subsys=physics
extern "C" DECOMP_NOINLINE int GetFontWidth_140548400(void* surface, int font, const char* format, ...)
{
    char text[1024];
    va_list args;
    va_start(args, format);
    s64 length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (size_t(length) > sizeof(text) - 1)
    {
        length = sizeof(text) - 1;
        text[length] = 0;
    }
    int width = 0;
    for (s64 i = 0; i < length; ++i)
    {
        int a, b, c;
        GetCharABC_1405433B0(surface, font, text[i], &a, &b, &c);
        if (i != 0)
            width += a;
        width += b;
        if (i != length - 1)
            width += c;
    }
    return width;
}
