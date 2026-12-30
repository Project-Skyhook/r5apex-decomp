// Client entity virtual methods, pixel visibility init, and EHANDLE resolution.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// ===========================================================================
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

namespace ClientEntVfuncsA
{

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
} // namespace ClientEntVfuncsA

// ===========================================================================
namespace ClientEntVfuncsB
{

struct Vector3 { f32 x, y, z; };

struct IMemAlloc
{
    virtual void* v0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
};

struct EventDesc
{
    u64 a;     // +0x00
    u32 b;     // +0x08
    u32 flags; // +0x0c
};

extern "C" void* SubGetMsg_140487680(void* pObj, void* pArg, const char* pszName);
extern "C" s32 g_nHudPanel_14171F730;
extern "C" u8* g_pVGui_14D40B3C0;

extern "C" s32 g_nEventState_1655B9644;
extern "C" s32 g_nEventEntIdx_1655B9660;
extern "C" void CSOM_AddEventToQueue_14095B480(const char* pszName);
extern "C" void EventCommit_140956660(s32 nType);

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void* ClearMem_14119FFD0(void*, s32, u64);

extern "C" u8* GetTarget_14067B060(void* pThis);
extern "C" Vector3 g_defaultVec_167215060;

extern "C" void BasePostDataUpdate_14061E8E0(void* pThis);
extern "C" u8* g_pViewSystem_14D415040;
extern "C" u8* g_pGlobals_14171F448;
extern "C" f64 g_dbl_1415BB8D8;
extern "C" void BaseEntThink_14061DF10(void* pThis, s32 nUpdateType);

extern "C" bool CheckState_1405F5580(void* pThis);

extern "C" void* g_pEventFlag1_1417202A8;
extern "C" void* g_pEventFlag2_1417202E8;
extern "C" void* g_pEventFlag3_141720308;
extern "C" u8* g_pEventMgr_14D4151F0;
extern "C" void FireEvent_141055BF0(void* pMgr, void* pFlag, EventDesc* pDesc, s32 nCount, void* a, void* b);

extern "C" void PlayerThinkBase_140623050(void* pThis);
extern "C" s32 TransformAngles_14042E410(void* pOut, const void* pMat);

extern "C" u8 g_entTable_16434FF20[];
extern "C" volatile long g_nDirtyCount_16447ABE8;

extern "C" u8* g_pParticleMgr_14D4E6D68;
extern "C" f32 g_flt_1415BC25C;

extern "C" u8* GetMoveParent_1407D8850(void* pEnt);
extern "C" void ParticleStop_140735830(void* pSystem);
extern "C" void BaseEntRelease_140617DC0(void* pThis);

extern "C" void* g_pActiveViewport_1693EF490;
extern "C" void* g_pLastViewport_1693EF480;

extern "C" s32 g_nStackCount_1647B5698;
extern "C" void** g_pStackData_1647B5680;
extern "C" u8* g_pViewportSub_1693BCEB0;

} // namespace ClientEntVfuncsB

namespace ClientEntVfuncsB
{

// @decomp va=0x1405cd950 symbol=ClientModeShared_LevelInit status=cleaned name=ClientModeShared::LevelInit subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_LevelInit(u8* pThis)
{
    typedef void* (*FnGetVP)(void*);
    typedef void* (*FnGetObj)(void*);
    typedef s32 (*FnGetCtx)(void*);
    *(s32*)(pThis + 0x18) = -1;
    void* pVP = *(void**)(pThis + 0x10);
    void* pObj = ((FnGetVP)(*(void***)pVP)[0x898 / 8])(pVP);
    void* pArg = ((FnGetObj)(*(void***)pObj)[0x170 / 8])(pObj);
    SubGetMsg_140487680(pObj, pArg, "LevelInit");
    if (g_nHudPanel_14171F730 == -1)
        g_nHudPanel_14171F730 = ((FnGetCtx)(*(void***)g_pVGui_14D40B3C0)[0xd0 / 8])(g_pVGui_14D40B3C0);
}

// @decomp va=0x14061e330 symbol=ClientMem_AllocZeroed status=cleaned name=ClientMem::AllocZeroed subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientMem_AllocZeroed(u64 nSize)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    void* p = g_pMemAlloc_14D40B538->Alloc(nSize);
    ClearMem_14119FFD0(p, 0, nSize);
    return p;
}

