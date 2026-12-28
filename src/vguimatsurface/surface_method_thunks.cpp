#include "tier0/platform.h"
#include <intrin.h>

// Recover the owning object from a secondary interface pointer.
static FORCEINLINE void* AdjustThis(void* self, u64 offset)
{
    u64 address;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &address);
    return reinterpret_cast<void*>(address);
}

struct CWin32Surface;
struct VirtualObject;

extern "C" bool Sub_1401B3480(void* self, void* factory); // 0x1401b3480
extern "C" bool Sub_140518590(void* self, int font, const char* face, int height, int weight, int blur, int scanlines, int flags); // 0x140518590
extern "C" bool Sub_140518830(void* self, const char* fileName); // 0x140518830
extern "C" bool Sub_14053D700(void* self, void* factory); // 0x14053d700
extern "C" bool Sub_1405430D0(void* self, int font, const char* face, int height, int weight, int blur, int scanlines, int flags); // 0x1405430d0
extern "C" bool Sub_1405431B0(void* self, int font, const char* name, float scaleX, float scaleY, int flags, int options); // 0x1405431b0
extern "C" bool Sub_140543E30(void* self, const char* fileName); // 0x140543e30
extern "C" const char* Sub_1405441C0(void* self, const char* name); // 0x1405441c0
extern "C" int Sub_140518640(void* self, int font); // 0x140518640
extern "C" int Sub_140518670(void* self, int font); // 0x140518670
extern "C" int Sub_14053DCC0(void* self); // 0x14053dcc0
extern "C" int Sub_140543280(void* self, int font); // 0x140543280
extern "C" int Sub_140543310(void* self, int font); // 0x140543310
extern "C" u64 CWin32Surface_Forward_140515100(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3); // 0x140515100
extern "C" void Sub_1405140E0(void* self); // 0x1405140e0
extern "C" void Sub_14053E1F0(void* self); // 0x14053e1f0
extern "C" void Sub_140543FE0(void* self, const char* name, const char* path); // 0x140543fe0
extern "C" void Sub_1405458F0(void* self, int* width, int* height); // 0x1405458f0
extern "C" void Win32Surface_GetCharABCwide(CWin32Surface* self, int font, int ch, int& a, int& b, int& c); // 0x140518790
extern "C" void* Sub_140514CF0(void* self, const char* name); // 0x140514cf0
extern "C" void* Sub_14053D7D0(void* self, const char* name); // 0x14053d7d0

// @decomp va=0x140530cd0 symbol=CWin32Surface_GetCharABCwide_140530CD0 status=matched name=CWin32Surface::vfunc_13 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_GetCharABCwide_140530CD0(void* self, int font, int ch, int& a, int& b, int& c)
{
    Win32Surface_GetCharABCwide(static_cast<CWin32Surface*>(AdjustThis(self, 0x8)), font, ch, a, b, c);
}

// @decomp va=0x140530cdc symbol=CWin32Surface_AddFontFile_140530CDC status=matched name=CWin32Surface::vfunc_15 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_AddFontFile_140530CDC(void* self, const char* fileName)
{
    return Sub_140518830(AdjustThis(self, 0x8), fileName);
}

// @decomp va=0x140530ce8 symbol=CWin32Surface_QueryInterface_140530CE8 status=matched name=CWin32Surface::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CWin32Surface_QueryInterface_140530CE8(void* self, const char* name)
{
    return Sub_140514CF0(AdjustThis(self, 0x8), name);
}

// @decomp va=0x140530cf4 symbol=CWin32Surface_FontMetric_140530CF4 status=matched name=CWin32Surface::vfunc_12 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CWin32Surface_FontMetric_140530CF4(void* self, int font)
{
    return Sub_140518670(AdjustThis(self, 0x8), font);
}

// @decomp va=0x140530d0c symbol=CWin32Surface_Forward_140530D0C status=matched name=CWin32Surface::vfunc_9 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_Forward_140530D0C(void* self, int font, const char* face, int height, int weight, int blur, int scanlines, int flags)
{
    return Sub_140518590(AdjustThis(self, 0x8), font, face, height, weight, blur, scanlines, flags);
}

// @decomp va=0x140530d3c symbol=CWin32Surface_Forward_140530D3C status=matched name=CWin32Surface::vfunc_22 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 CWin32Surface_Forward_140530D3C(void* self, u64 arg1, u64 arg2, u64 arg3)
{
    return CWin32Surface_Forward_140515100(static_cast<VirtualObject*>(AdjustThis(self, 0x8)), arg1, arg2, arg3);
}

