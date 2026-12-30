// Entity, physics, trace filter, and particle query virtual methods.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "tier0/memalloc_init.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// --- particles_gold_vfuncs ---
namespace detail_particles_gold_vfuncs
{
// Physics, player, viewmodel, trace-filter, and particle operator virtual methods.


struct Vec3GV
{
    f32 x, y, z;
};

struct Mat3x4GV
{
    f32 m[3][4];
};

struct EntInfoGV
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // size 0x30

struct IMemAllocGV
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct PhysSaveNodeGV
{
    void* m_pObj;            // +0x00
    u8 _pad08[0x10];
    PhysSaveNodeGV* m_pNext; // +0x18
};

struct PhysBlockHandlerGV
{
    u8 _pad00[0x18];
    void* m_pMem;            // +0x18
    u64 m_nCap;              // +0x20
    s64 m_nFlags;            // +0x28
    u32 m_nCount;            // +0x30
};

struct SweepNodeGV
{
    u8 _pad00[0x14];
    s32 m_nIdx;              // +0x14
    u8 _pad18[0x08];
    SweepNodeGV* m_pNext;    // +0x20
    SweepNodeGV* m_pPrev;    // +0x28
    void* m_p30;             // +0x30
};

struct SweepSpaceGV
{
    u8 _pad00[0x2e90];
    s32 m_nCount;            // +0x2e90
    u8 _pad2e94[0x14];
    void* m_pCached;         // +0x2ea8
};

extern "C" {
extern EntInfoGV g_EntList_14241f1a8[];
extern const f32 g_flHalf_1415bb59c;
extern const f32 g_flMinX_1415bbe88;
extern const f32 g_flMinY_1415bbdb8;
extern const f32 g_flMinZ_1415bbb70;
extern const f32 g_flMaxX_1415bc5b8;
extern const f32 g_flMaxY_1415bc5a0;
extern const f32 g_flMaxZ_1415bc558;
extern PhysSaveNodeGV* g_pPhysSaveHead_14271f1a8;
extern IMemAllocGV* g_pMemAlloc_14d40b538;
extern u8* g_pPhysSentinel_14172c018;
extern u8 g_szPhysName_141725900[];

void PhysGetMat_140f63450(void* pPhys, Mat3x4GV* pMat);
void EntUpdateBounds_140d00790(void* pEnt);
void* PlayerGetActiveWeapon_140b54880(void* pPlayer);
void BullseyeBase_140e87580(void* pSelf, void* pInfo, void* p2, void* p3);
void SetCollisionBounds_140b73330(void* pCol, const Vec3GV* pMin, const Vec3GV* pMax);
void MarkDirtyBounds_140b72690(void* pCol, u32 nUnused);
bool TraceCheckEnt_140babc00(void* pFilterEnt, void* pEnt);
bool TraceFilterBase_140c41580(void* pFilter, void* pEnt, u32 nMask);
bool IsIgnoreEnt_140b3d690(void* pEnt);
void SweepRemoveIdx_140f6af20(void* pSpace, s32* pIdx);
void SweepPostRemove_140a816d0(void* pSpace);
void PhysSaveWrite_140bd4d30(void* pCtx, void* pObj, void* pData, void* pType, s32 nCount);
IMemAllocGV* CreateGlobalMemAlloc_140462930();
bool TraceTunnelBase_140c412d0(void* pEnt, void* p10, void* p18, u32 nMask, u32 n20);
void AngleVectors_14042cfc0(const Vec3GV* pAng, Vec3GV* pOut);
}

static __forceinline void* ResolveEntGV(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfoGV* pInfo = &g_EntList_14241f1a8[h & 0xffffu];
    if (pInfo->m_nSerial != (h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}














// @decomp va=0x140f68920 symbol=TraceTunnel_ShouldHitGV status=cleaned name=CTraceFilterPhysicsTunnel::vfunc_1 subsys=particles
extern "C" bool TraceTunnel_ShouldHitGV(u8* pSelf, u8* pEnt, u32 nMask)
{
    u8* pPhys = *reinterpret_cast<u8**>(pEnt + 0x3b8);
    if (!pPhys)
        return false;
    u8* pOwner = *reinterpret_cast<u8**>(pPhys + 8);
    if (*reinterpret_cast<void**>(pOwner) != *reinterpret_cast<void**>(g_pPhysSentinel_14172c018 + 0x10))
        return false;
    if (*reinterpret_cast<s32*>(pEnt + 0x3a4) == 0x13)
        return false;
    return TraceTunnelBase_140c412d0(pEnt, *reinterpret_cast<void**>(pSelf + 0x10), *reinterpret_cast<void**>(pSelf + 0x18), nMask, *reinterpret_cast<u32*>(pSelf + 0x20));
}





// @decomp va=0x140b5f4a0 symbol=Ent_SetByte639GV status=cleaned name=sub_140b5f4a0 subsys=particles
extern "C" void Ent_SetByte639GV(u8* pSelf, u8 bVal)
{
    pSelf[0x639] = bVal;
}


// @decomp va=0x140b71e90 symbol=ColProp_GetByte2CGV status=cleaned name=sub_140b71e90 subsys=particles
extern "C" void ColProp_GetByte2CGV(void* pUnused, u8* pSrc, void* p3, u32* pOut)
{
    (void)pUnused; (void)p3;
    *pOut = pSrc[0x2c];
}

// @decomp va=0x140b71ea0 symbol=ColProp_GetDword28GV status=cleaned name=sub_140b71ea0 subsys=particles
extern "C" void ColProp_GetDword28GV(void* pUnused, u8* pSrc, void* p3, u32* pOut)
{
    (void)pUnused; (void)p3;
    *pOut = *reinterpret_cast<u32*>(pSrc + 0x28);
}

// @decomp va=0x140b1fb40 symbol=SQ_ArrayAppendNeg2GV status=cleaned name=sub_140b1fb40 subsys=particles
extern "C" void SQ_ArrayAppendNeg2GV(void* v)
{
    extern void sq_arrayappend_1410621f0(void*, s32);
    sq_arrayappend_1410621f0(v, -2);
}
} // namespace detail_particles_gold_vfuncs

// --- particles_leaf_batch2 ---
namespace detail_particles_leaf_batch2
{
// Clean leaf and single-call particle, entity, and Squirrel helper functions.


struct EntHandleEntryLB2
{
    void* m_pEntity;
    s32 m_nSerial;
    s32 _pad0c;
    void* _pPrev;
    void* _pNext;
    u8 _pad20[0x10];
}; // size 0x30

struct SQRefObjLB2
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjLB2
{
    u32 m_nType;
    u32 _pad04;
    union {
        u64 m_uVal;
        SQRefObjLB2* m_pRef;
    };
};

struct SQCollectableLB2
{
    void* vtable;                  // +0x00
    u32 m_nRefCount;               // +0x08
    u32 _pad0c;
    void* m_pWeakRef;              // +0x10
    u8 _pad18[0x10];
    SQCollectableLB2* m_pNext;     // +0x28
    SQCollectableLB2* m_pPrev;     // +0x30
    u8* m_pSS;                     // +0x38
};

struct Vec3LB2
{
    f32 x, y, z;
};

struct AABBLB2
{
    Vec3LB2 mins;
    Vec3LB2 maxs;
};

struct HeapItemLB2
{
    u8 _pad00[0x10];
    f32 m_flKey;
};

struct HeapLB2
{
    HeapItemLB2** m_pItems;
};

struct GlobalVarsLB2
{
    u8 _pad00[0x6c];
    s32 m_nFlag6C;
};

struct SaveHandlerLB2
{
    void* vtable;
    u8 _pad08[0x68];
    u8 m_bFlag70;
    u8 _pad71[0x97];
    u8 m_Data108[1];
};

struct CallbackEntryLB2
{
    u8 _pad00[0x18];
    void*** m_pSlots[32];
};

struct NetSlotLB2
{
    u8 _pad00[0x40];
    u8 m_Data40[1];
};

struct EntityBaseLB2
{
    void* vtable;
    u8 _pad08[0x50];
    s16 m_nEdict;
};

struct DirtyMgrLB2
{
    u8 _pad00[0x78];
    s16* m_pFlags;
};

extern "C" {
extern EntHandleEntryLB2 g_EntList_14241f1a8[];
extern u8 g_bFlag_142348aa1;
extern u16 g_wMagic_141724ef8;
extern const char g_szSaveName_141726760[];
extern s32 g_nOffA_142387ae0;
extern s32 g_nOffB_1423877c8;
extern s32 g_nOffC_142386ba8;
extern u16 g_wTable_142371a50[];
extern f32 g_flScale_1415bb170;
extern f32 g_flGlobalX_1427215060;
extern f32 g_flGlobalY_1427215064;
extern f32 g_flGlobalZ_1427215068;
extern void*** g_pOverlay_14d4ecc50;
extern CallbackEntryLB2 g_Callbacks_14238dc70;
extern u8* g_pEntMgr_14d4eceF8;
extern const char g_szWarnParent_141432428[];
extern void* g_vtblCollect1_1414d61b8;
extern void* g_vtblCollect2_1414d5bc0;
extern const char g_szEmpty_141324120[];

void Msg_1408ddb70(const char* pFmt, ...);
void SetEntInt_140b1dfa0(void* pSelf, s32 nVal);
bool FilterFallback_140c41580(void* pFilter, void* pEnt, s32 nMask);
const char* GetSubName_140b4dcd0(void* pSub, s32 nIdx);
}

static __forceinline void* ResolveHandleLB2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryLB2* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}



// @decomp va=0x140bd4830 symbol=SaveBlock_vf6LB2 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_6 subsys=particles
extern "C" void SaveBlock_vf6LB2(SaveHandlerLB2* pSelf, void*** pSave)
{
    typedef u16 (*FnGetVer)(void*);
    pSelf->m_bFlag70 = (reinterpret_cast<FnGetVer>((*pSave)[0x68 / 8])(pSave) == g_wMagic_141724ef8);
    typedef void (*FnRead)(void*, void*, const char*);
    reinterpret_cast<FnRead>((*pSave)[0x10 / 8])(pSave, pSelf->m_Data108, g_szSaveName_141726760);
}







// @decomp va=0x140b199e0 symbol=PartQuery_ZeroAllLB2 status=cleaned name=C_DefaultParticleSystemQuery::vfunc_21 subsys=particles
extern "C" void PartQuery_ZeroAllLB2(void* pSelf, void* a1, void* a2, s32 nCount, void* a4, void* a5,
                                     Vec3LB2* pA, void* a7, Vec3LB2* pB, u32* pC)
{
    (void)pSelf; (void)a1; (void)a2; (void)a4; (void)a5; (void)a7;
    for (s32 i = 0; i < nCount; ++i)
    {
        pA[i].x = 0.0f;
        pA[i].y = 0.0f;
        pA[i].z = 0.0f;
        if (pC)
            pC[i] = 0;
        if (pB)
        {
            pB[i].x = 0.0f;
            pB[i].y = 0.0f;
            pB[i].z = 0.0f;
        }
    }
}




// @decomp va=0x140bde570 symbol=StructBde_InitLB2 status=cleaned name=sub_140bde570 subsys=particles
static __forceinline void InitInvalidVecLB2(Vec3LB2* pOut)
{
    u32 nNan = 0x7fc00000u;
    f32 flNan = *reinterpret_cast<f32*>(&nNan);
    pOut->z = flNan;
    pOut->y = flNan;
    pOut->x = flNan;
}

extern "C" void StructBde_InitLB2(u8* pSelf)
{
    *reinterpret_cast<f32*>(pSelf + 0x08) = 1.0f;
    *reinterpret_cast<s32*>(pSelf + 0x10) = 0;
    *reinterpret_cast<u64*>(pSelf + 0x00) = 0;
    pSelf[0x0c] = 0;
    *reinterpret_cast<f32*>(pSelf + 0x18) = g_flGlobalX_1427215060;
    *reinterpret_cast<f32*>(pSelf + 0x1c) = g_flGlobalY_1427215064;
    *reinterpret_cast<f32*>(pSelf + 0x20) = g_flGlobalZ_1427215068;
    InitInvalidVecLB2(reinterpret_cast<Vec3LB2*>(pSelf + 0x24));
    *reinterpret_cast<s32*>(pSelf + 0x30) = 6;
}



// @decomp va=0x140b76950 symbol=OverlayDrawLB2 status=cleaned name=sub_140b76950 subsys=particles
extern "C" void OverlayDrawLB2(void* a0, void* a1, s32 a2, s32 a3, s32 a4, s32 a5, u8 a6, f32 a7)
{
    if (!g_pOverlay_14d4ecc50)
        return;
    typedef void (*FnDraw)(void*, void*, void*, s32, s32, s32, s32, u8, f32);
    reinterpret_cast<FnDraw>((*g_pOverlay_14d4ecc50)[0xd0 / 8])(g_pOverlay_14d4ecc50, a0, a1, a2, a3, a4, a5, a6, a7);
}








// @decomp va=0x140f6ea80 symbol=AddPointToBoundsLB2 status=cleaned name=sub_140f6ea80 subsys=particles
extern "C" void AddPointToBoundsLB2(AABBLB2* pBox, const Vec3LB2* pPt)
{
    if (pBox->mins.x > pPt->x) pBox->mins.x = pPt->x;
    if (pPt->x > pBox->maxs.x) pBox->maxs.x = pPt->x;
    if (pBox->mins.y > pPt->y) pBox->mins.y = pPt->y;
    if (pPt->y > pBox->maxs.y) pBox->maxs.y = pPt->y;
    if (pBox->mins.z > pPt->z) pBox->mins.z = pPt->z;
    if (pPt->z > pBox->maxs.z) pBox->maxs.z = pPt->z;
}



// @decomp va=0x140b33430 symbol=SQGCChain_ReleaseLB2 status=cleaned name=sub_140b33430 subsys=particles
extern "C" s32 SQGCChain_ReleaseLB2(u8* pSS)
{
    SQCollectableLB2* pCur = *reinterpret_cast<SQCollectableLB2**>(pSS + 0x4288);
    if (!pCur)
        return 0;
    ++pCur->m_nRefCount;
    s32 nCount = 0;
    do
    {
        SQCollectableLB2* pNext = pCur->m_pNext;
        if (pNext)
            ++pNext->m_nRefCount;
        reinterpret_cast<void(*)(SQCollectableLB2*)>((*reinterpret_cast<void***>(pCur))[3])(pCur);
        if (--pCur->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQCollectableLB2*)>((*reinterpret_cast<void***>(pCur))[1])(pCur);
        ++nCount;
        pCur = pNext;
    } while (pCur);
    return nCount;
}

// @decomp va=0x140f4d7c0 symbol=HeapSiftUpLB2 status=cleaned name=sub_140f4d7c0 subsys=particles
extern "C" void HeapSiftUpLB2(HeapLB2* pHeap, s32 nHole, HeapItemLB2* pVal)
{
    s32 nParent = (nHole - 1) / 2;
    while (nHole > 0 && pHeap->m_pItems[nParent]->m_flKey > pVal->m_flKey)
    {
        pHeap->m_pItems[nHole] = pHeap->m_pItems[nParent];
        nHole = nParent;
        nParent = (nHole - 1) / 2;
    }
    pHeap->m_pItems[nHole] = pVal;
}


struct SQWeakObjLB2
{
    u8 _pad00[0x28];
    u32 m_nType;
    u32 m_nPad;
    u64 m_uVal;
};

// @decomp va=0x140f43060 symbol=Sort3VecX_LB2 status=cleaned name=sub_140f43060 subsys=particles
extern "C" void Sort3VecX_LB2(Vec3LB2* a, Vec3LB2* b, Vec3LB2* c)
{
    if (b->x > a->x)
    {
        Vec3LB2 t = *b;
        *b = *a;
        *a = t;
    }
    if (c->x > b->x)
    {
        Vec3LB2 t = *c;
        *c = *b;
        *b = t;
        if (b->x > a->x)
        {
            Vec3LB2 t2 = *b;
            *b = *a;
            *a = t2;
        }
    }
}
} // namespace detail_particles_leaf_batch2

// --- particles_tiny_batch1 ---
namespace detail_particles_tiny_batch1
{
// Small particle, entity, collision, and Squirrel helper functions.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct IMemAllocTB1 {
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct CEntInfoTB1 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleTB1 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct Vec3TB1 {
    f32 x, y, z;
};

struct CNetGlobalsTB1 {
    u8  pad00[0x3C];
    s32 m_nMode;
};

struct CGlobalVarsTB1 {
    u8  pad00[0x10];
    u64 m_uVal10;
};

struct CMapEntryTB1 {
    u16 m_nKey;
    u16 m_nPad;
};

extern "C" {
    extern CEntInfoTB1 g_EntityListTB1[];
    extern CNetGlobalsTB1* g_pNetGlobalsTB1;
    extern IMemAllocTB1* g_pMemAllocTB1;
    extern void* g_pModelInfoTB1;
    extern void* g_pManagerTB1;
    extern void* g_pObjTB1;
    extern u8    g_VtblTB1[];
    extern u8    g_TypeTB1[];
    extern u8    g_bFlagTB1;
    extern u8    g_bGlobalA_TB1;
    extern u8    g_bGlobalB_TB1;
    extern u8    g_SolidDefaultsTB1[64];
    extern u16   g_wTargetTB1;
    extern u16   g_wTableTB1[];
    extern u8    g_AttrTableTB1[];
    extern u8    g_LockObjTB1[];
    extern u8    g_BitArrayTB1[];
    extern s32   g_nOffTB1;
    extern s32   g_nOffA_TB1;
    extern s32   g_nOffB_TB1;
    extern s32   g_nOffC_TB1;
    extern s32   g_nOffD_TB1;
    extern s32   g_nOffE_TB1;
    extern f32   g_flRandTableTB1[];
    extern CGlobalVarsTB1* g_pGlobalVarsTB1;
    extern void* g_pListTB1;
    extern void* g_pMapTB1;
    extern void* g_pLookupTB1;
    extern void* g_pLookupDataTB1;
    extern const char g_szWarn0TB1[];
    extern const char g_szWarn1TB1[];
    extern const char g_szWarn2TB1[];
    extern const char g_szEmptyTB1[];
    extern const char g_szKeyA_TB1[];
    extern const char g_szKeyB_TB1[];

    extern void  OperatorDeleteTB1(void* pPtr, size_t nSize);
    extern void  WarnTB1(const char* fmt, ...);
    extern void  UpdateBoundsTB1(u8* pEnt);
    extern void  UpdateAnglesTB1(u8* pEnt);
    extern void  SyncColTB1(u8* pCol);
    extern bool  CheckGrenadeTB1(u8* pObj);
    extern void  SetStateTB1(u8* pObj, s32 nState, s32 nZero);
    extern void  FinishGrenadeTB1(u8* pObj);
    extern void  LoadModelHdrTB1(u8* pObj);
    extern void  StructInstDtorTB1(u8* pObj);
    extern s32   SQCheckArgsTB1(void* pVM, s32 nArgs, s32 n1, s32 n2);
    extern s32   SQCallPopTB1(void* pVM, s32 nIdx);
    extern void* GetObjCheckedTB1(void* pVM, void* pArg, void* pType);
    extern void  EmitDistTB1(u8* pSys, s32 nCP, f32 flTime);
    extern u8*   FindOwnerRootTB1(u8* pEnt);
    extern void* GetColPosTB1(u8* pCol, void* pOut);
    extern s32   LookupIdxTB1(void* pMap, const char* psz);
    extern void  SetFlagTB1(u8* pObj, s32 nA, u32 nB);
    extern bool  CheckFilterBaseTB1(u8* pSelf, u8* pEnt, void* pA, s32 nMask);
    extern void  CopyVecTB1(u8* pDst, u8* pSrc);
    extern void  SetOriginTB1(u8* pObj, const void* pPos);
    extern void  RegisterTB1(u8* pObj);
    extern void  OnPushTB1(void* pList, u8** ppObj);
    extern void  SyncListTB1(u8* pObj);
    extern void  AddWordTB1(u8* pObj, void* pA, u16 w);
    extern void  ResizeVecTB1(u8* pVec, s32 nDelta);
    extern bool  TestNodeTB1(u8* pA, void* pB);
    extern u8*   GetFallbackWepTB1(u8* pObj);
    extern void  SetPosTB1(u8* pObj, const void* pPos);
}

__forceinline void* CEntityHandleTB1::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoTB1* pInfo = &g_EntityListTB1[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}








// @decomp va=0x140b68d70 symbol=GrenadeTB1_vf293 status=cleaned name=CBaseGrenade::vfunc_293 subsys=particles
extern "C" void GrenadeTB1_vf293(u8* pObj) {
    if (CheckGrenadeTB1(pObj)) {
        SetStateTB1(pObj, 9, 0);
    }
}


// @decomp va=0x140b68da0 symbol=GrenadeTB1_vf294 status=cleaned name=CBaseGrenade::vfunc_294 subsys=particles
extern "C" void GrenadeTB1_vf294(u8* pObj) {
    if (CheckGrenadeTB1(pObj)) {
        SetStateTB1(pObj, 5, 0);
    }
    FinishGrenadeTB1(pObj);
}

// @decomp va=0x140b22520 symbol=SQTB1_OpMatch0 status=cleaned name=SQTB1_OpMatch0 subsys=particles
extern "C" s32 SQTB1_OpMatch0(u8* pVM) {
    s32 nTop = *reinterpret_cast<s32*>(pVM + 0x78) - *reinterpret_cast<s32*>(pVM + 0x54) - 1;
    return (SQCheckArgsTB1(pVM, nTop, 1, 0) >= 0) ? 1 : -1;
}

// @decomp va=0x140b22550 symbol=SQTB1_OpMatch1 status=cleaned name=SQTB1_OpMatch1 subsys=particles
extern "C" s32 SQTB1_OpMatch1(u8* pVM) {
    s32 nTop = *reinterpret_cast<s32*>(pVM + 0x78) - *reinterpret_cast<s32*>(pVM + 0x54) - 1;
    return (SQCheckArgsTB1(pVM, nTop, 1, 1) >= 0) ? 1 : -1;
}

// @decomp va=0x140f43440 symbol=AllocTB1_Call status=cleaned name=AllocTB1_Call subsys=particles
extern "C" void* AllocTB1_Call(s32 nSize) {
    IMemAllocTB1* a = g_pMemAllocTB1;
    if (!a) {
        a = MemAlloc_CreateAs<IMemAllocTB1>();
        g_pMemAllocTB1 = a;
    }
    return a->Alloc(nSize);
}

















// @decomp va=0x140b14280 symbol=PartTB1_PropagateFlags status=cleaned name=PartTB1_PropagateFlags subsys=particles
extern "C" void PartTB1_PropagateFlags(u8* pNode) {
    u8* pInfo = *reinterpret_cast<u8**>(pNode + 0x98);
    if (pInfo) {
        pNode[0x6F5] = pInfo[0x91];
        pNode[0x6F6] = (*reinterpret_cast<u8**>(pNode + 0x98))[0x92];
    }
    for (u8* pChild = *reinterpret_cast<u8**>(pNode + 0x1A0); pChild; pChild = *reinterpret_cast<u8**>(pChild + 0x168)) {
        PartTB1_PropagateFlags(pChild);
    }
}
} // namespace detail_particles_tiny_batch1