// @decomp va=0x140630070 symbol=C_DynamicLight_PostDataUpdate status=cleaned name=C_DynamicLight::PostDataUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void C_DynamicLight_PostDataUpdate(u8* pThis, s32 nUpdateType)
{
    typedef void (*FnSetNext)(void*, f32);
    if (nUpdateType == 1)
    {
        u8* pEnt = pThis - 0x18;
        f32 next = (f32)((f64)*(f32*)(g_pGlobals_14171F448 + 0x10) + g_dbl_1415BB8D8);
        ((FnSetNext)(*(void***)pEnt)[0x3a0 / 8])(pEnt, next);
    }
    BaseEntThink_14061DF10(pThis, nUpdateType);
}

// @decomp va=0x1405c5f40 symbol=CClientEntityList_GetClientNetworkableFromHandle status=cleaned name=CClientEntityList::GetClientNetworkableFromHandle subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientEntityList_GetClientNetworkableFromHandle(void* pThis, const u32* pHandle)
{
    typedef void* (*FnLookup)(void*, const u32*);
    typedef void* (*FnGet)(void*);
    u32 h = *pHandle;
    void* pEnt = ((FnLookup)(*(void***)pThis)[0x18 / 8])(pThis, &h);
    if (pEnt)
        return ((FnGet)(*(void***)pEnt)[0x18 / 8])(pEnt);
    return nullptr;
}

// @decomp va=0x1405c5f70 symbol=CClientEntityList_GetClientEntityFromHandle status=cleaned name=CClientEntityList::GetClientEntityFromHandle subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientEntityList_GetClientEntityFromHandle(void* pThis, const u32* pHandle)
{
    typedef void* (*FnLookup)(void*, const u32*);
    typedef void* (*FnGet)(void*);
    u32 h = *pHandle;
    void* pEnt = ((FnLookup)(*(void***)pThis)[0x18 / 8])(pThis, &h);
    if (pEnt)
        return ((FnGet)(*(void***)pEnt)[0x28 / 8])(pEnt);
    return nullptr;
}

// @decomp va=0x1405c6560 symbol=ClientEnt_ComputeScaledValue status=cleaned name=ClientEnt::ComputeScaledValue subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_ComputeScaledValue(u8* pThis)
{
    f32 bias = *(u8*)(pThis + 0x21) ? g_flt_1415BC25C : 0.0f;
    f32 val = (*(f32*)(pThis + 0x14) * *(f32*)(pThis + 0x10)) * (f32)*(s32*)(pThis + 0x18);
    *(f32*)(pThis + 0x1c) = val + bias;
}

// @decomp va=0x1406433e0 symbol=C_ParticleSystem_StopAndRelease status=cleaned name=C_ParticleSystem::StopAndRelease subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystem_StopAndRelease(u8* pThis)
{
    void* pSys = *(void**)(pThis + 0xab8);
    if (pSys)
        ParticleStop_140735830(pSys);
    BaseEntRelease_140617DC0(pThis);
}

// @decomp va=0x1405c30f0 symbol=CHLClient_GetTopStackEntry status=cleaned name=CHLClient::GetTopStackEntry subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHLClient_GetTopStackEntry()
{
    if (g_nStackCount_1647B5698 <= 0)
        return nullptr;
    return g_pStackData_1647B5680[g_nStackCount_1647B5698 - 1];
}

// @decomp va=0x1405c0f10 symbol=FullscreenViewport_GetSubViewport status=cleaned name=FullscreenViewport::GetSubViewport subsys=client_entities
extern "C" DECOMP_NOINLINE void* FullscreenViewport_GetSubViewport()
{
    typedef void* (*Fn)(void*);
    if (!g_pViewportSub_1693BCEB0)
        return nullptr;
    return ((Fn)(*(void***)g_pViewportSub_1693BCEB0)[0])(g_pViewportSub_1693BCEB0);
}
} // namespace ClientEntVfuncsB

// ===========================================================================
namespace ClientEntVfuncsC
{

extern "C" void* g_pVGui_14D40B3C0;
extern "C" s32 g_nVGuiPanel_14171F730;
extern "C" void Helper_140782370(void* pThis);
extern "C" void Warn_1408DDB70(const char* fmt, ...);

} // namespace ClientEntVfuncsC

