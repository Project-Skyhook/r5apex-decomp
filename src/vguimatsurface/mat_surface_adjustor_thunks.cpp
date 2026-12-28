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

extern "C" void* ScalarDeletingDtor_14053cfd0(void* self, u32 flags); // 0x14053cfd0

// @decomp va=0x14054cb88 symbol=CMatSystemSurface_AdjustDtor_14054cb88 status=matched name=CMatSystemSurface::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_AdjustDtor_14054cb88(void* self, u32 flags)
{
    return ScalarDeletingDtor_14053cfd0(AdjustThis<void>(self, 0x8), flags);
}

struct CMatSystemSurface;
namespace vgui { class CMatSystemSurface; }
extern "C" void* CMatSystemSurface_GetDependencies(vgui::CMatSystemSurface* self); // 0x14053d880
extern "C" bool MatSystemSurface_AddCustomFontFile(CMatSystemSurface* self, const char* fontFileName); // 0x140543db0
extern "C" void CMatSystemSurface_Disconnect(vgui::CMatSystemSurface* self); // 0x14053d7c0
extern "C" void CMatSystemSurface_GetScreenSize(CMatSystemSurface* self, s32* wide, s32* tall); // 0x1405458c0

// @decomp va=0x14054cb10 symbol=CMatSystemSurface_GetDependencies_Adjust_14054cb10 status=matched name=CMatSystemSurface::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_GetDependencies_Adjust_14054cb10(void* self)
{
    return CMatSystemSurface_GetDependencies(AdjustThis<vgui::CMatSystemSurface>(self, 0x8));
}

// @decomp va=0x14054cb28 symbol=MatSystemSurface_AddCustomFontFile_Adjust_14054cb28 status=matched name=CMatSystemSurface::vfunc_15 subsys=physics
extern "C" DECOMP_NOINLINE bool MatSystemSurface_AddCustomFontFile_Adjust_14054cb28(void* self, const char* fontFileName)
{
    return MatSystemSurface_AddCustomFontFile(AdjustThis<CMatSystemSurface>(self, 0x8), fontFileName);
}

// @decomp va=0x14054cb70 symbol=CMatSystemSurface_Disconnect_Adjust_14054cb70 status=matched name=CMatSystemSurface::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Disconnect_Adjust_14054cb70(void* self)
{
    return CMatSystemSurface_Disconnect(AdjustThis<vgui::CMatSystemSurface>(self, 0x8));
}

// @decomp va=0x14054cb7c symbol=CMatSystemSurface_GetScreenSize_Adjust_14054cb7c status=matched name=CMatSystemSurface::vfunc_21 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetScreenSize_Adjust_14054cb7c(void* self, s32* wide, s32* tall)
{
    return CMatSystemSurface_GetScreenSize(AdjustThis<CMatSystemSurface>(self, 0x8), wide, tall);
}
