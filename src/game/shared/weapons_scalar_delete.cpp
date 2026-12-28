// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140716530(void* self);
extern "C" void DestroyObject_140A6CC10(void* self);
extern "C" void DestroyObject_1404C3050(void* self);
extern "C" void DestroyObject_140A817A0(void* self);
extern "C" void DestroyObject_140FBC820(void* self);
extern "C" void DestroyObject_140FEA740(void* self);
extern "C" void DestroyObject_140E012D0(void* self);

// @decomp va=0x1409dc680 symbol=shared_vfunc_9dc680_ScalarDelete_1409DC680 status=cleaned name=shared_vfunc_9dc680 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* shared_vfunc_9dc680_ScalarDelete_1409DC680(void* self, unsigned flags)
{
    DestroyObject_140716530(self);
    if (flags & 1)
        SizedDelete(self, 0xE0);
    return self;
}

// @decomp va=0x140a6c0b0 symbol=CBaseViewport_ScalarDelete_140A6C0B0 status=cleaned name=CBaseViewport::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CBaseViewport_ScalarDelete_140A6C0B0(void* self, unsigned flags)
{
    DestroyObject_140A6CC10(self);
    if (flags & 1)
        SizedDelete(self, 0x380);
    return self;
}

// @decomp va=0x140a6e050 symbol=CIconPanel_ScalarDelete_140A6E050 status=cleaned name=CIconPanel::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CIconPanel_ScalarDelete_140A6E050(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x310);
    return self;
}

// @decomp va=0x140a81760 symbol=dxSpace_Client_ScalarDelete_140A81760 status=cleaned name=dxSpace_Client::ScalarDeletingDestructor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* dxSpace_Client_ScalarDelete_140A81760(void* self, unsigned flags)
{
    DestroyObject_140A817A0(self);
    if (flags & 1)
        SizedDelete(self, 0x2EB0);
    return self;
}

// @decomp va=0x140aa4360 symbol=dxSweepSpace_Client_ScalarDelete_140AA4360 status=cleaned name=dxSweepSpace_Client::VectorDeletingDestructor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* dxSweepSpace_Client_ScalarDelete_140AA4360(void* self, unsigned flags)
{
    DestroyObject_140A817A0(self);
    if (flags & 1)
        SizedDelete(self, 0x4180);
    return self;
}

// @decomp va=0x140fbc7e0 symbol=CTurretList_ScalarDelete_140FBC7E0 status=cleaned name=CTurretList::vfunc_10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CTurretList_ScalarDelete_140FBC7E0(void* self, unsigned flags)
{
    DestroyObject_140FBC820(self);
    if (flags & 1)
        SizedDelete(self, 0x48);
    return self;
}

// @decomp va=0x140fea700 symbol=DroppedWeaponManager_ScalarDelete_140FEA700 status=cleaned name=DroppedWeaponManager::vfunc_10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DroppedWeaponManager_ScalarDelete_140FEA700(void* self, unsigned flags)
{
    DestroyObject_140FEA740(self);
    if (flags & 1)
        SizedDelete(self, 0x78);
    return self;
}

// @decomp va=0x14103e600 symbol=CMilesSoundFilter_ScalarDelete_14103E600 status=cleaned name=CMilesSoundFilter::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CMilesSoundFilter_ScalarDelete_14103E600(void* self, unsigned flags)
{
    DestroyObject_140E012D0(self);
    if (flags & 1)
        SizedDelete(self, 0x50);
    return self;
}