namespace ClientEntVfuncsC
{

// @decomp va=0x1405cdeb0 symbol=ClientModeShared_ActivateInGameVGuiContext status=cleaned name=ClientModeShared::ActivateInGameVGuiContext subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_ActivateInGameVGuiContext(void* pThis, void* pPanel)
{
    typedef void* (*Fn0)(void*);
    typedef void (*FnE0)(void*, s32, void*);
    typedef void (*FnE8)(void*, s32);
    void* pVGui = g_pVGui_14D40B3C0;
    void** vtbl = *(void***)pVGui;
    void* pVal = ((Fn0)(*(void***)pPanel)[0])(pPanel);
    ((FnE0)vtbl[0xe0 / 8])(pVGui, g_nVGuiPanel_14171F730, pVal);
    ((FnE8)(*(void***)g_pVGui_14D40B3C0)[0xe8 / 8])(g_pVGui_14D40B3C0, g_nVGuiPanel_14171F730);
}

// @decomp va=0x140623180 symbol=ClientEnt_GetOriginOrVf40 status=cleaned name=ClientEnt::GetOriginOrVf40 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEnt_GetOriginOrVf40(u8* pThis)
{
    if (pThis[0x506])
        return pThis + 0x3bc;
    typedef void* (*Fn)(void*);
    return ((Fn)(*(void***)pThis)[0x40 / 8])(pThis);
}

// @decomp va=0x140623a10 symbol=ClientEnt_ClearDirtyAndUpdate status=cleaned name=ClientEnt::ClearDirtyAndUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_ClearDirtyAndUpdate(u8* pThis)
{
    pThis[0x98d] = 0;
    if (!pThis[0x98c])
        Helper_140782370(pThis);
}

// @decomp va=0x140619c70 symbol=ClientEnt_HasFlag31C status=cleaned name=ClientEnt::HasFlag31C subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_HasFlag31C(u8* pThis, u32 nFlag)
{
    if (nFlag > 0x20000u)
        Warn_1408DDB70("Invalid flag with value %i passed in", nFlag);
    return (*(u32*)(pThis + 0x31c) & nFlag) != 0;
}
} // namespace ClientEntVfuncsC

// ===========================================================================
namespace ClientEntFlags
{

extern "C" void SubCall_1405F9AB0(void* pThis);
extern "C" void Warn_1408DDB70(const char* fmt, ...);

} // namespace ClientEntFlags

namespace ClientEntFlags
{

// @decomp va=0x140611970 symbol=ClientEnt_CheckFlagBits18C_190 status=cleaned name=ClientEnt::CheckFlagBits18C_190 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_CheckFlagBits18C_190(u8* pThis)
{
    if ((pThis[0x18c] & 1) == 0 && (pThis[0x190] & 1) != 0)
        return true;
    return false;
}

// @decomp va=0x1405f8560 symbol=ClientEnt_UpdateActiveHandleF2C status=cleaned name=ClientEnt::UpdateActiveHandleF2C subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_UpdateActiveHandleF2C(u8* pThis)
{
    if (pThis[0xff0] && *(s32*)(pThis + 0xf2c) != -1)
        SubCall_1405F9AB0(pThis);
}

// @decomp va=0x140619bf0 symbol=ClientEnt_SetFlag31C status=cleaned name=ClientEnt::SetFlag31C subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_SetFlag31C(u8* pThis, u32 nFlag, bool bSet)
{
    if (nFlag > 0x20000u)
        Warn_1408DDB70("Invalid flag with value %i passed in", nFlag);
    if (bSet)
        *(u32*)(pThis + 0x31c) |= nFlag;
    else
        *(u32*)(pThis + 0x31c) &= ~nFlag;
}
} // namespace ClientEntFlags

