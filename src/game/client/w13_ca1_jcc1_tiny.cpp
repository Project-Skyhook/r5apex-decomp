#include <intrin.h>
#include "tier0/platform.h"

namespace Jcc1Tiny_W13CA1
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

} // namespace Jcc1Tiny_W13CA1

using namespace Jcc1Tiny_W13CA1;

// @decomp va=0x1405cd950 symbol=ClientModeShared_LevelInit_1405CD950 status=matched name=ClientModeShared::LevelInit subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_LevelInit_1405CD950(u8* pThis)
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

// @decomp va=0x14061e330 symbol=AllocZeroed_14061E330 status=matched name=sub_14061e330 subsys=client_entities
extern "C" DECOMP_NOINLINE void* AllocZeroed_14061E330(u64 nSize)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    void* p = g_pMemAlloc_14D40B538->Alloc(nSize);
    ClearMem_14119FFD0(p, 0, nSize);
    return p;
}

// @decomp va=0x140630070 symbol=C_DynamicLight_vfunc_7_140630070 status=matched name=C_DynamicLight::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_DynamicLight_vfunc_7_140630070(u8* pThis, s32 nUpdateType)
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

// @decomp va=0x1405c5f40 symbol=CClientEntityList_vfunc_2_1405C5F40 status=matched name=CClientEntityList::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientEntityList_vfunc_2_1405C5F40(void* pThis, const u32* pHandle)
{
    typedef void* (*FnLookup)(void*, const u32*);
    typedef void* (*FnGet)(void*);
    u32 h = *pHandle;
    void* pEnt = ((FnLookup)(*(void***)pThis)[0x18 / 8])(pThis, &h);
    if (pEnt)
        return ((FnGet)(*(void***)pEnt)[0x18 / 8])(pEnt);
    return nullptr;
}

// @decomp va=0x1405c5f70 symbol=CClientEntityList_vfunc_5_1405C5F70 status=matched name=CClientEntityList::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientEntityList_vfunc_5_1405C5F70(void* pThis, const u32* pHandle)
{
    typedef void* (*FnLookup)(void*, const u32*);
    typedef void* (*FnGet)(void*);
    u32 h = *pHandle;
    void* pEnt = ((FnLookup)(*(void***)pThis)[0x18 / 8])(pThis, &h);
    if (pEnt)
        return ((FnGet)(*(void***)pEnt)[0x28 / 8])(pEnt);
    return nullptr;
}

// @decomp va=0x1405c6560 symbol=ComputeScaledValue_1405C6560 status=matched name=sub_1405c6560 subsys=client_entities
extern "C" DECOMP_NOINLINE void ComputeScaledValue_1405C6560(u8* pThis)
{
    f32 bias = *(u8*)(pThis + 0x21) ? g_flt_1415BC25C : 0.0f;
    f32 val = (*(f32*)(pThis + 0x14) * *(f32*)(pThis + 0x10)) * (f32)*(s32*)(pThis + 0x18);
    *(f32*)(pThis + 0x1c) = val + bias;
}

// @decomp va=0x1406433e0 symbol=C_ParticleSystem_vfunc_101_1406433E0 status=matched name=C_ParticleSystem::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystem_vfunc_101_1406433E0(u8* pThis)
{
    void* pSys = *(void**)(pThis + 0xab8);
    if (pSys)
        ParticleStop_140735830(pSys);
    BaseEntRelease_140617DC0(pThis);
}

// @decomp va=0x1405c30f0 symbol=CHLClient_vfunc_163_1405C30F0 status=matched name=CHLClient::vfunc_163 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHLClient_vfunc_163_1405C30F0()
{
    if (g_nStackCount_1647B5698 <= 0)
        return nullptr;
    return g_pStackData_1647B5680[g_nStackCount_1647B5698 - 1];
}

// @decomp va=0x1405c0f10 symbol=FullscreenViewport_vfunc_272_1405C0F10 status=matched name=FullscreenViewport::vfunc_272 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FullscreenViewport_vfunc_272_1405C0F10()
{
    typedef void* (*Fn)(void*);
    if (!g_pViewportSub_1693BCEB0)
        return nullptr;
    return ((Fn)(*(void***)g_pViewportSub_1693BCEB0)[0])(g_pViewportSub_1693BCEB0);
}
