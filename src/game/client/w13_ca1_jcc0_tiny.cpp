#include <xmmintrin.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace ClientEntVfuncsA
{

struct Vector3 { f32 x, y, z; };

struct JobDesc
{
    u64 f00;      // +0x00
    u64 f08;      // +0x08
    u32 f10;      // +0x10
    u32 f14;      // +0x14
    u32 f18;      // +0x18
    u32 f1c;      // +0x1c
    u64 flags;    // +0x20
    u64 f28;      // +0x28
    u8  pad30[0x10];
};

extern "C" void* ClearMem_14119FFD0(void*, s32, u64);
extern "C" u8* g_pSys_14D40B320;
extern "C" u32 JT_AllocateJob_14045CDF0();
extern "C" JobDesc g_jobs_167EE3E00[64];
extern "C" u32 g_nJobHandle_14D41473C;

extern "C" void* AllocBucket_1403DE660(void* pKey, s32 a, s32 b);
extern "C" void BucketKey_14026AA50();
extern "C" void BucketFn_140649D10();
extern "C" u32 g_nBucketOff_1635A7310;
extern "C" volatile long long g_nBucketTotal_1635A7318;

extern "C" void SubUpdate_140620060(void* pThis, void* pArg);
extern "C" u8* g_pVGui_14D40B3C0;
extern "C" s32 g_nVGuiPanel_14171F730;
extern "C" void SubCall1_14089E300(void* pThis, s32 a, bool b);
extern "C" void SubCall2_1407CD800(void* pThis, bool a);
extern "C" void SubCall3_1407CDBA0(void* pThis);
extern "C" void SubBase_14061E720(void* pThis);
extern "C" void SubDestroy_140621D70(void* pThis);
extern "C" u8* g_pMatSys_14D40B378;
extern "C" u8* g_pScheme_1693BCEA8;
extern "C" u8* g_pViewSys_14D415040;
extern "C" f32 g_flt_1415BC670;
extern "C" f32 g_flt_1415BC4B8;
extern "C" void SubLocal_1405D6590(void* pA, void* pB);
extern "C" void* g_pChainHead_14D414758;
extern "C" const char* g_table_141319D50[];
extern "C" u8* g_pGlobals_14171F448;

} // namespace ClientEntVfuncsA

using namespace ClientEntVfuncsA;

// @decomp va=0x1405c0d30 symbol=CHLClient_AllocateRenderJob status=cleaned name=CHLClient::AllocateRenderJob subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_AllocateRenderJob()
{
    u32 idx = JT_AllocateJob_14045CDF0();
    JobDesc& j = g_jobs_167EE3E00[idx];
    j.f00 = 0;
    j.f08 = 0;
    j.f10 = 0;
    j.f14 = 1;
    j.f18 = 0;
    j.f1c = 0;
    j.f28 = 0;
    u32 gen = (u32)(j.flags >> 32) & 0xfffff000u;
    g_nJobHandle_14D41473C = gen | idx | 0x3000u;
}

// @decomp va=0x14061a710 symbol=ClientEnt_UpdateAndGetOrigin status=cleaned name=ClientEnt::UpdateAndGetOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_UpdateAndGetOrigin(u8* pThis, void* pArg, s32* pOutVec, u64* pOutZero)
{
    SubUpdate_140620060(pThis, pArg);
    pOutVec[0] = *(s32*)(pThis + 0x140);
    pOutVec[1] = *(s32*)(pThis + 0x144);
    pOutVec[2] = *(s32*)(pThis + 0x148);
    pOutZero[0] = 0;
    pOutZero[1] = 0;
    return true;
}

// @decomp va=0x1405dd770 symbol=ClientEnt_TeardownAndBase status=cleaned name=ClientEnt::TeardownAndBase subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_TeardownAndBase(u8* pThis)
{
    u8* pEnt = pThis - 0x18;
    SubCall1_14089E300(pEnt, 0, true);
    SubCall2_1407CD800(pEnt, true);
    SubCall3_1407CDBA0(pEnt);
    SubBase_14061E720(pThis);
}

// @decomp va=0x1405ccc90 symbol=ClientModeShared_ReloadScheme status=cleaned name=ClientModeShared::ReloadScheme subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_ReloadScheme(void* pThis)
{
    typedef void* (*FnGet)(void*);
    typedef void (*FnCall)(void*, void*);
    void* pScheme = ((FnGet)(*(void***)g_pScheme_1693BCEA8)[0])(g_pScheme_1693BCEA8);
    ((FnCall)(*(void***)pThis)[0x148 / 8])(pThis, pScheme);
}