// ===========================================================================
namespace PixelVisLevelInit
{

struct Vector3 { f32 x, y, z; };
struct Matrix3x4 { f32 m[3][4]; };

struct __declspec(align(16)) StaticObj_164323250
{
    void* vtbl;           // +0x000
    s32   f008;           // +0x008
    u32   pad00c;         // +0x00c
    __m128i z010[8];      // +0x010..+0x08f
    u64   z090;           // +0x090
    u8    pad098[0x20];   // +0x098..+0x0b7
    u64   z0b8;           // +0x0b8
    __m128i z0c0[18];     // +0x0c0..+0x1df
    u64   z1e0;           // +0x1e0
    s32   f1e8;           // +0x1e8
    u32   f1ec;           // +0x1ec
    u32   f1f0;           // +0x1f0
    u32   pad1f4;         // +0x1f4
    u64   z1f8;           // +0x1f8
    u8    pad200[0x80];   // +0x200..+0x27f
    s32   f280;           // +0x280
    u32   z284;           // +0x284
    u32   z288;           // +0x288
    u32   z28c;           // +0x28c
    u8    z290;           // +0x290
};

struct IEnvWindSub { virtual void Reset(s32 nSeed) = 0; };

struct PixelVisNode
{
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
};

struct PixelVisList
{
    PixelVisNode* m_pMem;
};

struct ConVarRef
{
    void* vtbl;
    u8    pad[0x40];
    ConVarRef* m_pParent;
};

struct ConVarPair
{
    ConVarRef* a;
    ConVarRef* b;
};

struct ViewRenderSystem
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

struct IEngineVGui
{
    u8 pad[0x80];
};

extern "C" void* vtbl_1413CAE20;
extern "C" StaticObj_164323250 g_obj_164323250;
extern "C" void* vtbl_1413CD498;
extern "C" void* vtbl_1413DB5A0;
extern "C" void* vtbl_1413DB010;
extern "C" void* vtbl_1413CA780;
extern "C" void* vtbl_1413EA460;
extern "C" void* vtbl_1413CE760;
extern "C" void* vtbl_1413DEB18;
extern "C" void* vtbl_1413DE008;
extern "C" void* vtbl_1413CE710;
extern "C" void* vtbl_1413CB078;
extern "C" void* vtbl_1413E3330;

extern "C" f32 g_flt_1415BC144; // 65536.0f or period
extern "C" f32 g_flt_1415BB59C; // 0.5f
extern "C" f32 g_flt_1415BB344; // DEG2RAD
extern "C" void BaseEntCtor_1406161B0(void* pThis);
extern "C" void BaseEntSubCtor_14062B7E0(void* pThis);
extern "C" f32 FloatFloor_141201848(f32 x);
extern "C" f32 FloatTan_1412042B0(f32 x);
extern "C" void EnvWindBase_14061DF10(void* pThis, s32 nUpdateType);
extern "C" void AngleMatrix_14042CFC0(const Vector3* pAngles, Matrix3x4* pOut);

extern "C" u8* g_pVisCfg_141F116A8;
extern "C" u8 g_bVisEnabled_1422B7E86;
extern "C" PixelVisList g_visListA_1422B7E38;
extern "C" PixelVisList g_visListB_1422B7DD8;
extern "C" u16 g_visHeadA_1422B7E80;
extern "C" u16 g_visHeadB_1422B7E82;
extern "C" u16 g_visHeadC_1422B7E84;
extern "C" u16 AllocVisNodeA_1406B7AE0(PixelVisList* pList, u16 nParent);
extern "C" u16 AllocVisNodeB_1406B7920(PixelVisList* pList, u16 nParent);
extern "C" void* (*g_pfnGetList_14C1DF318)(void* pFn, s32 a, s32 b);
extern "C" void (*g_pfnFinish_14C1DF328)(s32 a);
extern "C" void CallbackKey_14026AA50();
extern "C" void CallbackTarget_140649D20();

extern "C" void ConVarRefInit_140925080(ConVarPair* pOut, const char* pszName);
extern "C" void** g_pRenderSingleton_141809668;
extern "C" s32 g_nCVarIdx_14D4DCF8C;
extern "C" u8* g_pCVarA_1418843F8;
extern "C" u8* g_pCVarB_141884538;
extern "C" u8* g_pViewSystem_14D415040;
extern "C" u8* g_pEngineClient_14D40B3B0;
extern "C" f32 C_Player_GetFOV_140861560(void* pPlayer);
extern "C" u8* g_pModelInfo_14D413E20;

} // namespace PixelVisLevelInit

