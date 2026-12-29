// Source Engine vguimatsurface: CMatSystemSurface::vfunc_183 (GetSurfaceKerning) implementation.
#include "tier0/platform.h"

namespace
{
struct FontManager
{
    void* entries;
};
}

extern "C" FontManager g_FontManager_1641E62C0;
extern "C" void MeasureGlyph_1405332D0(FontManager*, int, wchar_t, wchar_t, wchar_t, float*, float*, float*);

// @decomp va=0x1405435f0 symbol=GetSurfaceKerning_1405435F0 status=cleaned name=CMatSystemSurface::vfunc_183 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetSurfaceKerning_1405435F0(
    void*, int font, wchar_t ch, wchar_t previous, wchar_t next, float* width, float* left, float* right)
{
    *width = 0.0f;
    *left = 0.0f;
    if (font)
        MeasureGlyph_1405332D0(&g_FontManager_1641E62C0, font, ch, previous, next, width, left, right);
}
