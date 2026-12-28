// Small particle, entity, collision, and Squirrel helper functions (batch 1).
// @decomp-flags /fp:precise

#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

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

    extern IMemAllocTB1* CreateMemAllocTB1();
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
        a = CreateMemAllocTB1();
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





