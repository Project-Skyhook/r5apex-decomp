// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_1404EF9C0(void* self);
extern "C" void DestroyObject_1402D1400(void* self);
extern "C" void DestroyObject_1402D1A50(void* self);
extern "C" void DestroyObject_14030CA70(void* self);
extern "C" void DestroyObject_14030C840(void* self);

// @decomp va=0x1402c5420 symbol=CVmtTextEntry_ScalarDelete_1402C5420 status=cleaned name=CVmtTextEntry::vfunc_37 subsys=network
extern "C" DECOMP_NOINLINE void* CVmtTextEntry_ScalarDelete_1402C5420(void* self, unsigned flags)
{
    DestroyObject_1404EF9C0(self);
    if (flags & 1)
        SizedDelete(self, 0x770);
    return self;
}

// @decomp va=0x1402d14e0 symbol=CClientSnapshotManager_ScalarDelete_1402D14E0 status=cleaned name=CClientSnapshotManager::VectorDeletingDestructor subsys=network
extern "C" DECOMP_NOINLINE void* CClientSnapshotManager_ScalarDelete_1402D14E0(void* self, unsigned flags)
{
    DestroyObject_1402D1400(self);
    if (flags & 1)
        SizedDelete(self, 0x40);
    return self;
}

// @decomp va=0x1402d1a10 symbol=CClientState_ScalarDelete_1402D1A10 status=cleaned name=CClientState::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* CClientState_ScalarDelete_1402D1A10(void* self, unsigned flags)
{
    DestroyObject_1402D1A50(self);
    if (flags & 1)
        SizedDelete(self, 0x34A20);
    return self;
}

// @decomp va=0x14030c620 symbol=CServer_ScalarDelete_14030C620 status=cleaned name=CServer::ScalarDeletingDestructor subsys=network
extern "C" DECOMP_NOINLINE void* CServer_ScalarDelete_14030C620(void* self, unsigned flags)
{
    DestroyObject_14030CA70(self);
    if (flags & 1)
        SizedDelete(self, 0x2DB6600);
    return self;
}

// @decomp va=0x14030ca10 symbol=CClient_ScalarDelete_14030CA10 status=cleaned name=CClient::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* CClient_ScalarDelete_14030CA10(void* self, unsigned flags)
{
    DestroyObject_14030C840(self);
    if (flags & 1)
        SizedDelete(self, 0x4A4C0);
    return self;
}
