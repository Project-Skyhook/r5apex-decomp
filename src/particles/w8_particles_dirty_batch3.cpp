// Networked entity dirty-flag setters and state mutators (batch 3).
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

struct CDirtyFlagTableDB3 {
    u8  pad00[0x40];
    s16 m_Flags[1];
};

struct CNetGlobalsDB3 {
    u8                  pad00[0x10];
    f32                 m_flCurTime;
    u8                  pad14[0x28 - 0x14];
    f32                 m_flFrameTime;
    u8                  pad2C[0x40 - 0x2C];
    s32                 m_nTickCount;
    u8                  pad44[0x78 - 0x44];
    CDirtyFlagTableDB3* m_pDirtyTbl;
};

struct CNetBaseDB3 {
    u8  pad00[0x58];
    s16 m_nNetIndex;
};

struct CEntInfoDB3 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleDB3 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct CEventFieldDB3 {
    u32 m_nType;
    u32 m_nPad04;
    union {
        const char* m_pszStr;
        u64         m_uVal;
    };
};

struct CEventFieldStrDB3 {
    const void* m_pStr;
    u32         m_nPad08;
    u32         m_nType;
};

struct CUtlVecU16DB3 {
    u16* m_pData;
    s64  m_nAlloc;
    s64  m_nGrow;
    s32  m_nCount;
};

struct CColorParsedDB3 {
    u32 r, g, b;
};

struct CTraceFilterDB3 {
    u8 pad00[0x48];
};

struct Vec3DB3 {
    f32 x, y, z;
};

extern "C" {
    extern CNetGlobalsDB3* g_pNetGlobalsDB3;
    extern CEntInfoDB3 g_EntityListDB3[];
    extern void* g_pModelInfoDB3;
    extern void* g_pEventMgrDB3;
    extern void* g_pGameEventA_DB3;
    extern void* g_pGameEventB_DB3;
    extern void* g_pGameEventC_DB3;
    extern void* g_pScriptMgrDB3;
    extern const char g_szWarnNoStateDB3[];
    extern const char g_szWarnStateErrDB3[];
    extern const char g_szWarnBadEntDB3[];
    extern const char g_szWarnNullEntDB3[];
    extern const char g_szWarnNotPlayerDB3[];
    extern const char g_szWarnNegTimeDB3[];
    extern const char g_szKeyColorDB3[];
    extern const char* g_pszStateNamesDB3[];
    extern const f32 g_flNegOneDB3;
    extern const f32 g_flOneDB3;
    extern u8 g_BeamVtblDB3[];
    extern u8 g_AnimEventA_DB3[];
    extern u8 g_AnimEventB_DB3[];
    extern u8 g_EntDelayDB3[];
    extern volatile s32 g_nWalkCountDB3;
    extern CUtlVecU16DB3 g_DirtyVecDB3;
    extern void* g_pGlobalObjDB3;

    extern void WarnDB3(const char* fmt, ...);
    extern void AfterHandleDB3(u8* pObj);
    extern Vec3DB3* GetOriginDB3(u8* pObj);
    extern void OnStopDB3(u8* pObj);
    extern void OnClearOwnerDB3(u8* pObj);
    extern void LoadModelHdrDB3(u8* pObj);
    extern void SetAttachDB3(u8* pObj, u8* pParent);
    extern void NotifyOwnerDB3(u8* pObj, u8* pSelf);
    extern const char* GetEntNameDB3(u8* pObj);
    extern void FireEventDB3(void* pMgr, void* pEv, CEventFieldStrDB3* pFields, s32 nCount, u64 z1, u64 z2);
    extern void GrowVecU16DB3(CUtlVecU16DB3* pVec);
    extern void AdvanceRing8DB3(u8* pObj);
    extern void BeamBaseCtorDB3(u8* pObj, s32 a);
    extern bool ValidateModelDB3(const char* pszModel);
    extern void SetModelDB3(u8* pObj, const char* pszModel);
    extern void OnModelLoadedDB3(void* pSub);
    extern void OnPlayerModelDB3(u8* pObj);
    extern void CallStateB_DB3(u8* pObj);
    extern void CallStateA_DB3(u8* pObj);
    extern void SetStateB_DB3(u8* pObj);
    extern s32  FillHandlesDB3(void* pTarget, void* pOut);
    extern void ApplyHandlesDB3(u8* pObj, void* pArr, s32 nCount);
    extern void SetParentDB3(u8* pObj, u8* pParent, s32 a, s32 b);
    extern void TriggerA_DB3(u8* pObj, void* pName);
    extern void TriggerB_DB3(u8* pObj, void* pName);
    extern void OnTimeClearedDB3(u8* pObj, s32 a);
    extern s32  StrICmpDB3(const char* a, const char* b);
    extern void ParseColorDB3(CColorParsedDB3* pOut, const char* pszVal);
    extern bool FallbackKeyValueDB3(u8* pObj, const char* pszKey, const char* pszVal);
    extern void NotifyScriptDB3(void* pMgr, void* pCtx, s32 nCode);
    extern void InitObjA260_DB3(u8* pObj);
}

