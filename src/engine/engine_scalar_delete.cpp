// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_1401E39B0(void* self);
extern "C" void DestroyObject_1401F5F60(void* self);
extern "C" void DestroyObject_140214780(void* self);
extern "C" void DestroyObject_1401FB5B0(void* self);
extern "C" void DestroyObject_140259FE0(void* self);
extern "C" void DestroyObject_14025A550(void* self);
extern "C" void DestroyObject_14025E130(void* self);
extern "C" void DestroyObject_140263650(void* self);
extern "C" void DestroyObject_140263B00(void* self);
extern "C" void DestroyObject_140268390(void* self);
extern "C" void DestroyObject_14049E930(void* self);
extern "C" void DestroyObject_1404C3050(void* self);
extern "C" void DestroyObject_140282200(void* self);
extern "C" void DestroyObject_1405079E0(void* self);
extern "C" void DestroyObject_1404A4CD0(void* self);
extern "C" void DestroyObject_1402ABAA0(void* self);
extern "C" void DestroyObject_1402B0200(void* self);
extern "C" void DestroyObject_1401B34D0(void* self);
extern "C" void DestroyObject_140463630(void* self);
extern "C" void DestroyObject_14046FBF0(void* self);
extern "C" void DestroyObject_14047C010(void* self);

// @decomp va=0x1401e5700 symbol=CMDLCache_ScalarDelete_1401E5700 status=cleaned name=CMDLCache::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_ScalarDelete_1401E5700(void* self, unsigned flags)
{
    DestroyObject_1401E39B0(self);
    if (flags & 1)
        SizedDelete(self, 0xE0);
    return self;
}

// @decomp va=0x1401f72d0 symbol=CDataCache_ScalarDelete_1401F72D0 status=cleaned name=CDataCache::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDataCache_ScalarDelete_1401F72D0(void* self, unsigned flags)
{
    DestroyObject_1401F5F60(self);
    if (flags & 1)
        SizedDelete(self, 0x110);
    return self;
}

// @decomp va=0x140214740 symbol=CSendTablePrecalc_ScalarDelete_140214740 status=cleaned name=CSendTablePrecalc::VectorDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CSendTablePrecalc_ScalarDelete_140214740(void* self, unsigned flags)
{
    DestroyObject_140214780(self);
    if (flags & 1)
        SizedDelete(self, 0x4070);
    return self;
}

