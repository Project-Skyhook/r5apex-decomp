// Source Engine vphysics: CMatSystemSurface::vfunc_203 (GetTextWidth) implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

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
struct FontVar
{
    byte state[0x58];
    const char* value;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" int g_Flags_141F0C338;
extern "C" FontVar* g_Font_141F0C348;
extern "C" u16 (*g_GetFont_14D410AB8)(const char*, const char*);
extern "C" void (*g_Measure_14D410AA0)(const char*, u16, float, int, float*, float*);
extern "C" void ConvertText_14053CB70(char*, const wchar_t*, int);
}

// @decomp va=0x1405482d0 symbol=GetTextWidth_1405482D0 status=cleaned name=CMatSystemSurface::vfunc_203 subsys=physics
extern "C" DECOMP_NOINLINE int GetTextWidth_1405482D0(void*, u16 font, int size, const char* format, ...)
{
    char text[1024];
    char converted[1024];
    wchar_t localized[2048];
    va_list args;
    va_start(args, format);
    int length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, text, localized, 2048);
    if (!font)
    {
        const char* name = g_Flags_141F0C338 & 0x1000 ? "FCVAR_NEVER_AS_STRING" :
            (g_Font_141F0C348->value ? g_Font_141F0C348->value : "");
        font = g_GetFont_14D410AB8(name, name);
    }
    ConvertText_14053CB70(converted, localized, sizeof(converted));
    float width, height;
    g_Measure_14D410AA0(converted, font, float(size), 0, &width, &height);
    return int(width);
}