// @decomp va=0x1405cda40 symbol=ClientModeShared_Enable status=cleaned name=ClientModeShared::Enable subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_Enable(void* pThis)
{
    typedef void* (*FnGet)(void*);
    typedef void (*FnCall)(void*, void*);
    void* pScheme = ((FnGet)(*(void***)g_pScheme_1693BCEA8)[0])(g_pScheme_1693BCEA8);
    ((FnCall)(*(void***)pThis)[0x30 / 8])(pThis, pScheme);
}

// @decomp va=0x1405dd750 symbol=ClientEnt_ReleaseAndDestroy status=cleaned name=ClientEnt::ReleaseAndDestroy subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_ReleaseAndDestroy(void* pThis)
{
    SubCall1_14089E300(pThis, 0, true);
    SubDestroy_140621D70(pThis);
}

// @decomp va=0x1405f14f0 symbol=ClientEnt_NotifySub18 status=cleaned name=ClientEnt::NotifySub18 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientEnt_NotifySub18(u8* pThis)
{
    typedef void (*Fn)(void*);
    u8* pEnt = pThis - 0x18;
    ((Fn)(*(void***)pEnt)[0xb0 / 8])(pEnt);
    return 0;
}

// @decomp va=0x1405d66e0 symbol=ClientEnt_CallLocalPair status=cleaned name=ClientEnt::CallLocalPair subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_CallLocalPair()
{
    u8 a[16], b[16];
    SubLocal_1405D6590(a, b);
}

// @decomp va=0x1405f9f20 symbol=ClientEnt_SetBitfieldAndValue status=cleaned name=ClientEnt::SetBitfieldAndValue subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_SetBitfieldAndValue(u8* pThis, u8 bVal, s32 nVal)
{
    *(u8*)(pThis + 0x1042) = (*(u8*)(pThis + 0x1042) & 0xef) | (u8)(bVal << 4);
    *(s32*)(pThis + 0x1044) = nVal;
}

// @decomp va=0x1405fb4a0 symbol=C_BoneFollower_ScheduleThink status=cleaned name=C_BoneFollower::ScheduleThink subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BoneFollower_ScheduleThink(u8* pThis)
{
    typedef void (*Fn)(void*, f32);
    u8* pEnt = pThis - 0x20;
    ((Fn)(*(void***)pEnt)[0x3a0 / 8])(pEnt, g_flt_1415BC4B8);
}

// @decomp va=0x1406243e0 symbol=ClientEnt_InvertVf598 status=cleaned name=ClientEnt::InvertVf598 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_InvertVf598(void* pThis)
{
    typedef bool (*Fn)(void*);
    return !((Fn)(*(void***)pThis)[0x598 / 8])(pThis);
}

// @decomp va=0x140625e00 symbol=ClientEnt_PushChainNode status=cleaned name=ClientEnt::PushChainNode subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_PushChainNode(u8* pThis)
{
    *(void**)(pThis + 0x20) = g_pChainHead_14D414758;
    g_pChainHead_14D414758 = pThis;
    return true;
}

// @decomp va=0x140617a80 symbol=ClientEnt_ClearFlagAndResetSub18 status=cleaned name=ClientEnt::ClearFlagAndResetSub18 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_ClearFlagAndResetSub18(u8* pThis)
{
    typedef void (*Fn)(void*);
    void** vtbl = *(void***)(pThis + 0x18);
    *(u8*)(pThis + 0x184) = 0;
    ((Fn)vtbl[0x10 / 8])(pThis + 0x18);
}

// @decomp va=0x14066d650 symbol=ClientEnt_GetTableNameByIndex status=cleaned name=ClientEnt::GetTableNameByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* ClientEnt_GetTableNameByIndex(u8* pThis)
{
    return g_table_141319D50[*(u8*)(pThis + 0x2219)];
}

// @decomp va=0x140618650 symbol=ClientEnt_ClearSub10State status=cleaned name=ClientEnt::ClearSub10State subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_ClearSub10State(u8* pThis)
{
    typedef void (*Fn)(void*, s32);
    u8* pEnt = pThis - 0x10;
    ((Fn)(*(void***)pEnt)[0x6a0 / 8])(pEnt, 0);
}

// @decomp va=0x14067e5f0 symbol=ClientEnt_StampCurTime status=cleaned name=ClientEnt::StampCurTime subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_StampCurTime(u8* pThis)
{
    *(s32*)(pThis + 0x3bf0) = *(s32*)(g_pGlobals_14171F448 + 0x10);
}

// @decomp va=0x140616790 symbol=ClientEnt_SetFlagAndNotify status=cleaned name=ClientEnt::SetFlagAndNotify subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_SetFlagAndNotify(u8* pThis, u8 bVal)
{
    typedef void (*Fn)(void*);
    *(u8*)(pThis + 0x194) = bVal;
    ((Fn)(*(void***)pThis)[0x328 / 8])(pThis);
}
