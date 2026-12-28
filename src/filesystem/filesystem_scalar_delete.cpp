// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

struct InputSystemDtorRaw;
extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_14037E130(void* self);
extern "C" void DestroyObject_14037E5B0(void* self);
extern "C" void DestroyObject_14039E390(void* self);
extern "C" void CInputSystem_Dtor(InputSystemDtorRaw* self);
extern "C" void DestroyObject_1403A3580(void* self);
extern "C" void DestroyObject_1403B9D70(void* self);
extern "C" void DestroyObject_1403BB520(void* self);

// @decomp va=0x14037e0f0 symbol=CPackFile_ScalarDelete_14037E0F0 status=cleaned name=CPackFile::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CPackFile_ScalarDelete_14037E0F0(void* self, unsigned flags)
{
    DestroyObject_14037E130(self);
    if (flags & 1)
        SizedDelete(self, 0xE0);
    return self;
}

// @decomp va=0x14037e570 symbol=CBaseFileSystem_ScalarDelete_14037E570 status=cleaned name=CBaseFileSystem::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_ScalarDelete_14037E570(void* self, unsigned flags)
{
    DestroyObject_14037E5B0(self);
    if (flags & 1)
        SizedDelete(self, 0x2F0);
    return self;
}

// @decomp va=0x14039e440 symbol=CInputStackSystem_ScalarDelete_14039E440 status=cleaned name=CInputStackSystem::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CInputStackSystem_ScalarDelete_14039E440(void* self, unsigned flags)
{
    DestroyObject_14039E390(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}

// @decomp va=0x14039e8e0 symbol=CInputSystem_ScalarDelete_14039E8E0 status=cleaned name=CInputSystem::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CInputSystem_ScalarDelete_14039E8E0(void* self, unsigned flags)
{
    CInputSystem_Dtor(static_cast<InputSystemDtorRaw*>(self));
    if (flags & 1)
        SizedDelete(self, 0x1900);
    return self;
}

// @decomp va=0x1403a3540 symbol=CLocalize_ScalarDelete_1403A3540 status=cleaned name=CLocalize::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CLocalize_ScalarDelete_1403A3540(void* self, unsigned flags)
{
    DestroyObject_1403A3580(self);
    if (flags & 1)
        SizedDelete(self, 0x1A0);
    return self;
}

// @decomp va=0x1403b9d30 symbol=sub_1403b9d30_ScalarDelete_1403B9D30 status=cleaned name=sub_1403b9d30 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* sub_1403b9d30_ScalarDelete_1403B9D30(void* self, unsigned flags)
{
    DestroyObject_1403B9D70(self);
    if (flags & 1)
        SizedDelete(self, 0x1D0);
    return self;
}

// @decomp va=0x1403bb2d0 symbol=CMaterialSystem_ScalarDelete_1403BB2D0 status=cleaned name=CMaterialSystem::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem_ScalarDelete_1403BB2D0(void* self, unsigned flags)
{
    DestroyObject_1403BB520(self);
    if (flags & 1)
        SizedDelete(self, 0x9F8);
    return self;
}
