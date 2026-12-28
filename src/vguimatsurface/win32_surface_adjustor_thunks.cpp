#include "tier0/platform.h"
#include <intrin.h>

// Secondary interfaces forward the deleting destructor to the owning object.
template<class T>
static FORCEINLINE T* AdjustThis(void* self, u64 offset)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &base);
    return reinterpret_cast<T*>(base);
}

extern "C" void* ScalarDeletingDtor_140513b90(void* self, u32 flags); // 0x140513b90

// @decomp va=0x140530cc4 symbol=CWin32Surface_AdjustDtor_140530cc4 status=matched name=CWin32Surface::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CWin32Surface_AdjustDtor_140530cc4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140513b90(AdjustThis<void>(self, 0x8), flags);
}

struct CWin32Surface;
namespace vgui { class CWin32Surface; }
extern "C" void CWin32Surface_GetScreenSize(vgui::CWin32Surface* self, int& wide, int& tall); // 0x140515070
extern "C" int Win32Surface_CreateFont(CWin32Surface* self); // 0x140518580
extern "C" void CEngineClient_vfunc_19(void* self, int* wide, int* tall); // 0x140201cd0
extern "C" const char* Win32Surface_GetFontName(CWin32Surface* self, int font); // 0x140518930

// @decomp va=0x140530d18 symbol=CWin32Surface_GetScreenSize_Adjust_140530d18 status=matched name=CWin32Surface::vfunc_21 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_GetScreenSize_Adjust_140530d18(void* self, int& wide, int& tall)
{
    return CWin32Surface_GetScreenSize(AdjustThis<vgui::CWin32Surface>(self, 0x8), wide, tall);
}

// @decomp va=0x140530d24 symbol=Win32Surface_CreateFont_Adjust_140530d24 status=matched name=CWin32Surface::vfunc_8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int Win32Surface_CreateFont_Adjust_140530d24(void* self)
{
    return Win32Surface_CreateFont(AdjustThis<CWin32Surface>(self, 0x8));
}

// @decomp va=0x140530d60 symbol=CEngineClient_vfunc_19_Adjust_140530d60 status=matched name=CWin32Surface::vfunc_23 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_19_Adjust_140530d60(void* self, int* wide, int* tall)
{
    return CEngineClient_vfunc_19(AdjustThis<void>(self, 0x8), wide, tall);
}

// @decomp va=0x140530d6c symbol=Win32Surface_GetFontName_Adjust_140530d6c status=matched name=CWin32Surface::vfunc_10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* Win32Surface_GetFontName_Adjust_140530d6c(void* self, int font)
{
    return Win32Surface_GetFontName(AdjustThis<CWin32Surface>(self, 0x8), font);
}