// @decomp va=0x14021dbe0 symbol=CEngineRecipientFilter_ScalarDelete_14021DBE0 status=cleaned name=CEngineRecipientFilter::VectorDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineRecipientFilter_ScalarDelete_14021DBE0(void* self, unsigned flags)
{
    DestroyObject_1401FB5B0(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}

// @decomp va=0x140259fa0 symbol=CTriggerMoved_ScalarDelete_140259FA0 status=cleaned name=CTriggerMoved::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CTriggerMoved_ScalarDelete_140259FA0(void* self, unsigned flags)
{
    DestroyObject_140259FE0(self);
    if (flags & 1)
        SizedDelete(self, 0x90);
    return self;
}

// @decomp va=0x14025a510 symbol=CTriggerMoved_ClientSide_ScalarDelete_14025A510 status=cleaned name=CTriggerMoved_ClientSide::VectorDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CTriggerMoved_ClientSide_ScalarDelete_14025A510(void* self, unsigned flags)
{
    DestroyObject_14025A550(self);
    if (flags & 1)
        SizedDelete(self, 0x48);
    return self;
}

// @decomp va=0x14025e0f0 symbol=CNetworkStringTableContainer_ScalarDelete_14025E0F0 status=cleaned name=CNetworkStringTableContainer::VectorDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CNetworkStringTableContainer_ScalarDelete_14025E0F0(void* self, unsigned flags)
{
    DestroyObject_14025E130(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x140263610 symbol=NetDataBlockSender_ScalarDelete_140263610 status=cleaned name=NetDataBlockSender::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* NetDataBlockSender_ScalarDelete_140263610(void* self, unsigned flags)
{
    DestroyObject_140263650(self);
    if (flags & 1)
        SizedDelete(self, 0x1C40);
    return self;
}

// @decomp va=0x140263ac0 symbol=NetDataBlockReceiver_ScalarDelete_140263AC0 status=cleaned name=NetDataBlockReceiver::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* NetDataBlockReceiver_ScalarDelete_140263AC0(void* self, unsigned flags)
{
    DestroyObject_140263B00(self);
    if (flags & 1)
        SizedDelete(self, 0x338);
    return self;
}

// @decomp va=0x140268350 symbol=CQueuedPacketSender_ScalarDelete_140268350 status=cleaned name=CQueuedPacketSender::ScalarDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CQueuedPacketSender_ScalarDelete_140268350(void* self, unsigned flags)
{
    DestroyObject_140268390(self);
    if (flags & 1)
        SizedDelete(self, 0x108);
    return self;
}

// @decomp va=0x140281f10 symbol=CTransitionEffectPanel_ScalarDelete_140281F10 status=cleaned name=CTransitionEffectPanel::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CTransitionEffectPanel_ScalarDelete_140281F10(void* self, unsigned flags)
{
    DestroyObject_14049E930(self);
    if (flags & 1)
        SizedDelete(self, 0x2D0);
    return self;
}

// @decomp va=0x140281f50 symbol=shared_vfunc_281f50_ScalarDelete_140281F50 status=cleaned name=shared_vfunc_281f50 subsys=engine_core
extern "C" DECOMP_NOINLINE void* shared_vfunc_281f50_ScalarDelete_140281F50(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x278);
    return self;
}

// @decomp va=0x1402821c0 symbol=CEngineVGui_ScalarDelete_1402821C0 status=cleaned name=CEngineVGui::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineVGui_ScalarDelete_1402821C0(void* self, unsigned flags)
{
    DestroyObject_140282200(self);
    if (flags & 1)
        SizedDelete(self, 0x110);
    return self;
}

// @decomp va=0x140286bb0 symbol=CVGuiTree_ScalarDelete_140286BB0 status=cleaned name=CVGuiTree::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CVGuiTree_ScalarDelete_140286BB0(void* self, unsigned flags)
{
    DestroyObject_1405079E0(self);
    if (flags & 1)
        SizedDelete(self, 0x320);
    return self;
}

// @decomp va=0x140288170 symbol=CDrawTreeFrame_ScalarDelete_140288170 status=cleaned name=CDrawTreeFrame::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDrawTreeFrame_ScalarDelete_140288170(void* self, unsigned flags)
{
    DestroyObject_1404A4CD0(self);
    if (flags & 1)
        SizedDelete(self, 0x418);
    return self;
}

// @decomp va=0x1402abc20 symbol=CAvi_ScalarDelete_1402ABC20 status=cleaned name=CAvi::ScalarDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CAvi_ScalarDelete_1402ABC20(void* self, unsigned flags)
{
    DestroyObject_1402ABAA0(self);
    if (flags & 1)
        SizedDelete(self, 0x70);
    return self;
}

// @decomp va=0x1402b0870 symbol=CBik_ScalarDelete_1402B0870 status=cleaned name=CBik::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBik_ScalarDelete_1402B0870(void* self, unsigned flags)
{
    DestroyObject_1402B0200(self);
    if (flags & 1)
        SizedDelete(self, 0x4DF0);
    return self;
}

// @decomp va=0x14044d270 symbol=CSourceAppSystemGroup_ScalarDelete_14044D270 status=cleaned name=CSourceAppSystemGroup::ScalarDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CSourceAppSystemGroup_ScalarDelete_14044D270(void* self, unsigned flags)
{
    DestroyObject_1401B34D0(self);
    if (flags & 1)
        SizedDelete(self, 0x1B8);
    return self;
}

// @decomp va=0x140462ca0 symbol=CThread_ScalarDelete_140462CA0 status=cleaned name=CThread::ScalarDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CThread_ScalarDelete_140462CA0(void* self, unsigned flags)
{
    DestroyObject_140463630(self);
    if (flags & 1)
        SizedDelete(self, 0x98);
    return self;
}

// @decomp va=0x14046fb10 symbol=CEmptyConVar_ScalarDelete_14046FB10 status=cleaned name=CEmptyConVar::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEmptyConVar_ScalarDelete_14046FB10(void* self, unsigned flags)
{
    DestroyObject_14046FBF0(self);
    if (flags & 1)
        SizedDelete(self, 0xA0);
    return self;
}

// @decomp va=0x14047bfd0 symbol=CCountedStringPool_ScalarDelete_14047BFD0 status=cleaned name=CCountedStringPool::VectorDeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* CCountedStringPool_ScalarDelete_14047BFD0(void* self, unsigned flags)
{
    DestroyObject_14047C010(self);
    if (flags & 1)
        SizedDelete(self, 0x50);
    return self;
}
