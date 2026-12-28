// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_14058A400(void* self);
extern "C" void DestroyObject_14058AD60(void* self);
extern "C" void DestroyObject_14058B0E0(void* self);
extern "C" void DestroyObject_14058F070(void* self);
extern "C" void DestroyObject_14058FB10(void* self);
extern "C" void DestroyObject_140597C80(void* self);
extern "C" void DestroyObject_14059BC60(void* self);
extern "C" void DestroyObject_14059E5A0(void* self);
extern "C" void DestroyObject_1405A0F00(void* self);
extern "C" void DestroyObject_1405AA490(void* self);
extern "C" void DestroyObject_1405AE990(void* self);

// @decomp va=0x14058a3c0 symbol=IVP_VHash_ScalarDelete_14058A3C0 status=cleaned name=IVP_VHash::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_VHash_ScalarDelete_14058A3C0(void* self, unsigned flags)
{
    DestroyObject_14058A400(self);
    if (flags & 1)
        SizedDelete(self, 0x18);
    return self;
}

// @decomp va=0x14058ad20 symbol=CPhysicsCollision_ScalarDelete_14058AD20 status=cleaned name=CPhysicsCollision::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsCollision_ScalarDelete_14058AD20(void* self, unsigned flags)
{
    DestroyObject_14058AD60(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x14058b0a0 symbol=CPhysCollideCompactSurface_ScalarDelete_14058B0A0 status=cleaned name=CPhysCollideCompactSurface::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysCollideCompactSurface_ScalarDelete_14058B0A0(void* self, unsigned flags)
{
    DestroyObject_14058B0E0(self);
    if (flags & 1)
        SizedDelete(self, 0x58);
    return self;
}

// @decomp va=0x14058f030 symbol=CPhysicsInterface_ScalarDelete_14058F030 status=cleaned name=CPhysicsInterface::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsInterface_ScalarDelete_14058F030(void* self, unsigned flags)
{
    DestroyObject_14058F070(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}

// @decomp va=0x14058fad0 symbol=CPhysicsSurfaceProps_ScalarDelete_14058FAD0 status=cleaned name=CPhysicsSurfaceProps::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsSurfaceProps_ScalarDelete_14058FAD0(void* self, unsigned flags)
{
    DestroyObject_14058FB10(self);
    if (flags & 1)
        SizedDelete(self, 0x1D0);
    return self;
}

// @decomp va=0x140597e80 symbol=CCvar_ScalarDelete_140597E80 status=cleaned name=CCvar::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CCvar_ScalarDelete_140597E80(void* self, unsigned flags)
{
    DestroyObject_140597C80(self);
    if (flags & 1)
        SizedDelete(self, 0x158);
    return self;
}

// @decomp va=0x14059bc20 symbol=CEventSystem_ScalarDelete_14059BC20 status=cleaned name=CEventSystem::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CEventSystem_ScalarDelete_14059BC20(void* self, unsigned flags)
{
    DestroyObject_14059BC60(self);
    if (flags & 1)
        SizedDelete(self, 0x17F0);
    return self;
}

// @decomp va=0x14059e560 symbol=CProcessUtils_ScalarDelete_14059E560 status=cleaned name=CProcessUtils::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CProcessUtils_ScalarDelete_14059E560(void* self, unsigned flags)
{
    DestroyObject_14059E5A0(self);
    if (flags & 1)
        SizedDelete(self, 0x68);
    return self;
}

// @decomp va=0x1405a0ec0 symbol=CVTFTexture_ScalarDelete_1405A0EC0 status=cleaned name=CVTFTexture::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CVTFTexture_ScalarDelete_1405A0EC0(void* self, unsigned flags)
{
    DestroyObject_1405A0F00(self);
    if (flags & 1)
        SizedDelete(self, 0x128);
    return self;
}

// @decomp va=0x1405aa6a0 symbol=CColorCorrectionMgr_ScalarDelete_1405AA6A0 status=cleaned name=CColorCorrectionMgr::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CColorCorrectionMgr_ScalarDelete_1405AA6A0(void* self, unsigned flags)
{
    DestroyObject_1405AA490(self);
    if (flags & 1)
        SizedDelete(self, 0x290);
    return self;
}

// @decomp va=0x1405ae950 symbol=sub_1405ae950_ScalarDelete_1405AE950 status=cleaned name=sub_1405ae950 subsys=physics
extern "C" DECOMP_NOINLINE void* sub_1405ae950_ScalarDelete_1405AE950(void* self, unsigned flags)
{
    DestroyObject_1405AE990(self);
    if (flags & 1)
        SizedDelete(self, 0x50);
    return self;
}
