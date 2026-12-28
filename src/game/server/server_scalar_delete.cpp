// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140C0C840(void* self);
extern "C" void DestroyObject_140C0FFF0(void* self);
extern "C" void DestroyObject_140C11760(void* self);
extern "C" void DestroyObject_140CFD440(void* self);
extern "C" void DestroyObject_140D36840(void* self);
extern "C" void DestroyObject_140D76FA0(void* self);
extern "C" void DestroyObject_140D7F5B0(void* self);
extern "C" void DestroyObject_140E00C20(void* self);
extern "C" void DestroyObject_140E06070(void* self);
extern "C" void DestroyObject_140E09E20(void* self);
extern "C" void DestroyObject_140E28270(void* self);

// @decomp va=0x140c0c900 symbol=CPropData_ScalarDelete_140C0C900 status=cleaned name=CPropData::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPropData_ScalarDelete_140C0C900(void* self, unsigned flags)
{
    DestroyObject_140C0C840(self);
    if (flags & 1)
        SizedDelete(self, 0x50);
    return self;
}

// @decomp va=0x140c0ffb0 symbol=shared_vfunc_c0ffb0_ScalarDelete_140C0FFB0 status=cleaned name=shared_vfunc_c0ffb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* shared_vfunc_c0ffb0_ScalarDelete_140C0FFB0(void* self, unsigned flags)
{
    DestroyObject_140C0FFF0(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x140c121e0 symbol=CSaveRestoreBlockSet_ScalarDelete_140C121E0 status=cleaned name=CSaveRestoreBlockSet::vfunc_12 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CSaveRestoreBlockSet_ScalarDelete_140C121E0(void* self, unsigned flags)
{
    DestroyObject_140C11760(self);
    if (flags & 1)
        SizedDelete(self, 0x70);
    return self;
}

// @decomp va=0x140cfd400 symbol=CModelPrecacheSystem_ScalarDelete_140CFD400 status=cleaned name=CModelPrecacheSystem::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CModelPrecacheSystem_ScalarDelete_140CFD400(void* self, unsigned flags)
{
    DestroyObject_140CFD440(self);
    if (flags & 1)
        SizedDelete(self, 0x48);
    return self;
}

// @decomp va=0x140d36cb0 symbol=CGlobalEntityList_ScalarDelete_140D36CB0 status=cleaned name=CGlobalEntityList::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CGlobalEntityList_ScalarDelete_140D36CB0(void* self, unsigned flags)
{
    DestroyObject_140D36840(self);
    if (flags & 1)
        SizedDelete(self, 0x380088);
    return self;
}

// @decomp va=0x140d77160 symbol=CPhysicsHook_ScalarDelete_140D77160 status=cleaned name=CPhysicsHook::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPhysicsHook_ScalarDelete_140D77160(void* self, unsigned flags)
{
    DestroyObject_140D76FA0(self);
    if (flags & 1)
        SizedDelete(self, 0x70);
    return self;
}

// @decomp va=0x140d7f660 symbol=CTraceFilterAgainstEntityList_ScalarDelete_140D7F660 status=cleaned name=CTraceFilterAgainstEntityList::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTraceFilterAgainstEntityList_ScalarDelete_140D7F660(void* self, unsigned flags)
{
    DestroyObject_140D7F5B0(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}

// @decomp va=0x140e00be0 symbol=CBreakModelsPrecached_ScalarDelete_140E00BE0 status=cleaned name=CBreakModelsPrecached::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CBreakModelsPrecached_ScalarDelete_140E00BE0(void* self, unsigned flags)
{
    DestroyObject_140E00C20(self);
    if (flags & 1)
        SizedDelete(self, 0x48);
    return self;
}

// @decomp va=0x140e06030 symbol=CServerNetworkProperty_ScalarDelete_140E06030 status=cleaned name=CServerNetworkProperty::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerNetworkProperty_ScalarDelete_140E06030(void* self, unsigned flags)
{
    DestroyObject_140E06070(self);
    if (flags & 1)
        SizedDelete(self, 0x28);
    return self;
}

// @decomp va=0x140e0a1f0 symbol=CSoundscapeSystem_ScalarDelete_140E0A1F0 status=cleaned name=CSoundscapeSystem::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CSoundscapeSystem_ScalarDelete_140E0A1F0(void* self, unsigned flags)
{
    DestroyObject_140E09E20(self);
    if (flags & 1)
        SizedDelete(self, 0x70);
    return self;
}

// @decomp va=0x140e28230 symbol=sub_140e28230_ScalarDelete_140E28230 status=cleaned name=sub_140e28230 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* sub_140e28230_ScalarDelete_140E28230(void* self, unsigned flags)
{
    DestroyObject_140E28270(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}
