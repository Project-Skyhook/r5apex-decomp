// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140B2BB70(void* self);
extern "C" void DestroyObject_140B2EC20(void* self);
extern "C" void DestroyObject_140B35CB0(void* self);
extern "C" void DestroyObject_140B36710(void* self);
extern "C" void DestroyObject_140D0D0C0(void* self);
extern "C" void DestroyObject_140E012D0(void* self);
extern "C" void CBaseEntityList_DtorImpl(u8* self);
extern "C" void DestroyObject_140B87360(void* self);
extern "C" void DestroyObject_140BBEAE0(void* self);
extern "C" void DestroyObject_140BC21E0(void* self);
extern "C" void DestroyObject_140BD56B0(void* self);
extern "C" void DestroyObject_140F5C120(void* self);

// @decomp va=0x140b2bd10 symbol=SQClosure_ScalarDelete_140B2BD10 status=cleaned name=SQClosure::VectorDeletingDestructor subsys=particles
extern "C" DECOMP_NOINLINE void* SQClosure_ScalarDelete_140B2BD10(void* self, unsigned flags)
{
    DestroyObject_140B2BB70(self);
    if (flags & 1)
        SizedDelete(self, 0x78);
    return self;
}

// @decomp va=0x140b2edf0 symbol=SQNativeClosure_ScalarDelete_140B2EDF0 status=cleaned name=SQNativeClosure::ScalarDeletingDestructor subsys=particles
extern "C" DECOMP_NOINLINE void* SQNativeClosure_ScalarDelete_140B2EDF0(void* self, unsigned flags)
{
    DestroyObject_140B2EC20(self);
    if (flags & 1)
        SizedDelete(self, 0xA0);
    return self;
}

// @decomp va=0x140b35eb0 symbol=SQStructDef_ScalarDelete_140B35EB0 status=cleaned name=SQStructDef::ScalarDeletingDestructor subsys=particles
extern "C" DECOMP_NOINLINE void* SQStructDef_ScalarDelete_140B35EB0(void* self, unsigned flags)
{
    DestroyObject_140B35CB0(self);
    if (flags & 1)
        SizedDelete(self, 0xA0);
    return self;
}

// @decomp va=0x140b36b20 symbol=SQTable_ScalarDelete_140B36B20 status=cleaned name=SQTable::VectorDeletingDestructor subsys=particles
extern "C" DECOMP_NOINLINE void* SQTable_ScalarDelete_140B36B20(void* self, unsigned flags)
{
    DestroyObject_140B36710(self);
    if (flags & 1)
        SizedDelete(self, 0x68);
    return self;
}

// @decomp va=0x140b37ef0 symbol=shared_vfunc_b37ef0_ScalarDelete_140B37EF0 status=cleaned name=shared_vfunc_b37ef0 subsys=particles
extern "C" DECOMP_NOINLINE void* shared_vfunc_b37ef0_ScalarDelete_140B37EF0(void* self, unsigned flags)
{
    DestroyObject_140D0D0C0(self);
    if (flags & 1)
        SizedDelete(self, 0x28);
    return self;
}

// @decomp va=0x140b38be0 symbol=shared_vfunc_b38be0_ScalarDelete_140B38BE0 status=cleaned name=shared_vfunc_b38be0 subsys=particles
extern "C" DECOMP_NOINLINE void* shared_vfunc_b38be0_ScalarDelete_140B38BE0(void* self, unsigned flags)
{
    DestroyObject_140E012D0(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x140b86d50 symbol=CBaseEntityList_ScalarDelete_140B86D50 status=cleaned name=CBaseEntityList::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CBaseEntityList_ScalarDelete_140B86D50(void* self, unsigned flags)
{
    CBaseEntityList_DtorImpl(static_cast<u8*>(self));
    if (flags & 1)
        SizedDelete(self, 0x380058);
    return self;
}

// @decomp va=0x140b87320 symbol=CEnvWindShared_ScalarDelete_140B87320 status=cleaned name=CEnvWindShared::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CEnvWindShared_ScalarDelete_140B87320(void* self, unsigned flags)
{
    DestroyObject_140B87360(self);
    if (flags & 1)
        SizedDelete(self, 0x1C8);
    return self;
}

// @decomp va=0x140bbecb0 symbol=CGameStringPool_ScalarDelete_140BBECB0 status=cleaned name=CGameStringPool::vfunc_10 subsys=particles
extern "C" DECOMP_NOINLINE void* CGameStringPool_ScalarDelete_140BBECB0(void* self, unsigned flags)
{
    DestroyObject_140BBEAE0(self);
    if (flags & 1)
        SizedDelete(self, 0x70);
    return self;
}

// @decomp va=0x140bc2350 symbol=CCopyableUtlVector_ScalarDelete_140BC2350 status=cleaned name=CCopyableUtlVector::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CCopyableUtlVector_ScalarDelete_140BC2350(void* self, unsigned flags)
{
    DestroyObject_140BC21E0(self);
    if (flags & 1)
        SizedDelete(self, 0x28);
    return self;
}

// @decomp va=0x140bd5670 symbol=sub_140bd5670_ScalarDelete_140BD5670 status=cleaned name=sub_140bd5670 subsys=particles
extern "C" DECOMP_NOINLINE void* sub_140bd5670_ScalarDelete_140BD5670(void* self, unsigned flags)
{
    DestroyObject_140BD56B0(self);
    if (flags & 1)
        SizedDelete(self, 0x140);
    return self;
}

// @decomp va=0x140f5c0e0 symbol=dxSpace_ScalarDelete_140F5C0E0 status=cleaned name=dxSpace::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* dxSpace_ScalarDelete_140F5C0E0(void* self, unsigned flags)
{
    DestroyObject_140F5C120(self);
    if (flags & 1)
        SizedDelete(self, 0x2EB0);
    return self;
}

// @decomp va=0x140f6c4b0 symbol=dxSweepSpace_ScalarDelete_140F6C4B0 status=cleaned name=dxSweepSpace::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* dxSweepSpace_ScalarDelete_140F6C4B0(void* self, unsigned flags)
{
    DestroyObject_140F5C120(self);
    if (flags & 1)
        SizedDelete(self, 0x4180);
    return self;
}