namespace PixelVisLevelInit
{

// @decomp va=0x14064a430 symbol=CPixelVisibilitySystem_LevelInitPreEntity status=cleaned name=CPixelVisibilitySystem::LevelInitPreEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void CPixelVisibilitySystem_LevelInitPreEntity()
{
    g_bVisEnabled_1422B7E86 = (*(s32*)(g_pVisCfg_141F116A8 + 0x6c) != 0);
    u16 hA = AllocVisNodeA_1406B7AE0(&g_visListA_1422B7E38, 0xffff);
    g_visListA_1422B7E38.m_pMem[hA].b = 0xffff;
    g_visListA_1422B7E38.m_pMem[hA].a = 0xffff;
    g_visListA_1422B7E38.m_pMem[hA].c = 0;
    g_visHeadA_1422B7E80 = hA;

    u16 hB = AllocVisNodeB_1406B7920(&g_visListB_1422B7DD8, 0xffff);
    g_visListB_1422B7DD8.m_pMem[hB].b = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hB].a = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hB].c = 0;
    g_visHeadB_1422B7E82 = hB;

    u16 hC = AllocVisNodeB_1406B7920(&g_visListB_1422B7DD8, 0xffff);
    g_visListB_1422B7DD8.m_pMem[hC].b = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hC].a = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hC].c = 0;
    g_visHeadC_1422B7E84 = hC;

    u8* pList = (u8*)g_pfnGetList_14C1DF318((void*)&CallbackKey_14026AA50, 8, 7);
    u32 idx = *(u32*)(pList + 0x10);
    *(void**)(*(u8**)(pList + 8) + idx) = (void*)&CallbackTarget_140649D20;
    g_pfnFinish_14C1DF328(8);
}
} // namespace PixelVisLevelInit

// ===========================================================================
// Client entity handle lookup and helper routines.