// @decomp va=0x140530d48 symbol=CWin32Surface_FontMetric_140530D48 status=matched name=CWin32Surface::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CWin32Surface_FontMetric_140530D48(void* self, int font)
{
    return Sub_140518640(AdjustThis(self, 0x8), font);
}

// @decomp va=0x140530d54 symbol=CWin32Surface_Shutdown_140530D54 status=matched name=CWin32Surface::vfunc_5 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_Shutdown_140530D54(void* self)
{
    Sub_1405140E0(AdjustThis(self, 0x8));
}

// @decomp va=0x140530d78 symbol=CWin32Surface_Connect_140530D78 status=matched name=CWin32Surface::vfunc_1 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CWin32Surface_Connect_140530D78(void* self, void* factory)
{
    return Sub_1401B3480(AdjustThis(self, 0x8), factory);
}

// @decomp va=0x14054cae0 symbol=CMatSystemSurface_Shutdown_14054CAE0 status=matched name=CMatSystemSurface::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Shutdown_14054CAE0(void* self)
{
    Sub_14053E1F0(AdjustThis(self, 0x8));
}

// @decomp va=0x14054caec symbol=CMatSystemSurface_Forward_14054CAEC status=matched name=CMatSystemSurface::vfunc_19 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_Forward_14054CAEC(void* self, int font, const char* name, float scaleX, float scaleY, int flags, int options)
{
    return Sub_1405431B0(AdjustThis(self, 0x8), font, name, scaleX, scaleY, flags, options);
}

// @decomp va=0x14054caf8 symbol=CMatSystemSurface_Forward_14054CAF8 status=matched name=CMatSystemSurface::vfunc_18 subsys=physics
extern "C" DECOMP_NOINLINE const char* CMatSystemSurface_Forward_14054CAF8(void* self, const char* name)
{
    return Sub_1405441C0(AdjustThis(self, 0x8), name);
}

// @decomp va=0x14054cb04 symbol=CMatSystemSurface_AddFontFile_14054CB04 status=matched name=CMatSystemSurface::vfunc_16 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_AddFontFile_14054CB04(void* self, const char* fileName)
{
    return Sub_140543E30(AdjustThis(self, 0x8), fileName);
}

// @decomp va=0x14054cb1c symbol=CMatSystemSurface_GetDimensions_14054CB1C status=matched name=CMatSystemSurface::vfunc_22 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetDimensions_14054CB1C(void* self, int* width, int* height)
{
    Sub_1405458F0(AdjustThis(self, 0x8), width, height);
}

// @decomp va=0x14054cb40 symbol=CMatSystemSurface_Init_14054CB40 status=matched name=CMatSystemSurface::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE int CMatSystemSurface_Init_14054CB40(void* self)
{
    return Sub_14053DCC0(AdjustThis(self, 0x8));
}

// @decomp va=0x14054cb4c symbol=CMatSystemSurface_Connect_14054CB4C status=matched name=CMatSystemSurface::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_Connect_14054CB4C(void* self, void* factory)
{
    return Sub_14053D700(AdjustThis(self, 0x8), factory);
}

// @decomp va=0x14054cb58 symbol=CMatSystemSurface_FontMetric_14054CB58 status=matched name=CMatSystemSurface::vfunc_12 subsys=physics
extern "C" DECOMP_NOINLINE int CMatSystemSurface_FontMetric_14054CB58(void* self, int font)
{
    return Sub_140543310(AdjustThis(self, 0x8), font);
}

// @decomp va=0x14054cb64 symbol=CMatSystemSurface_Forward_14054CB64 status=matched name=CMatSystemSurface::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_Forward_14054CB64(void* self, int font, const char* face, int height, int weight, int blur, int scanlines, int flags)
{
    return Sub_1405430D0(AdjustThis(self, 0x8), font, face, height, weight, blur, scanlines, flags);
}

// @decomp va=0x14054cb94 symbol=CMatSystemSurface_FontMetric_14054CB94 status=matched name=CMatSystemSurface::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE int CMatSystemSurface_FontMetric_14054CB94(void* self, int font)
{
    return Sub_140543280(AdjustThis(self, 0x8), font);
}

// @decomp va=0x14054cba0 symbol=CMatSystemSurface_Forward_14054CBA0 status=matched name=CMatSystemSurface::vfunc_17 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Forward_14054CBA0(void* self, const char* name, const char* path)
{
    Sub_140543FE0(AdjustThis(self, 0x8), name, path);
}

// @decomp va=0x14054cbac symbol=CMatSystemSurface_QueryInterface_14054CBAC status=matched name=CMatSystemSurface::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_QueryInterface_14054CBAC(void* self, const char* name)
{
    return Sub_14053D7D0(AdjustThis(self, 0x8), name);
}
