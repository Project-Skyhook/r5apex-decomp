#include "tier0/platform.h"
#include <intrin.h>

// Recover the owning object from a secondary interface pointer.
static FORCEINLINE void* AdjustThis(void* self, u64 offset)
{
    u64 address;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &address);
    return reinterpret_cast<void*>(address);
}

extern "C" u32 Sub_14053BB20(void* self, const char* name, const char* path); // 0x14053bb20
extern "C" void Sub_1405186F0(void* self, int font, int ch, int* a, int* b, int* c); // 0x1405186f0
extern "C" void Sub_1405433B0(void* self, int font, int ch, int* a, int* b, int* c); // 0x1405433b0
extern "C" void Sub_140544370(void* self, int font, const wchar_t* text); // 0x140544370

// @decomp va=0x140530d00 symbol=CWin32Surface_GetGlyphMetrics_140530D00 status=cleaned name=CWin32Surface::vfunc_14 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_GetGlyphMetrics_140530D00(void* self, int font, int ch, int* a, int* b, int* c)
{
    Sub_1405186F0(AdjustThis(self, 8), font, ch, a, b, c);
}

// @decomp va=0x140548f70 symbol=CMatSystemSurface_Forward_140548F70 status=cleaned name=CMatSystemSurface::vfunc_140 subsys=physics
extern "C" DECOMP_NOINLINE u32 CMatSystemSurface_Forward_140548F70(void* self, const char* name, const char* path)
{
    return Sub_14053BB20(self, name, path);
}

// @decomp va=0x14054cad4 symbol=CMatSystemSurface_PrepareText_14054CAD4 status=cleaned name=CMatSystemSurface::vfunc_30 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_PrepareText_14054CAD4(void* self, int font, const wchar_t* text)
{
    Sub_140544370(AdjustThis(self, 8), font, text);
}

// @decomp va=0x14054cb34 symbol=CMatSystemSurface_GetGlyphMetrics_14054CB34 status=cleaned name=CMatSystemSurface::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetGlyphMetrics_14054CB34(void* self, int font, int ch, int* a, int* b, int* c)
{
    Sub_1405433B0(AdjustThis(self, 8), font, ch, a, b, c);
}
