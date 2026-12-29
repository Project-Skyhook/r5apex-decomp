// VGUI panel float setter and Win32 surface vector clear helpers
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1404d0350 symbol=SetPanelFloat_1404D0350 status=cleaned name=SetPanelFloat subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetPanelFloat_1404D0350(u8* self, u8 flag, float value)
{
    u8*& panel = *reinterpret_cast<u8**>(self + 0x30);
    panel[0x58] = flag;
    *reinterpret_cast<float*>(panel + 0x5C) = value;
}

// @decomp va=0x1405189c0 symbol=ClearVector4_1405189C0 status=cleaned name=CWin32Surface::vfunc_166 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float* ClearVector4_1405189C0(void*, float* out)
{
    _mm_storeu_ps(out, _mm_setzero_ps());
    return out;
}