__forceinline void* CEntityHandleDB3::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoDB3* pInfo = &g_EntityListDB3[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}

static __forceinline void MarkDirtyDB3(void* pObj, s16 bit = 0x200) {
    CNetBaseDB3* pBase = static_cast<CNetBaseDB3*>(pObj);
    if (pBase->m_nNetIndex != -1) {
        _InterlockedOr16(&g_pNetGlobalsDB3->m_pDirtyTbl->m_Flags[pBase->m_nNetIndex], bit);
    }
}

// @decomp va=0x140b58f10 symbol=EntDB3_SubAmmoAndStamp status=cleaned name=EntDB3_SubAmmoAndStamp subsys=particles
extern "C" void EntDB3_SubAmmoAndStamp(u8* pObj, s32 nSub) {
    s32* pAmmo = reinterpret_cast<s32*>(pObj + 0x15D8);
    s32 nOld = *pAmmo;
    s32 nDiff = nOld - nSub;
    s32 nNew = (nDiff >= 0) ? nDiff : 0;
    if (nOld != nNew) {
        MarkDirtyDB3(pObj);
        *pAmmo = nNew;
    }
    f32 flVal = g_pNetGlobalsDB3->m_flFrameTime;
    f32* pTime = reinterpret_cast<f32*>(pObj + 0x15F0);
    if (*pTime != flVal) {
        MarkDirtyDB3(pObj);
        *pTime = flVal;
    }
}

// @decomp va=0x140bf3400 symbol=EntDB3_SetVec6F24 status=cleaned name=EntDB3_SetVec6F24 subsys=particles
extern "C" void EntDB3_SetVec6F24(u8* pObj, const Vec3DB3* pVec) {
    Vec3DB3 v = *pVec;
    Vec3DB3* pDst = reinterpret_cast<Vec3DB3*>(pObj + 0x6F24);
    if (v.x != pDst->x || v.y != pDst->y || v.z != pDst->z) {
        MarkDirtyDB3(pObj);
        pDst->x = v.x;
        pDst->y = v.y;
        pDst->z = v.z;
    }
}




// @decomp va=0x140bfe220 symbol=EntDB3_SetActiveOrigin status=cleaned name=EntDB3_SetActiveOrigin subsys=particles
extern "C" void EntDB3_SetActiveOrigin(u8* pObj, bool bActive) {
    if (pObj[0x7B88] == static_cast<u8>(bActive)) {
        return;
    }
    if (bActive) {
        MarkDirtyDB3(pObj);
        pObj[0x7B88] = 1;
        _ReadWriteBarrier();
        MarkDirtyDB3(pObj);
        Vec3DB3* pPos = GetOriginDB3(pObj);
        *reinterpret_cast<f32*>(pObj + 0x7B8C) = pPos->x;
        *reinterpret_cast<f32*>(pObj + 0x7B90) = pPos->y;
        *reinterpret_cast<f32*>(pObj + 0x7B94) = pPos->z;
    } else {
        MarkDirtyDB3(pObj);
        pObj[0x7B88] = 0;
    }
}