namespace
{

struct CEntInfoW7
{
    void* m_pEntity;
    u32   m_SerialNumber;
    s32   m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CBaseHandleW7
{
    u32 m_Index;
};

extern CEntInfoW7 g_EntityListW7[];

inline void* ResolveHandle(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

inline void* ResolveHandleCheck(u32 idx)
{
    CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(idx)];
    if (info->m_SerialNumber == (idx >> 16))
        return info->m_pEntity;
    return nullptr;
}

#define RESOLVE_DOUBLE(h, var) \
    (ResolveHandle(h) != nullptr) ? (var = ResolveHandleCheck(h), true) : false

struct CPredictionW7
{
    u8  pad0[0x8];
    s32 m_nNonWorldTimeEntityCount;
    u8  pad_c[0x4];
    u32 m_NonWorldTimeEntities[0x2b][2];
};

struct CBaseEntityRef
{
    void** vftable;
    u8  pad_8[0x30];
    s32 m_iEntIndex;
    u8  pad_3c[0x7c0];
    u8  m_bFlag7fc;
    u8  pad_7fd[0x231];
    u8  m_bFlagA2e;
    u8  pad_a2f[0x8cf];
    u32 m_hEntity1300;
    u32 m_hEntity1304;
    u8  pad_1308[0x798];
    float m_flVal1aa0;
    u8  pad_1aa4[0x440];
    float m_flMin1ee4;
    u8  pad_1ee8[0x4];
    float m_flMax1eec;
    u8  pad_1ef0[0x330];
    void* m_pData2220;
    u8  pad_2228[0x610];
    const char* m_pszName2838;
};

struct CEntityWith2c7c
{
    u8  pad0[0x1720];
    u32 m_hTarget1720;
    u8  pad_1724[0xb1c];
    float* m_pFloats2240;
    u8  pad_2248[0xa34];
    u8  m_bFlag2c7c;
    u8  pad_2c7d[0x7];
    u32 m_hEntity2c84;
    u8  pad_2c88[0x8];
    s32 m_nCount2c90;
};

struct CEntityWith2854
{
    u8  pad0[0x2854];
    u32 m_hChild2854;
};

struct CPlayerW7
{
    u8  pad0[0xa2e];
    u8  m_bFlagA2e;
    u8  pad_a2f[0xcc5];
    u32 m_hEntity16f4;
    u8  pad_16f8[0x1354];
    s32 m_nMode2a4c;
    u8  pad_2a50[0x6e8];
    u32 m_hOther3138;
};

struct CEntityPairHandle
{
    u8  pad0[0x2860];
    u32 m_hFirst;
    u8  pad_2864[0x8];
    u8  m_bFirst;
    u8  pad_286d[0x2b];
    u32 m_hSecond;
    u8  pad_289c[0xc];
    u8  m_bSecond;
};

struct CEntityWith2998
{
    u8  pad0[0x2998];
    u32 m_hTarget;
    u8  pad_299c[0xc];
    s32 m_nState;
};

struct CStatusEffectPluginW7
{
    u8  pad0[0x424];
    u32 m_hOwner;
};

struct CBaseViewModelW7
{
    u8  pad0[0x4c34];
    u32 m_hOwner;
};

struct CEntityWith124
{
    u8  pad0[0x124];
    u32 m_hTarget;
};

struct CEntityWith3140
{
    u8  pad0[0x2800];
    u8  m_bEnabled;
    u8  pad_2801[0x93f];
    u32 m_hOuter;
};

struct CAmbientGenericW7
{
    u8  pad0[0x38c];
    u8  m_bFlag38c;
    u8  pad_38d[0x3];
    s32 m_nValue390;
    u8  pad_394[0x694];
    u32 m_hSoundEnt;
};

struct CBoneFollowerW7
{
    u8  pad0[0x424];
    u32 m_hOwner;
};

struct CEntityWith2898
{
    u8  pad0[0x3e8];
    s32 m_nField3e8;
    u8  pad_3ec[0x24ac];
    u32 m_hTarget;
    u8  pad_289c[0x2c];
    s32 m_nCount28c8;
};

struct CEntityWith43c
{
    u8  pad0[0x43c];
    u32 m_hTarget;
    u8  pad_440[0x5f4];
    u32 m_nFlags;
};

struct CEntityWith1444
{
    u8  pad0[0x1444];
    s32 m_nMode;
    u8  pad_1448[0x50];
    u32 m_hMode4;
    u8  pad_149c[0x10];
    u32 m_hDefault;
};

struct CEntityWith1788
{
    u8  pad0[0x1788];
    u32 m_hTarget;
};

struct CPlayerListItemW7
{
    u8  pad0[0x6c4];
    u32 m_hPlayer;
    u8  pad_6c8[0x1];
    u8  m_bDisabled;
};

struct CEntityWithA08
{
    void** vftable;
    u8  pad_8[0xa00];
    u32 m_hSlots[8];
};

struct CWeaponArrayHolder
{
    u8  pad0[0x44];
    u32 m_hWeapons[3];
};

struct CHashMapW7
{
    u8  pad0[0x8];
    void* m_pBuckets;
};

extern void WarnInvalidHandle_W7(const char* fmt, ...);
extern void CleanupChild_W7(void* pChild);
extern void* GetActiveWeapon_W7(void* pPlayer);
extern s32 FindHashKey_W7(void* pMap, const void* pKey);
extern void* GetSubObj_W7(void* pEnt);
extern void NotifyStatusEffect_W7(void* pEnt);
extern void UpdateStatusEffect_W7(void* pEnt, bool bFlag, s32 nZero);
extern void PreUpdateVM_W7(void* pVM);
extern void* LookupByIndex_W7(s32 idx);
extern void PostUpdateBone_W7(void* pObj, s32 nArg);
extern void InitBoneFollower_W7(void* pObj);
extern void SetBoneOwner_W7(void* pObj, void* pOwner);
extern s32 GetState_W7(void* pObj, s32 arg);
extern float GetBlendFrac_W7(void* pEnt);
extern void PostThink_W7(void* pObj);
extern void MarkEntityDirty_W7(const u32* pHandle, s32 flags);
extern u8 GetRoleByte_W7(void* pPlayer);
extern const char* GetModeName_W7(void* pObj);
extern void OnListItemSelect_W7(s32 entIdxMinusOne);
extern void OnListItemDefault_W7();

extern u32 g_hLocalPlayerW7;
extern void* g_pTableW7;
extern const char g_szEmptyW7[];
extern u32 g_nGlobalOffW7;
extern s32 g_nModeFlagW7;
extern void** g_pUIManagerW7;

} // namespace

// @decomp va=0x14071b650 symbol=CPrediction_IsNonWorldTimeEntity status=cleaned name=CPrediction::IsNonWorldTimeEntity subsys=client_entities
extern "C" bool CPrediction_IsNonWorldTimeEntity(CPredictionW7* pThis, s32 entIndex)
{
    s64 count = pThis->m_nNonWorldTimeEntityCount;
    if (count > 0)
    {
        for (s64 i = 0; i < count; ++i)
        {
            CBaseEntityRef* ent = static_cast<CBaseEntityRef*>(ResolveHandle(pThis->m_NonWorldTimeEntities[i][0]));
            if (ent && ent->m_iEntIndex == entIndex)
                return true;
        }
    }
    return false;
}

// @decomp va=0x1408686f0 symbol=CEntity_GetTarget2c84 status=cleaned name=CEntity_GetTarget2c84 subsys=client_entities
extern "C" void* CEntity_GetTarget2c84(CEntityWith2c7c* pThis)
{
    if (!pThis->m_bFlag2c7c && pThis->m_nCount2c90 <= 0)
    {
        WarnInvalidHandle_W7("CPlayer::PlayerMelee_GetAttackHitEntity: Called while not in a melee attack");
        return nullptr;
    }
    return ResolveHandle(pThis->m_hEntity2c84);
}

// @decomp va=0x140681590 symbol=CEntity_ClearChild2854 status=cleaned name=CEntity_ClearChild2854 subsys=client_entities
extern "C" void CEntity_ClearChild2854(CEntityWith2854* pThis)
{
    if (ResolveHandle(pThis->m_hChild2854))
    {
        CleanupChild_W7(ResolveHandleCheck(pThis->m_hChild2854));
        pThis->m_hChild2854 = 0xffffffffu;
    }
}

// @decomp va=0x140869e40 symbol=CEntity_CheckTarget2998State status=cleaned name=CEntity_CheckTarget2998State subsys=client_entities
extern "C" bool CEntity_CheckTarget2998State(CEntityWith2998* pThis)
{
    void* ent = ResolveHandle(pThis->m_hTarget);
    if (ent && GetSubObj_W7(ent))
        return pThis->m_nState == 2;
    return false;
}

// @decomp va=0x140627640 symbol=CBaseViewModel_DispatchOwner328 status=cleaned name=C_BaseViewModel::vfunc_101 subsys=client_entities
extern "C" void CBaseViewModel_DispatchOwner328(CBaseViewModelW7* pThis)
{
    PreUpdateVM_W7(pThis);
    if (ResolveHandle(pThis->m_hOwner))
    {
        void* owner = ResolveHandleCheck(pThis->m_hOwner);
        void** vt = *reinterpret_cast<void***>(owner);
        reinterpret_cast<void(*)(void*)>(vt[0x328 / 8])(owner);
    }
}

// @decomp va=0x1405e2c30 symbol=CAmbientGeneric_GetSoundParam status=cleaned name=C_AmbientGeneric::vfunc_69 subsys=client_entities
extern "C" bool CAmbientGeneric_GetSoundParam(CAmbientGenericW7* pThis, s32* pOut)
{
    *pOut = pThis->m_nValue390;
    if (pThis->m_bFlag38c)
        return true;
    if (ResolveHandle(pThis->m_hSoundEnt))
    {
        void* ent = ResolveHandleCheck(pThis->m_hSoundEnt);
        void** vt = *reinterpret_cast<void***>(ent);
        return reinterpret_cast<bool(*)(void*, s32*)>(vt[0x228 / 8])(ent, pOut);
    }
    *pOut = 0;
    return false;
}

// @decomp va=0x140868820 symbol=CEntity_GetTargetFloat1aa0 status=cleaned name=CEntity_GetTargetFloat1aa0 subsys=client_entities
extern "C" float CEntity_GetTargetFloat1aa0(CEntityWith2c7c* pThis)
{
    if (pThis->m_bFlag2c7c && ResolveHandle(pThis->m_hTarget1720))
    {
        CBaseEntityRef* ent = static_cast<CBaseEntityRef*>(ResolveHandleCheck(pThis->m_hTarget1720));
        return ent->m_flVal1aa0;
    }
    return *reinterpret_cast<float*>(reinterpret_cast<u8*>(pThis->m_pFloats2240) + static_cast<u64>(g_nGlobalOffW7));
}

// @decomp va=0x140932b00 symbol=PlayerListItem_UpdateAvatar status=cleaned name=PlayerListItem::vfunc_295 subsys=hud_and_rui
extern "C" void PlayerListItem_UpdateAvatar(CPlayerListItemW7* pThis)
{
    if (pThis->m_bDisabled)
        return;
    CBaseEntityRef* ent = static_cast<CBaseEntityRef*>(ResolveHandle(pThis->m_hPlayer));
    if (!ent)
        return;
    CBaseEntityRef* sub = reinterpret_cast<CBaseEntityRef*(*)(CBaseEntityRef*)>(ent->vftable[0x550 / 8])(ent);
    if (!sub)
        return;
    void** ui = g_pUIManagerW7;
    reinterpret_cast<void(*)(void**, void*)>((*reinterpret_cast<void***>(ui))[0x5e8 / 8])(ui, sub->m_pData2220);
}

#undef RESOLVE_DOUBLE

namespace ClientCommands
{
struct URLButton
{
    byte pad[0x31e];
    u16 reserved : 7;
    u16 flag : 1;
};
extern "C" void TextEntry_ConsoleKey(void*, int);
extern "C" void HandlePlayerEvent_140602850(void*, void*, void*, int);
extern "C" void UpdateMessageChars_14074E360(void*);

// @decomp va=0x140925a30 symbol=URLButton_HasFlag_140925A30 status=cleaned name=vgui::URLButton::vfunc_287 subsys=client_entities
extern "C" DECOMP_NOINLINE bool URLButton_HasFlag_140925A30(const URLButton* button)
{
    return button->flag;
}

// @decomp va=0x14067b670 symbol=FilterPlayerEvent_14067B670 status=cleaned name=C_Player::vfunc_232 subsys=client_entities
extern "C" DECOMP_NOINLINE void FilterPlayerEvent_14067B670(void* player, void* entity, void* data, int event)
{
    if (unsigned(event) - 121u > 1)
        HandlePlayerEvent_140602850(player, entity, data, event);
}

// @decomp va=0x1406f26c0 symbol=HudChatEntry_ConsoleKey_1406F26C0 status=cleaned name=CBaseHudChatEntry::vfunc_128 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudChatEntry_ConsoleKey_1406F26C0(void* entry, int key)
{
    if (key != 88 && key != 90)
        TextEntry_ConsoleKey(entry, key);
}

// @decomp va=0x14074ecf0 symbol=MessageChars_Update_14074ECF0 status=cleaned name=CMessageChars::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE void MessageChars_Update_14074ECF0(void** self)
{
    if (self[1])
        UpdateMessageChars_14074E360(self[1]);
}
}


namespace ClientHudMetrics
{
struct CharMetrics
{
    int a, b, c, width;
};
struct Message
{
    byte pad[0x210];
    int font;
};
struct Surface
{
    struct Methods
    {
        void* reserved[0x2c0 / 8];
        int (*GetFontTall)(Surface*, int);
        void* unused[2];
        void (*GetCharABCwide)(Surface*, int, int, int&, int&, int&);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

// @decomp va=0x1407281e0 symbol=HudMessage_GetFontMetrics_1407281E0 status=cleaned name=CHudMessage::vfunc_3 subsys=client_entities
extern "C" DECOMP_NOINLINE int HudMessage_GetFontMetrics_1407281E0(Message* message, CharMetrics* sizes, int font)
{
    if (!font)
    {
        font = message->font;
        if (!font)
            return 0;
    }
    int a, b, c;
    if (sizes)
    {
        for (int index = 0; index < 256; ++index)
        {
            Surface* surface = g_Surface_14D40B3B0;
            surface->methods->GetCharABCwide(surface, font, static_cast<signed char>(index), a, b, c);
            sizes[index].a = a;
            sizes[index].b = b;
            sizes[index].c = c;
            sizes[index].width = a + b + c;
        }
    }
    Surface* surface = g_Surface_14D40B3B0;
    return surface->methods->GetFontTall(surface, font);
}
}
