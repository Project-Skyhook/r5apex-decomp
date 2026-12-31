// @decomp-flags /fp:precise
// Particle simulation helpers, entity animation/studio queries, physics trees, and script utilities.

#include "tier0/dbg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#pragma intrinsic(strlen)
#include <intrin.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef float f32;

#define VPAD1(n) virtual void p_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD16(n) VPAD4(n##_0) VPAD4(n##_1) VPAD4(n##_2) VPAD4(n##_3)
#define VPAD64(n) VPAD16(n##_0) VPAD16(n##_1) VPAD16(n##_2) VPAD16(n##_3)

struct SQObject16Sim {
    u32 m_nType;
    u32 m_nPad;
    union {
        u64 raw;
        s32 i;
        f32 f;
        u8* ptr;
    };
};

struct SQVMSimStub {
    u8 pad0[0x58];
    SQObject16Sim* m_pStackBase; // +0x58
    u8* m_pSharedState;          // +0x60
};

struct CConVarSimStub {
    u8 pad[0x6c];
    s32 m_nIntValue;
};

struct CEntHandleSlot {
    void* m_pEntity;
    u32 m_nSerial;
    u32 m_nPad;
    CEntHandleSlot* m_pPrev;
    CEntHandleSlot* m_pNext;
    u64 m_nReserved[2];
};

struct IHandleEntitySimStub {
    virtual void SetRefEHandle(u32* pHandle) = 0; // +0x00
};

struct IEntityListListenerStub {
    virtual void p_p0();
    virtual void OnAddEntity(void* pEnt, u32* pHandle); // +0x08
};

struct IClientListSimStub {
    VPAD4(a)                                     // +0x20
    virtual s32 GetMaxClients() = 0;             // +0x20
    VPAD4(b) VPAD1(c0)                           // 5 slots -> +0x50
    virtual const char* GetClientName(s32 i) = 0; // +0x50
};

struct IEntityQuerySimStub {
    VPAD64(a) VPAD4(b) VPAD1(c0) VPAD1(c1)                                      // 70 slots (+0x230)
    virtual u8 IsWorldEntity() = 0;                                              // +0x230
    VPAD16(d) VPAD4(e) VPAD1(f0) VPAD1(f1)                                       // 22 slots -> 93 (+0x2e8)
    virtual u8 IsPlayerEntity() = 0;                                             // +0x2e8
    VPAD16(g) VPAD4(h) VPAD1(i0)                                                 // 21 slots -> 115 (+0x398)
    virtual u8 ShouldEnumerate() = 0;                                            // +0x398
};

struct IEntityDataReaderStub {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD1(h0) // 281 = 0x119 slots (+0x8c8)
    virtual u8 ReadBoolField(u32 nFieldOff) = 0;                                  // +0x8c8
};

struct IEntitySlotsOwnerStub {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD64(e) VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) VPAD1(h2) // 0x14b = 331 slots (+0xa58)
    virtual u8* GetSlotArray() = 0; // +0xa58
};

struct IPlaylistSimStub {
    VPAD64(a) VPAD16(b)                                                           // 80 slots -> +0x280? wait 0x278 = 79 slots!
};

struct IPlaylistSim2Stub {
    VPAD64(a) VPAD4(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)            // 79 slots (+0x278)
    virtual const char* GetPlaylistOverride(const char* a, const char* b) = 0;    // +0x278
    VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) VPAD1(h2)                               // 11 slots -> 91 (+0x2d8)
    virtual const char* GetCurrentPlaylist() = 0;                                 // +0x2d8
    virtual const char* GetPlaylistVar(const char* pszKey) = 0;                   // +0x2e0
};

struct IModelInfoSimStub {
    VPAD1(p0)
    virtual void* GetModel(s32 idx) = 0;           // +0x08
    VPAD1(p1)
    virtual const char* GetModelName(void* p) = 0; // +0x18
};

struct ITriggerProxySimStub {
    VPAD1(p0) VPAD1(p1)
    virtual u8 ShouldUseCustomPath() = 0; // +0x10
};

struct DataDescEntry32 {
    u32 m_nA;
    u32 m_nB;
    u32 m_nC;
    u32 m_nType;
    u32 m_nOffset;
    u32 m_nPad[3];
};

struct RBTreeIdxNode40 {
    u8 pad0[0x18];
    s32 m_nParent; // +0x18
    s32 m_nLeft;   // +0x1c
    s32 m_nRight;  // +0x20
    u32 m_nPad;
};

struct ScriptNameNode24 {
    u64 m_nPad0;
    u64 m_nKey;
    u32 m_nHandle;
    u32 m_nPad1;
};

struct SQCallArg16Sim {
    u64 m_nVal;
    u32 m_nPad;
    u32 m_nType;
};

struct BucketEntry40 {
    u8 pad0[0x20];
    u8* m_pHead;
    u8 pad1[0x18];
};

extern "C" {
extern IClientListSimStub* g_pClientListSim;
extern IPlaylistSim2Stub* g_pPlaylistSim;
extern IModelInfoSimStub* g_pModelInfoSim;
extern CConVarSimStub* g_pConVarPlaylistSim;
extern const char g_szEmptyStrSim[];
extern const char g_szTrueStrSim[];
extern const char g_szFalseStrSim[];
extern const char g_szPlaylistIntFmtSim[];
extern const char g_szPlaylistIntTagSim[];
extern const char g_szPlaylistBoolFmtSim[];
extern const char g_szPlaylistBoolTag1Sim[];
extern const char g_szPlaylistBoolTag2Sim[];
extern const char g_szFlagEmptyWarnSim[];
extern const char g_szFlagUnknownWarnSim[];
extern const char g_szStructOpenBrace[];
extern const char g_szStructComma[];
extern const char g_szStructCloseBrace[];
extern const char g_szStructEllipsis[];
extern const char g_szBadFieldTypeWarn[];
extern const char g_szHasParentWarn[];
extern const char g_szInvalidSeqWarn[];
extern const char g_szNotPrecachedWarn[];
extern const char g_szScriptKeyFmt[];
extern const char g_szTeamHasParentWarn[];
extern const char g_szTeamBoundsWarn[];
extern const char g_szNoStudioHdrWarn[];
extern const char g_szActionBlockedA[];
extern const char g_szActionBlockedB[];
extern const char g_szSlotBoundsSimWarn[];
extern const char g_szSlotNullEntWarn[];
extern const char* g_arrDamageTypeNames[13];
extern u32 g_nPlayerClassStrOff;
extern u32 g_nPlayerDamageFlagOff;
extern CEntHandleSlot g_arrEntListSim[];
extern CEntHandleSlot* g_pEntListHead;
extern CEntHandleSlot* g_pEntListTail;
extern IEntityListListenerStub g_EntListListener;
extern DataDescEntry32 g_arrDataDescFields[];
extern void* g_pScriptVMSim;
extern u8 g_bEntityNameMapReady;
extern const char* g_pszEntityNameMapErr;
extern ScriptNameNode24* g_pEntityNameNodes;
extern u64 g_arrPlaylistBitsA[2];
extern u64 g_arrPlaylistBitsB[2];
extern BucketEntry40* g_pSweepBuckets;
extern void* g_vtable_SQStructInstance;
extern void* g_vtable_SQRefCounted;
extern u8 g_StudioAnimCallback[];

void SQ_PushStringSim(SQVMSimStub* v, const char* pszStr, s32 nLen);
void SQ_PushBoolSim(SQVMSimStub* v, u8 bVal);
void SQ_RaiseErrorSim(void* pShared, SQVMSimStub* v);
u8 TraceFilter_CheckBase(void* pEnt, void* pIgnore, void* pExtra, u32 nMask, u32 nGroup);
s32 StrtolSim(const char* pszStr, char** ppEnd, s32 nBase);
u8 PlayerFlagMap_Lookup(void* pMap, const char* pszName, u64* pBitOut);
s32 V_stricmp_Sim(const char* a, const char* b);
void CParticleCollection_StopEmission(void* pColl, u8 bA, u8 bB, u8 bC, u8 bD);
s64 V_snprintf_Sim(char* pBuf, s64 nMax, const char* pszFmt, ...);
s32 SQ_FormatObjectSim(void* pShared, void* pObj, char* pBuf, s32 nRem, s32 nMaxDepth, s32 nDepth);
void* CBaseEntity_GetDataDescSim(void* self);
s32 DataDesc_LookupFieldSim(const char* pszName, void* pDesc, s32 nType, s32 nDef, void* pExtra);
s32 CBaseAnimating_LookupActivitySim(void* self, const char* pszName);
void CBaseAnimating_InvalidateModel(void* self);
void CBaseAnimating_SetSequenceInternal(void* self, s32 nSeq, void* a3, void* a4, f32 flArg);
void SQ_CreateArraySim(void* pVM, void* pOut, u8 bFlag);
void* CBaseEntity_GetScriptInstSim(void* pEnt);
void SQ_ArrayAppendSim(void* pVM, void* pArr, void* pArg);
void ParseScriptNameSim(void* pArg, const char* pszFmt, u64* pOut);
u16 EntityNameMap_Find(void* pUnused, u64* pKey);
u8 CStudioHdr_IsValidSim(void* pHdr);
s32 CStudioHdr_LookupSeqDirect(void* pHdr, const char* pszName);
s32 CStudioHdr_LookupActivitySeq(void* pHdr, const char* pszName);
s32 Studio_SelectWeightedSeq(s32 a1, void* pCb, void* pHdr, s32 nAct, u8 bFlag, void* pMods, s32 nMods, s32 nUnk);
s32 CStudioHdr_LookupSeqFallback(void* pHdr, const char* pszName);
s32 CBaseEntity_LookupDataField(void* self, const char* pszName);
void DataDesc_ReadIntSim(void* pEnt, const char* pszName, s32 nIdx, s32* pOut);
void DataDesc_ReadDefaultIntSim(const char* pszName, s32 nIdx, s32* pOut);
s32 CBaseAnimating_SelectSeqByAct(void* self, s32 nAct, void* pMods, s32 nMods);
void CBaseAnimating_LockStudioHdr(void* self);
void StdString_AssignSim(void* pDst, const void* pSrc, u64 nLen);
u8 CGameMovement_CheckEntityBounds(void* pEnt, void* pData, void* pOutA, void* pOutB);
void CBaseEntity_SetTeamInternal(void* self, s32 nTeam, u32 nFlags);
s32 CStudioHdr_FindAttachmentSim(void* pHdr, const char* pszName);
u8 SQ_GetEntityParamSim(SQVMSimStub* v, void** ppEntOut);
void CBaseEntity_DoActionSim(void* pEnt);
void CUtlBuffer_PutStringSim(void* pBuf, const char* pszStr, u64 nLen);
void CCollisionProperty_UpdateCustom(void* self, void* a2, void* a3);
void CCollisionProperty_UpdateNormal(void* self, void* a2, void* a3);
void CStudioHdr_GetPoseParamRangeSim(void* pHdr, s32 nIdx, void* pPoseParams, void* pOut);
bool CTraceFilter_ShouldHitBase(void* self, void* pEnt, u32 nMask);
u8 CEntity_ShouldCollideFreefall(void* pOwner, void* pEnt);
}

// @decomp va=0x140bc9580 symbol=SQ_GetClientName status=cleaned name=sub_140bc9580 subsys=particles
extern "C" s32 SQ_GetClientName(SQVMSimStub* v) {
    SQObject16Sim* pBase = v->m_pStackBase;
    s32 idx = (pBase[1].m_nType == 0x5000002u) ? pBase[1].i : (s32)pBase[1].f;
    const char* pszName;
    if (idx < g_pClientListSim->GetMaxClients()) {
        pszName = g_pClientListSim->GetClientName(idx);
    } else {
        pszName = g_szEmptyStrSim;
    }
    SQ_PushStringSim(v, pszName, -1);
    u8* pShared = v->m_pSharedState;
    if (*(s32*)(pShared + 0x4438) == 0) {
        return 1;
    }
    SQ_RaiseErrorSim(*(void**)(pShared + 0x4428), v);
    return -1;
}

// @decomp va=0x140be1ee0 symbol=CPlayer_HasFlagByName status=cleaned name=sub_140be1ee0 subsys=particles
extern "C" bool CPlayer_HasFlagByName(u8* self, const char* pszFlag) {
    if (!pszFlag || *pszFlag == 0) {
        DevWarning_8ddb70(g_szFlagEmptyWarnSim);
        return false;
    }
    u64 nBit;
    if (!PlayerFlagMap_Lookup(*(void**)(self + 0x5df0), pszFlag, &nBit)) {
        DevWarning_8ddb70(g_szFlagUnknownWarnSim, pszFlag, *(const char**)(*(u8**)(self + 0x5f10) + 0x10));
        return false;
    }
    return ((*(u64*)(self + 0x5ef8) & (1ULL << nBit)) != 0);
}

// @decomp va=0x140b58fa0 symbol=CBaseEntity_CanTakeDamage status=cleaned name=sub_140b58fa0 subsys=particles
extern "C" bool CBaseEntity_CanTakeDamage(u8* self, s32 nDamage) {
    if (*(s32*)(self + 0x15d8) < *(s32*)(self + 0x15e0)) {
        return false;
    }
    if (((IEntityQuerySimStub*)self)->IsPlayerEntity()) {
        u8* pPlayer = ((IEntityQuerySimStub*)self)->IsPlayerEntity() ? self : 0;
        if (*(*(u8**)(pPlayer + 0x5f08) + g_nPlayerDamageFlagOff) != 0) {
            return *(s32*)(self + 0x15d8) > 0;
        }
    }
    return (*(s32*)(self + 0x15d8) - nDamage) >= 0;
}

// @decomp va=0x140b15bc0 symbol=CParticleCollection_ForEachChild status=cleaned name=sub_140b15bc0 subsys=particles
extern "C" void CParticleCollection_ForEachChild(u8* self, void (*pfn)(u8*, void*), void* pUserData, u8 bRecursive) {
    pfn(self, pUserData);
    if (bRecursive) {
        for (u8* pChild = *(u8**)(self + 0x1a0); pChild != 0; pChild = *(u8**)(pChild + 0x168)) {
            CParticleCollection_ForEachChild(pChild, pfn, pUserData, bRecursive);
        }
    }
}

// @decomp va=0x140bb5c10 symbol=Playlist_GetOverrideBool status=cleaned name=sub_140bb5c10 subsys=particles
extern "C" u8 Playlist_GetOverrideBool(const char* pszPlaylist, const char* pszKey, u8 bDefault) {
    const char* pszVal = g_pPlaylistSim->GetPlaylistOverride(pszPlaylist, pszKey);
    _ReadWriteBarrier();
    if (pszVal) {
        const u8 c = (u8)*pszVal;
        if (c == '1')
            return 1;
        if (c == '0')
            return 0;
        if (g_pConVarPlaylistSim->m_nIntValue) {
            DevWarning_8ddb70(g_szPlaylistBoolFmtSim, g_szPlaylistBoolTag2Sim, pszPlaylist, pszKey, bDefault ? g_szTrueStrSim : g_szFalseStrSim, pszVal);
        }
    }
    return bDefault;
}

// @decomp va=0x140b4c6f0 symbol=CBaseAnimating_SelectWeightedSeq status=cleaned name=sub_140b4c6f0 subsys=particles
extern "C" s32 CBaseAnimating_SelectWeightedSeq(u8* self, s32 nAct, void* pMods, s32 nMods) {
    if (!*(void**)(self + 0xfd8)) {
        const int modelIndex = *(s16*)(self + 0xde);
        if (g_pModelInfoSim->GetModel(modelIndex)) {
            CBaseAnimating_LockStudioHdr(self);
        }
    }
    u8* pHdr = *(u8**)(self + 0xfd8);
    if (!pHdr || !*(void**)(pHdr + 8)) {
        pHdr = 0;
    }
    return Studio_SelectWeightedSeq(1, g_StudioAnimCallback, pHdr, nAct, 1, pMods, nMods, -1);
}

// @decomp va=0x140b4f470 symbol=CBaseAnimating_LookupAttachmentChecked status=cleaned name=sub_140b4f470 subsys=particles
extern "C" s32 CBaseAnimating_LookupAttachmentChecked(u8* self, const char* pszName) {
    if (!*(void**)(self + 0xfd8)) {
        const int modelIndex = *(s16*)(self + 0xde);
        if (g_pModelInfoSim->GetModel(modelIndex)) {
            CBaseAnimating_LockStudioHdr(self);
        }
    }
    u8* pHdr = *(u8**)(self + 0xfd8);
    if (!pHdr || !*(void**)(pHdr + 8)) {
        DevWarning_8ddb70(g_szNoStudioHdrWarn, pszName);
        return -1;
    }
    return CStudioHdr_FindAttachmentSim(pHdr, pszName);
}

// @decomp va=0x140bca410 symbol=SQ_Entity_TriggerAction status=cleaned name=sub_140bca410 subsys=particles
extern "C" s32 SQ_Entity_TriggerAction(SQVMSimStub* v) {
    void* pEnt;
    if (SQ_GetEntityParamSim(v, &pEnt)) {
        u8* pE = (u8*)pEnt;
        if (pE[0x24b0]) {
            DevWarning_8ddb70(g_szActionBlockedA);
        } else if (pE[0x24a0]) {
            DevWarning_8ddb70(g_szActionBlockedB);
        } else {
            CBaseEntity_DoActionSim(pE);
        }
        u8* pShared = v->m_pSharedState;
        if (*(s32*)(pShared + 0x4438) == 0) {
            return 0;
        }
        SQ_RaiseErrorSim(*(void**)(pShared + 0x4428), v);
    }
    return -1;
}

// @decomp va=0x140b73d60 symbol=CCollisionProperty_UpdatePartition status=cleaned name=sub_140b73d60 subsys=particles
extern "C" void CCollisionProperty_UpdatePartition(u8* self, void* a2, void* a3) {
    if (self[0x2c] == 6) {
        u8* pEnt = *(u8**)(self + 8);
        if (pEnt[0x308] == 7) {
            ITriggerProxySimStub* pProxy = *(ITriggerProxySimStub**)(pEnt + 0x3b8);
            if (pProxy && pProxy->ShouldUseCustomPath()) {
                CCollisionProperty_UpdateCustom(self, a2, a3);
                return;
            }
        }
    }
    CCollisionProperty_UpdateNormal(self, a2, a3);
}

// @decomp va=0x140b4cc70 symbol=CBaseAnimating_GetPoseParamRange status=cleaned name=sub_140b4cc70 subsys=particles
extern "C" void CBaseAnimating_GetPoseParamRange(u8* self, s32 nParam, void* pOut) {
    if (!*(void**)(self + 0xfd8)) {
        const int modelIndex = *(s16*)(self + 0xde);
        if (g_pModelInfoSim->GetModel(modelIndex)) {
            CBaseAnimating_LockStudioHdr(self);
        }
    }
    u8* pHdr = *(u8**)(self + 0xfd8);
    if (pHdr && *(void**)(pHdr + 8)) {
        CStudioHdr_GetPoseParamRangeSim(pHdr, nParam, self + 0xd08, pOut);
    }
}


// --- Extended Simulation & Physics Subsystems ---

struct IRenderCtxSimStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d)         // 52 slots (+0x1a0)
    virtual void PushState(s32 nState) = 0;         // +0x1a0
    VPAD1(e0) VPAD1(e1)                             // +0x1b8
    virtual void SetMatrix(s32 nIdx, void* pM) = 0; // +0x1b8
    VPAD1(f0)                                       // +0x1c8
    virtual void PopState(s32 nState) = 0;          // +0x1c8
};

struct IParticleOpRenderSimStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d)                                 // 52 slots (+0x1a0)
    virtual void RenderBatch(u8** ppCur, u8* pEnd, u8* pCtx) = 0;          // +0x1a0
};

struct IEntPhysInitSimStub {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD4(e) VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) // 174 slots (+0x570)
    virtual void VPhysicsDestroyObject() = 0;                                               // +0x570
};

struct IPhysObjSleepStub {
    VPAD16(a) VPAD4(b) VPAD1(c0) VPAD1(c1) VPAD1(c2) // 23 slots (+0xb8)
    virtual void Wake() = 0;                          // +0xb8
    virtual void Sleep() = 0;                         // +0xc0
};

struct IPartOpCleanupSimStub {
    VPAD4(a) VPAD1(b0) VPAD1(b1)                       // 6 slots (+0x30)
    virtual void CleanupOp(void* pColl, void* pCtx) = 0; // +0x30
};

struct IEntAttachQuerySimStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1) // 54 slots (+0x1b0)
    virtual s32 LookupAttachment(const char* pszName) = 0;      // +0x1b0
    VPAD16(f)                                                   // 16 slots -> 70 (+0x230)
    virtual u8 IsTypeA() = 0;                                   // +0x230
    VPAD16(g) VPAD4(h) VPAD1(i0) VPAD1(i1)                      // 22 slots -> 93 (+0x2e8)
    virtual u8 IsTypeB() = 0;                                   // +0x2e8
    VPAD16(j)                                                   // 16 slots -> 109 (+0x368)
    virtual u8 IsTypeC() = 0;                                   // +0x368
};

struct IEntHandleFieldSimStub {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) VPAD1(i0) // 285 slots (+0x8e8)
    virtual u32* ReadHandleField(u32* pTmp, u32 nOff) = 0;                                  // +0x8e8
};

struct PhysRBNode24 {
    u16 m_nLeft;
    u16 m_nRight;
    u16 m_nParent;
    u16 m_nColor;
    u64 m_nKey;
    u64 m_nVal;
};

struct PhysRBNode24Int {
    u16 m_nLeft;
    u16 m_nRight;
    u16 m_nParent;
    u16 m_nColor;
    u64 m_nKey;
    u32 m_nVal;
    u32 m_nPad;
};

struct RBTree16Node12 {
    u16 m_nLeft;
    u16 m_nRight;
    u16 m_nParent;
    u16 m_nPad[3];
};

struct RBTree8Node24 {
    u8 m_nLeft;
    u8 m_nRight;
    u8 m_nParent;
    u8 m_nPad[21];
};

struct PhysRBTreeSim {
    u8 (*m_pfnLess)(void*, void*); // +0x00
    PhysRBNode24* m_pNodes;        // +0x08
    u64 m_nPad[2];                 // +0x10..0x1f
    u16 m_nRoot;                   // +0x20
    u16 m_nCount;                  // +0x22
    u16 m_nFreeHead;               // +0x24
};

struct PhysRBTreeIntSim {
    u8 (*m_pfnLess)(void*, void*); // +0x00
    PhysRBNode24Int* m_pNodes;     // +0x08
    u64 m_nPad[2];                 // +0x10..0x1f
    u16 m_nRoot;                   // +0x20
    u16 m_nCount;                  // +0x22
    u16 m_nFreeHead;               // +0x24
};

struct EffectDispatchStateSim {
    u8 pad0[0x18];
    s32 m_nValA;     // +0x18 (0x14234b6e8)
    u32 m_hEnt;      // +0x1c (0x14234b6ec)
    s32 m_nValB;     // +0x20 (0x14234b6f0)
    s32 m_nValC;     // +0x24 (0x14234b6f4)
    s32 m_nValD;     // +0x28 (0x14234b6f8)
    s32 m_nValE;     // +0x2c (0x14234b6fc)
};

extern "C" {
extern u8* g_pPhysWorldSim2;
extern u8 g_dxContactVtableSim[];
extern void* (*g_pfnAllocParticleBatch)(s32 nBytes, u8 nTag);
extern volatile long g_nParticleTrailAllocCount;
extern volatile long g_nParticleTrailBatchCount;
extern u8* g_pEntityClassInfoArr;
extern const char g_szAttachNameA[];
extern const char g_szAttachNameB[];
extern const char g_szAttachNameC[];
extern EffectDispatchStateSim g_EffectDispatchState;
extern const char g_szBadHandleFieldWarn[];

void ParticleView_InitAlt(u8* pAlt, void* pOrig);
void CCollisionProperty_SetSolidSim(void* pColl, u32 nSolid);
void CCollisionProperty_SetSolidFlagsSim(void* pColl, u32 nFlags);
void* CBaseEntity_GetAbsAnglesSim(void* self);
void* CBaseEntity_GetAbsOriginSim(void* self);
IPhysObjSleepStub* VPhysics_CreateNormalSim(void* self, s32 nModel, void* pOrg, void* pAng, void* pSolid);
void CBaseEntity_SetVPhysicsObjSim(void* self, void* pPhys);
void CBaseEntity_SetMoveTypeSim(void* self, s32 nMoveType, s32 nFlags);
u16 PhysRBTree_FindA(void* pTree, void** ppKey);
void PhysRBTree_RemoveRebalanceA(void* pTree, u16 idx);
PhysRBNode24* PhysRBTree_GetNodeB(void* pTree, u16 idx);
PhysRBNode24Int* PhysRBTree_GetNodeA(void* pTree, u16 idx);
void PhysRBTree_RemoveRebalanceB(void* pTree, u16 idx);
u16 PhysRBTree_AllocNodeSim(void* pTree);
void PhysRBTree_InsertRebalanceB(void* pTree, u16 idx);
void PhysRBTree_InsertRebalanceA(void* pTree, u16 idx);
RBTree16Node12* RBTree16_GetNode(void* pTree, u16 idx);
RBTree8Node24* RBTree8_GetNode(void* pTree, u8 idx);
u8* dxPool_AllocSim(void* pAlloc, s32 nSize);
void MemsetSim2(void* pDst, s32 val, s64 nSize);
void ParticleTrail_PrepareView(void* pView);
void ParticleTrail_DrawBatch(u8* pFirst, u8* pLast, u8* pMat, u32 nFlag, u8 bHasFlag, u8* pCtx);
u8 ParticleOp_CheckSkipTrail(u8* pSub, u8* pColl);
void ParticleTrail_BuildVerts(u8* pColl, u8* pCtx, u8* pOpData, u8* pOut, void* pArg);
u8 CClientMgr_CheckAndSendSim(void* pEnt, s32 a2, s32 a3, s32 a4);
void EffectDispatch_SendSim(EffectDispatchStateSim* pState, void* pFilter);
}


// --- Zero-Branch Physics, Particle Attr & Collision Math ---

struct Vec3Sim {
    f32 x, y, z;
};

struct Vec4Sim {
    f32 x, y, z, w;
};

struct Matrix3x4Sim {
    f32 m[3][4];
};

struct IUniformRandomSimStub {
    virtual void p_p0();
    virtual void p_p1();
    virtual f32 RandomFloat(f32 flMin, f32 flMax); // +0x10
};

struct IGameMoveStepSimStub {
    VPAD16(a)                                                                        // 16 slots (+0x80)
    virtual void StepMoveInternal(Vec3Sim* pA, Vec3Sim* pB, f32 flDt, void* pArg) = 0; // +0x80
};

struct IEntPosSimStub {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD4(e) VPAD4(f) // 168 slots (+0x540)
    virtual Vec3Sim* GetCenterPos(Vec3Sim* pOut) = 0;          // +0x540
    VPAD16(g) VPAD1(h0) VPAD1(h1) VPAD1(h2)                    // 19 slots -> 188 (+0x5e0)
    virtual f32 GetZOffset() = 0;                              // +0x5e0
};

struct ISaveRestoreIOStub {
    VPAD1(p0) VPAD1(p1)
    virtual void WriteFields(void* pObj, void* pDesc) = 0; // +0x10
    VPAD4(a) VPAD4(b) VPAD1(c0) VPAD1(c1)                  // 10 slots -> 13 (+0x68)
    virtual u16 ReadShort() = 0;                            // +0x68
};

struct IPartOpNotifySimStub {
    VPAD1(p0) VPAD1(p1)
    virtual void OnInit(void* pOp, void* pData, u16 nSize) = 0; // +0x10
};

struct ITimeScaleMgrSimStub {
    VPAD64(a) VPAD64(b) VPAD4(c) VPAD1(d0) VPAD1(d1) VPAD1(d2) // 135 slots (+0x438)
    virtual void SetTimescale(f32 flVal) = 0;                   // +0x438
};

struct IEntTableRec8Sim {
    s32 m_nId;
    u16 m_nSym;
    u16 m_nExtra;
};

struct PartCmdBufSim {
    u8 pad0[8];
    u8* m_pData;
    u32 m_nWritePos;
    u32 m_nReadPos;
};

extern "C" {
extern const f32 g_flODEInfinitySim;
extern const f32 g_flSpriteHalfScaleSim;
extern IUniformRandomSimStub g_UniformRandomSim;
extern void* (*g_pfnAllocRenderScriptSim)(s32 nSize, u8 nTag);
extern u16* (*g_pfnAllocRenderHandleSim)(s32 nSize, s32 nAlign);
extern u8* g_pGlobalsMoveSim;
extern void* g_pScriptVMSim2;
extern PartCmdBufSim* (*g_pfnCmdAllocSim)(void* pQueue, s32 nBytes, s32 nAlign);
extern void (*g_pfnCmdCommitSim)(s32 nBytes);
extern u8 g_PartCmdQueueSim[];
extern u8 g_PartCmdHandler28Sim[];
extern u8 g_PartCmdHandler18Sim[];
extern IEntTableRec8Sim* g_pEntTable8ArrSim;
extern void* g_pEntTable8SymMapSim;
extern s32 g_nEntTable8MaxIdSim;
extern f32 g_arrVMBoxBoundsSim[6];
extern const f32 g_flHalfConstSim;
extern const f32 g_flHalfConstSim2;
extern const f32 g_flHalfConstSim3;
extern const f32 g_flBoxCenterScaleSim;
extern f32 g_arrInitVecSim[3];
extern f32 g_flColorDiv255Sim;
extern f32 g_arrPartRandTableSim[4096];
extern u16 g_nPhysSaveVerSim;
extern u8 g_PhysSaveDescSim[];
extern Vec4Sim g_arrSolidDefaultsSim[4];
extern ITimeScaleMgrSimStub* g_pTimeScaleMgrSim;

void CCollisionProperty_LocalToWorldSim(u8* self, Vec3Sim* pLocal, Vec3Sim* pWorld);
void ParticleRenderScript_PrepareSim(void* pView);
void ParticleRenderScript_EnqueueSim(void* pUnused1, void* pUnused2, u16* pHandle, void* pUnused4, void* pOut);
void PhysicsBody_GetTransformSim(void* pBody, Matrix3x4Sim* pOut);
void SQ_CallScriptFuncSim(void* pVM, void* pA, void* pArgs, s32 nArgs, void* pB, void* pC);
void CGameMovement_TraceCheckSim(void* pPlayer, Vec3Sim* pA, Vec3Sim* pB, void* pC, u8 bA, u8 bB, f32 flVal);
s32 CUtlVector_AddToTailSim8(void* pVec);
u16 CSymbolMap_InsertSim8(void* pMap, const char* pszName, s32* pIdx);
void CCollisionProperty_SetBoundsSim(void* pColl, Vec3Sim* pMins, Vec3Sim* pMaxs);
Vec3Sim* CBeam_GetStartPosSim(void* self);
Vec3Sim* CBeam_GetEndPosSim(void* self);
void CPlayer_UpdateVelSim(void* pPlayer, Vec3Sim* pVel, u8 bFlag);
void CPlayerDecoy_BaseInitSim(void* self);
void AngleMatrixSim(Vec3Sim* pAng, void* pOut);
Vec3Sim* CBaseEntity_EyePosSim(void* self, Vec3Sim* pOut);
}

// @decomp va=0x140f796b0 symbol=dQMultiply3Sim status=cleaned name=sub_140f796b0 subsys=particles
extern "C" void dQMultiply3Sim(f32* qa, const f32* qb, const f32* qc) {
    qa[0] = qb[0] * qc[0] - qb[1] * qc[1] - qb[2] * qc[2] - qb[3] * qc[3];
    qa[1] = qc[3] * qb[2] - (qb[1] * qc[0] + qc[1] * qb[0]) - qc[2] * qb[3];
    qa[2] = qc[1] * qb[3] - (qb[2] * qc[0] + qc[2] * qb[0]) - qc[3] * qb[1];
    qa[3] = qc[2] * qb[1] - (qb[3] * qc[0] + qc[3] * qb[0]) - qc[1] * qb[2];
}

struct CBeamVecHelperSim {
    Vec3Sim GetMidpoint();
};

// @decomp va=0x140b6caa0 symbol=?GetMidpoint@CBeamVecHelperSim@@QEAA?AUVec3Sim@@XZ status=cleaned name=CBeam::vfunc_168 subsys=particles
Vec3Sim CBeamVecHelperSim::GetMidpoint() {
    Vec3Sim* pStart = CBeam_GetStartPosSim(this);
    Vec3Sim* pEnd = CBeam_GetEndPosSim(this);
    Vec3Sim out;
    out.x = (pEnd->x + pStart->x) * g_flHalfConstSim2;
    out.y = (pEnd->y + pStart->y) * g_flHalfConstSim2;
    out.z = (pEnd->z + pStart->z) * g_flHalfConstSim2;
    return out;
}

// @decomp va=0x140b37f40 symbol=CCollisionProperty_WorldSpaceCenter status=cleaned name=sub_140b37f40 subsys=particles
extern "C" Vec3Sim* CCollisionProperty_WorldSpaceCenter(u8* self, Vec3Sim* pOut) {
    Vec3Sim local;
    local.x = (*(f32*)(self + 0x1c) - *(f32*)(self + 0x10)) * g_flHalfConstSim3 + *(f32*)(self + 0x10);
    local.y = (*(f32*)(self + 0x20) - *(f32*)(self + 0x14)) * g_flHalfConstSim3 + *(f32*)(self + 0x14);
    local.z = (*(f32*)(self + 0x24) - *(f32*)(self + 0x18)) * g_flHalfConstSim3 + *(f32*)(self + 0x18);
    CCollisionProperty_LocalToWorldSim(self, &local, pOut);
    return pOut;
}


// --- Single-Branch (jcc=1) Particle, Physics, Overlay & Animation Helpers ---

struct IDebugOverlaySimStub {
    VPAD1(p0)
    virtual void AddBoxOverlay(Matrix3x4Sim* pMat, void* pMins, void* pMaxs, u32 r, u32 g, u32 b, u32 a, u8 bDepth, f32 flDur) = 0; // +0x08
    VPAD1(p1) VPAD1(p2) VPAD1(p3)
    virtual void AddTextOverlay(void* a1, void* a2, f32 flA, u32 a4, u32 a5, u32 a6, u8 b7, f32 flB) = 0; // +0x28
    VPAD16(a) VPAD4(b)                                                                                     // 20 slots -> 26 (+0xd0)
    virtual void AddLineOverlay(void* pA, void* pB, u32 r, u32 g, u32 b, u32 a, u8 bDepth, f32 flDur) = 0; // +0xd0
};

struct IPhysMatSim {
    f32 m[4][4];
};

extern "C" {
extern const f32 g_flDefaultWepStatSim;
extern u32 g_arrWepStatOffs32Sim[5];
extern u32 g_arrWepStatOffs64Sim[6];
extern IDebugOverlaySimStub* g_pDebugOverlaySim;
extern CConVarSimStub* g_pConVarOverlayDepthSim;
extern const f32 g_arrOverlayDefAngSim[2];
extern const f32 g_flProjMinWSim;
extern const f32 g_flPhysMidHalfSim;
extern CConVarSimStub* g_pConVarCollDrawTimeSim;
extern const f32 g_flCollDrawThreshSim;
extern const f32 g_flCollDrawScaleSim;
extern f32 g_AttachAxisMatrix_16a30cd40[12];
extern Vec3Sim g_vecAttachAxisOutSim;
extern f32 g_AttachPosMatrix_16a30aa08[12];
extern Vec3Sim g_AttachPosition_16a30b760;
extern const char g_szAttachMatWarnSim[];
extern u8 g_SQTypeTagSim[];
extern u8 g_SQEntityTagSim[];
extern const f32 g_arrPhysSimTimeSim[3];

void CParticleRenderSpritesAttrAccessor_InitRef(u8* self, u8* pColl, f32 flA, f32 flB, f32 flC, void* pA, void* pB);
u8* CPlayer_GetWeaponInfoSim(void* self);
u8 CCollisionProperty_IsRotatedSim(void* self);
Matrix3x4Sim* CCollisionProperty_GetRotMatSim(void* self, Matrix3x4Sim* pOut);
f32 Overlay_ComputeYawSim(void* pDir);
void DebugOverlay_ForwardTextSim(void* pA, f32 flB, u32 nC, u32 nD, u32 nE, u8 bF, f32 flG);
u32 PhysQuery_ComputePairSim(void* a1, void* a2, void* a3, void* a4, u32 a5, void* a6, void* a7, void* a8, Vec3Sim* pOutA, Vec3Sim* pOutB);
void DebugOverlay_DrawBoundsSim(void* pA, void* pB, u32 r, u32 g, u64 u5, u64 u6, f32 flDur);
void DebugOverlay_DrawSphereSim(void* pColl, f32 flRad, u32 r, u32 g, u32 b, u8 bDepth, f32 flDur);
void* SQ_GetUserDataSim(void* v, SQObject16Sim* pObj, void* pTag);
void Playlist_BindPairSim(void* pA, void* pB);
u8 CBaseAnimating_GetAttachMatSim(void* self, s32 nAttach, f32* pMatOut);
void Playlist_CallOptStrSim(SQObject16Sim* pObj, const char* pszStr);
void Playlist_CallOptPtrSim(SQObject16Sim* pObj, void* pPtr);
u8 PhysTrace_TestHitSim(void* pA, void* pB, void* pC, u32 nD, f32 flE, f32 flF);
void PhysicsBody_PredictPosSim(void* pBody, f32 flDt, void* pPosOut, Vec4Sim* pQuatOut);
void QuatMatrixSim(Vec4Sim* pQuat, Matrix3x4Sim* pMat);
void MatrixAnglesSim(Matrix3x4Sim* pMat, Vec3Sim* pAng);
}

// @decomp va=0x140b48690 symbol=CBaseAnimating_GetAttachmentAxis status=cleaned name=sub_140b48690 subsys=particles
extern "C" Vec3Sim* CBaseAnimating_GetAttachmentAxis(void* self, s32 nAttach, s32 nAxis) {
    if (!CBaseAnimating_GetAttachMatSim(self, nAttach, g_AttachAxisMatrix_16a30cd40)) {
        DevWarning_8ddb70(g_szAttachMatWarnSim, nAttach);
    }
    g_vecAttachAxisOutSim.x = g_AttachAxisMatrix_16a30cd40[nAxis];
    g_vecAttachAxisOutSim.y = g_AttachAxisMatrix_16a30cd40[nAxis + 4];
    g_vecAttachAxisOutSim.z = g_AttachAxisMatrix_16a30cd40[nAxis + 8];
    return &g_vecAttachAxisOutSim;
}

// @decomp va=0x140b485d0 symbol=CBaseAnimating_GetAttachmentPos status=cleaned name=sub_140b485d0 subsys=particles
extern "C" Vec3Sim* CBaseAnimating_GetAttachmentPos(void* self, s32 nAttach) {
    if (!CBaseAnimating_GetAttachMatSim(self, nAttach, g_AttachPosMatrix_16a30aa08)) {
        DevWarning_8ddb70(g_szAttachMatWarnSim, nAttach);
    }
    g_AttachPosition_16a30b760.x = g_AttachPosMatrix_16a30aa08[3];
    g_AttachPosition_16a30b760.y = g_AttachPosMatrix_16a30aa08[7];
    g_AttachPosition_16a30b760.z = g_AttachPosMatrix_16a30aa08[11];
    return &g_AttachPosition_16a30b760;
}

// --- Zero-Float Particle, Entity, Physics & Tree Helpers ---

#include <intrin.h>

struct EntHandleSlotSim2 {
    void* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad0c;
    u64 m_nPad10[4];
}; // sizeof = 0x30

struct LinkedNode16Sim2 {
    u64 m_nData;
    u16 m_nPrev;
    u16 m_nNext;
    u32 m_nPad;
};

struct IModelInfoSim2 {
    VPAD1(p0)
    virtual void* GetModel(s32 nIdx) = 0; // +0x08
};

struct IDataObjHandlerSim2 {
    VPAD1(p0) VPAD1(p1) VPAD1(p2)
    virtual void OnRemove(void* pEnt) = 0; // +0x18
};

struct IEntWeaponInvSim2 {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD64(e) VPAD4(f) VPAD4(g) VPAD4(h) // 332 slots (+0xa60)
    virtual u8* GetWeaponInv() = 0;                                               // +0xa60
};

struct IEntFlag5E8Sim2 {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) VPAD1(i0) // 189 slots (+0x5e8)
    virtual u8 IsActive5E8() = 0;                                                           // +0x5e8
};

struct IEntNPCBullseyeSim2 {
    VPAD64(a) VPAD4(b) VPAD1(c0) VPAD1(c1) // 70 slots (+0x230)
    virtual u8 IsNPC230() = 0;              // +0x230
    VPAD16(d) VPAD16(e) VPAD16(f) VPAD4(g) VPAD4(h) // 56 slots -> 127 (+0x3f8)
    virtual void* GetOwner3F8() = 0;        // +0x3f8
};

struct IEntTouchEndSim2 {
    VPAD64(a) VPAD64(b) VPAD1(c0) VPAD1(c1) VPAD1(c2) // 131 slots (+0x418)
    virtual void EndTouch(void* pOther) = 0;           // +0x418
};

struct IEntPlayerCheckSim2 {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2) // 55 slots (+0x1b8)
    virtual u8 IsValid1B8() = 0;                                          // +0x1b8
    VPAD16(f) VPAD16(g) VPAD4(h) VPAD1(i0) VPAD1(i1)                      // 37 slots -> 93 (+0x2e8)
    virtual u8 IsPlayer2E8() = 0;                                         // +0x2e8
};

struct IEntMultiCheckSim2 {
    VPAD64(a) VPAD4(b) VPAD1(c0) VPAD1(c1) // 70 slots (+0x230)
    virtual u8 Check230() = 0;              // +0x230
    VPAD4(d) VPAD4(e) VPAD4(f) VPAD1(g0)    // 13 slots -> 83 (+0x298)
    virtual void* Check298() = 0;           // +0x298
    VPAD4(h) VPAD4(i) VPAD1(j0)             // 9 slots -> 93 (+0x2e8)
    virtual u8 Check2E8() = 0;              // +0x2e8
};

struct IPartPlaylistMgr2Sim2 {
    VPAD64(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD4(e) VPAD4(f) // 108 slots (+0x360)
    virtual void FinishLoad() = 0;                            // +0x360
    VPAD16(g) VPAD16(h) VPAD4(i0) VPAD4(i1) VPAD4(i2) VPAD1(j0) VPAD1(j1) VPAD1(j2) // 47 slots -> 156 (+0x4e0)
    virtual void PreLoad(const char* pszName) = 0;            // +0x4e0
};

struct ISQMarkableSim2 {
    VPAD1(p0) VPAD1(p1)
    virtual void Mark(void* pChain) = 0; // +0x10
};

struct IPlayerNetChgSim2 {
    virtual void OnChanged(void* pField) = 0;
};

struct WeaponDescEntrySim2 {
    u64 m_nPad00;
    u64 m_nPad08;
    u8* m_pInfo;
}; // sizeof = 0x18

struct PhysLayerSlotSim2 {
    u8 m_pad00[0x18];
    IDataObjHandlerSim2* m_arrHandlers[32];
};

extern "C" {
extern u8* g_pPhysWorldSim3;
extern volatile long long g_arrPhysDirtyBitsSim2[];
extern IPartPlaylistMgr2Sim2* g_pPlaylistMgrSim2;
extern u8 g_bPlaylistLoadedSim2;
extern u8 g_bPlaylistSkipCbSim2;
extern const char g_szPlaylistInitArgSim2[];
extern void* g_pScriptVMSim3;
extern void* g_pPlaylistCbFuncSim2;
extern IModelInfoSim2* g_pModelInfoSim2;
extern const char g_szNoStudioWarnSim2[];
extern const char g_szDefaultSeqNameSim2[];
extern PhysLayerSlotSim2 g_DataObjMgrSim2;
extern EntHandleSlotSim2 g_arrEntHandlesSim2[];
extern const char g_szBadWepSlotWarnSim2[];
extern u8* g_pPlayerDataTableSim2;
extern u8* g_pGlobalsServerSim2;
extern void* g_pServerScriptCbSim2;
extern u16 g_nLinkedCapSim2;
extern u16 g_nLinkedMaxSim2;
extern LinkedNode16Sim2* g_pLinkedArrSim2;
extern u16 g_nLinkedHeadSim2;
extern u16 g_nLinkedTailSim2;
extern u16 g_nLinkedCountSim2;
extern const char g_szBadTargetModeWarnSim2[];
extern WeaponDescEntrySim2* g_pWeaponDescArrSim2;
extern u8* g_pTeamListMgrSim2;
extern u8 g_bPhysDeferFlagASim2;
extern u8 g_bPhysDeferFlagBSim2;
extern u8 g_PhysDeferQueueSim2[];

void CParticleCollection_GetCPDirSim2(void* pColl, s32 nCP, u8 bFlag, Vec3Sim* pOut);
void VectorVectorsSim2(Vec3Sim* pFwd, Vec3Sim* pRight, Vec3Sim* pUp);
void CParticleCollection_SetCPOrientSim2(void* pColl, s32 nCP, Vec3Sim* pFwd, Vec3Sim* pRight, Vec3Sim* pUp);
s32 CBaseAnimating_SelectWeightedSeqSim2(u8* pEnt, s32 nAct, void* pMods, s32 nNumMods);
void CBaseAnimating_LockStudioHdrSim2(u8* self);
const char* CBaseAnimating_GetSeqNameSim2(u8* self, s32 nSeq);
u8* CBaseEntity_GetFallbackWepSim2(u8* self);
void PhysBody_WakeInternalSim2(u8* self);
void* CBaseEntity_GetScriptObjSim2(u8* pEnt);
void ServerScript_DispatchSim2(void* pUnused, void* pCb, void* pScriptObj, s32 a4, s32 a5, s32 a6, s32 a7);
void CNPC_Bullseye_BaseOnEventSim2(u8* self, u8* pInfo, void* a3, void* a4);
s32 CWeapon_CheckOwnerSlotSim2(void* pOwner, u8* self);
void CTouchLink_FreeNodeSim2(u8* pLink);
u8* CBaseAnimating_GetStudioHdrSim2(u8* pEnt);
s32 CBaseAnimating_FindPoseParamSim2(u8* pEnt, const char* pszName);
void CBaseAnimating_SetPoseParamSim2(u8* pEnt, s32 nIdx, s32 nVal);
u8 PhysList_IsLockedSim2(u8* self, u8* pNode, void* pLock);
void CPlayer_OnOwnerEventSim2(u8* pPlayer);
u8 CStudioHdr_IsValidSim2(u8* self);
u8* CStudioHdr_GetSeqDescSim2(u8* self, s32 nSeq);
void PhysObj_DestroyImmediateSim2(void* pObj);
void PhysObj_QueueDeferredSim2(void* pQueue, void** ppObj);
}

// @decomp va=0x140bb5370 symbol=Playlist_InitOnce status=cleaned name=sub_140bb5370 subsys=particles
extern "C" void Playlist_InitOnce() {
    if (g_bPlaylistLoadedSim2 != 0) {
        return;
    }
    g_bPlaylistSkipCbSim2 = 0;
    g_bPlaylistLoadedSim2 = 1;
    g_pPlaylistMgrSim2->PreLoad(g_szPlaylistInitArgSim2);
    if (g_bPlaylistSkipCbSim2 == 0 && g_pScriptVMSim3 && g_pPlaylistCbFuncSim2) {
        SQ_CallScriptFuncSim(g_pScriptVMSim3, g_pPlaylistCbFuncSim2, 0, 0, 0, 0);
    }
    g_pPlaylistMgrSim2->FinishLoad();
}

// @decomp va=0x140b4cda0 symbol=CBaseAnimating_GetCurSeqName status=cleaned name=sub_140b4cda0 subsys=particles
extern "C" const char* CBaseAnimating_GetCurSeqName(u8* self) {
    if (!*(void**)(self + 0xfd8)) {
        const int modelIndex = *(s16*)(self + 0xde);
        if (g_pModelInfoSim2->GetModel(modelIndex)) {
            CBaseAnimating_LockStudioHdrSim2(self);
        }
    }
    u8* pHdr = *(u8**)(self + 0xfd8);
    if (pHdr && *(void**)(pHdr + 8)) {
        return CBaseAnimating_GetSeqNameSim2(self, *(s32*)(self + 0xfe0));
    }
    DevWarning_8ddb70(g_szNoStudioWarnSim2);
    return g_szDefaultSeqNameSim2;
}

// @decomp va=0x140b69a10 symbol=CBaseAnimating_SyncPoseParam status=cleaned name=sub_140b69a10 subsys=particles
extern "C" void CBaseAnimating_SyncPoseParam(u8* pEntA, u8* pEntB, const char* pszName, s32 nVal) {
    if (*pszName == 0 || nVal < 0) {
        return;
    }
    if (!CBaseAnimating_GetStudioHdrSim2(pEntB)) {
        return;
    }
    s32 nIdx = CBaseAnimating_FindPoseParamSim2(pEntB, pszName);
    if (nIdx < 0) {
        return;
    }
    if (pEntA) {
        CBaseAnimating_SetPoseParamSim2(pEntA, nIdx, nVal);
    }
    CBaseAnimating_SetPoseParamSim2(pEntB, nIdx, nVal);
}


// --- Studio Bodygroups, Attachments, Skin Names & Entity Interaction Helpers ---

struct StudioBodyPart16Sim3 {
    s32 m_nNameOff;
    s32 m_nNumModels;
    s32 m_nBase;
    s32 m_nModelOff;
};

struct StudioActEntry8Sim3 {
    s32 m_nId;
    s32 m_nPad;
};

struct StudioHashBucket32Sim3 {
    u8* m_pItems;
    u8 m_pad08[0x10];
    s32 m_nCount;
    u32 m_nPad1c;
};

struct IModelInfoSim3 {
    VPAD1(p0)
    virtual void* GetModel(s32 nIdx) = 0; // +0x08
};

struct IEntUseCheckSim3 {
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD4(e) VPAD1(f0) // 93 slots (+0x2e8)
    virtual u8 IsPlayer() = 0;                                // +0x2e8
    VPAD4(g)                                                  // 4 slots -> 98 (+0x310)
    virtual u8 IsUseTypeA() = 0;                              // +0x310
    VPAD1(h0)                                                 // 1 slot -> 100 (+0x320)
    virtual u8 IsUseTypeB() = 0;                              // +0x320
};

struct IClientEvtMgrSim3 {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD16(d) VPAD4(e) VPAD4(f) VPAD1(g0) VPAD1(g1) VPAD1(g2) // 219 slots (+0x6d8)
    virtual void SendClientEvent(s32 nTargetIdx, s32 nOtherIdx) = 0;                        // +0x6d8
};

struct INetFieldChangedSim3 {
    virtual void OnFieldChanged(void* pField) = 0; // +0x00
};

extern "C" {
extern IModelInfoSim3* g_pModelInfoSim3;
extern IClientEvtMgrSim3* g_pClientEvtMgrSim3;
extern const char g_szBadBodygroupSim3[];
extern const char g_szBadBodyPartNameSim3[];
extern const char g_szEmptyStrSim3[];
extern const char g_szSkinRangeSim3[];
extern const char g_szSkinNoModelSim3[];
extern const char g_szSeqNoneSim3[];
extern const char g_szSeqNoModelSim3[];
extern const char g_szSeqDefaultEmptySim3[];
extern const char g_szDefaultActSim3[];
extern u8 g_ActivityMapSim3[];
extern StudioActEntry8Sim3* g_pActivityEntriesSim3;
extern const char g_szClientEvtNullPlayerSim3[];
extern u32 g_nHullOffBaseSim3;
extern u32 g_nHullMinsOffSim3;
extern u32 g_nHullMaxsOffSim3;

void CBaseAnimating_LockStudioHdrSim3(u8* self);
s32 Studio_FindBodygroupPartSim3(u8* pHdr, s32 nGroup, const char* pszName);
void CBaseAnimating_SetBodygroupSim3(u8* self, s32 nGroup, s32 nSub);
u8 Studio_CheckBodyPartSim3(u8* pHdr, s32 nGroup, s32 nSub);
u8* CBaseAnimating_GetModelPtrSim3(u8* self);
u8* Studio_GetSeqDescSim3(u8* pHdr, s32 nSeq);
s32 ActivityList_FindSim3(void* pMap, const char* pszName);
u8* Studio_CreateActTableSim3(u8* pHdr);
u32 Studio_ActTableFindSim3(void* pTable, void* pKey);
void CCollisionProperty_SetBoundsSim3(u8* pColl, void* pMins, void* pMaxs);
u8 CPlayer_CheckUseBlockedSim3(u8* self, s32 nZero);
void CBaseEntity_UseSim3(u8* pTarget, u8* pActivator, u8* pCaller, s32 nFlags, s32 nExtra);
}

// @decomp va=0x140bb52e0 symbol=Player_SendClientEvent status=cleaned name=sub_140bb52e0 subsys=particles
extern "C" void Player_SendClientEvent(u8* pTarget, u8* pOther) {
    if (!pTarget || !((IEntUseCheckSim3*)pTarget)->IsPlayer()) {
        pTarget = 0;
    }
    if (!pOther || !((IEntUseCheckSim3*)pOther)->IsPlayer()) {
        pOther = 0;
    }
    if (!pTarget) {
        DevWarning_8ddb70(g_szClientEvtNullPlayerSim3);
        return;
    }
    s32 nOtherIdx = pOther ? ((s32)*(s16*)(pOther + 0x58) - 1) : -1;
    g_pClientEvtMgrSim3->SendClientEvent((s32)*(s16*)(pTarget + 0x58) - 1, nOtherIdx);
}

// --- Wave 5 Batch D+E: Zero-Branch Quaternion, Vector, Collision & Particle Math ---
#include <xmmintrin.h>
#include <emmintrin.h>
typedef double f64;

struct IEntAngSim4 {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2) // 151 slots (+0x4b8)
    virtual Vec3Sim* GetAngles(Vec3Sim* pOut) = 0;                        // +0x4b8
};

extern "C" {
extern const f32 g_flHalfQuatSim4;
extern const f32 g_flReflectScaleSim4;
extern const f32 g_flOneSim4;
extern const f32 g_flNormEpsSim4;
extern const f32 g_flSpinEpsSim4;
extern const f32 g_flNearPadSim4;
extern const f64 g_dUVOneSim4;
extern const f64 g_dUVScaleXSim4;
extern const f64 g_dUVScaleYSim4;
extern const f32 g_flHinge2AngleScaleSim4;

void CollProp_WorldToLocalSim4(void* self, const Vec3Sim* pWorld, Vec3Sim* pLocal);
Vec3Sim* Player_GetCenterPosSim4(void* pPlayer, Vec3Sim* pOut);
void AngleVectorsSim4(const Vec3Sim* pAng, Vec3Sim* pFwd, Vec3Sim* pRight, Vec3Sim* pUp);
void AngleMatrix3x4Sim4(const Vec3Sim* pAng, Matrix3x4Sim* pMat);
void MatrixQuaternionSim4(const Matrix3x4Sim* pMat, Vec4Sim* pQuat);
void QuaternionMatrixSim4(const Vec4Sim* pQuat, Matrix3x4Sim* pMat);
void MatrixAngles3x4Sim4(const Matrix3x4Sim* pMat, Vec3Sim* pAng);
f32 Vec2_Atan2Sim4(const __m128* pPair);
}

// --- Wave 5 Batch F2: Clean Zero/Low-XMM Game, Physics, Particle & Script Functions ---

struct IEntTouchPhysSim5 {
    VPAD1(p0)
    virtual f32 GetWeight() = 0; // +0x08
};

struct IEntMaskSim5 {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) // 186 slots (+0x5d0)
    virtual s32 GetTraceMask() = 0;                                                          // +0x5d0
};

struct IEngineTraceSim5 {
    VPAD4(a) VPAD4(b)                                                                         // 8 slots (+0x40)
    virtual void TraceRay(void* pColl, void* pA, void* pB, s32 nMask, void* pFilter, void* pTrace) = 0; // +0x40
};

struct IEntKeyValSim5 {
    VPAD16(a) VPAD4(b) VPAD4(c) VPAD4(d) // 28 slots (+0xe0)
    virtual u8 GetKeyValue(const char* pszKey, char* pBuf, s32 nBufLen) = 0; // +0xe0
};

struct PhysPoolPageSim5 {
    u32 nGen;
    u32 pad04;
    u8* pMeta;
    u8* pItems;
    u8 pad18[0x68];
}; // sizeof = 0x80

struct PhysPoolMgrSim5 {
    u8 pad00[0x10];
    PhysPoolPageSim5* pPages; // +0x10
    u8 pad18[0x5c];
    u32 nNumPages;            // +0x74
    u8 pad78[8];
    u32 nGenBits;             // +0x80
    u32 nPageBits;            // +0x84
    u32 nItemBits;            // +0x88
};

struct BVHNodeSim5 {
    u64 pad00;
    u32 nKeyAndFlag; // +0x08
    u32 pad0c;
    u8 pad10[0x0c];
    s32 nLeft;       // +0x1c
    s32 nRight;      // +0x20
    u32 pad24;
}; // sizeof = 0x28

struct HeapElemSim5 {
    u8 pad00[0x10];
    f32 flCost;
};

struct SweepTreeNodeSim5 {
    u32 nKey;
    u32 pad04;
    void* pItem;
}; // sizeof = 0x10

struct IPartRenderCtxSim5 {
    VPAD16(a) VPAD1(b0) VPAD1(b1) VPAD1(b2)                                 // 19 slots (+0x98)
    virtual void BindMaterial(void* pMat, s32 nZero) = 0;                    // +0x98
    VPAD64(c)                                                                // 64 slots -> 84 (+0x298? 19+1+63=83 -> 0x298!)
};

struct IMatRenderCtxSim5 {
    VPAD16(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) // 19 slots (+0x98)
    virtual void Bind(void* pMat, s32 nZero) = 0; // +0x98
    VPAD16(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) VPAD1(i0) VPAD1(i1) VPAD1(i2) // 63 slots -> 83 (+0x298)
    virtual u8* LockMesh(s32 nCount, void* pDesc, s32 nOne) = 0; // +0x298
    VPAD1(j0)                                                    // 1 slot -> 85 (+0x2a8)
    virtual void UnlockMesh(s32 nCount) = 0;                     // +0x2a8
    VPAD16(k) VPAD1(l0)                                          // 17 slots -> 103 (+0x338)
    virtual void DrawMesh(void* pDesc, void* pArg) = 0;          // +0x338
};

extern "C" {
void* Entity_GetScriptObjSim5(void* pEnt);
void Script_DispatchClientEventSim5(void* pNull, void* pFn, void* pEntObj, s32 a, s32 b, s32 c, s32 d);
s32 Player_LookupStatIdxSim5(void* pKey, u8* pOutFlag);
void Player_ReadStatFromEntSim5(void* pEnt, void* pKey, s32 nIdx, s32* pOutVal);
void Player_ReadStatDefaultSim5(void* pKey, s32 nIdx, s32* pOutVal);
const char* strchr(const char* s, s32 c);
const char* strstr(const char* a, const char* b);
char* strncpy(char* dst, const char* src, u64 n);
void StdStr_AssignSim5(void* pStr, const char* pszSrc, u64 nLen);
__declspec(dllimport) void* FindWindowA(const char* a, const char* b);
__declspec(dllimport) int SetForegroundWindow(void* h);
__declspec(dllimport) void Sleep(u32 ms);
void SQDbg_ProcessLoopSim5(void* self);
f64 strtod(const char* s, char** end);
s32 strtol(const char* s, char** end, s32 base);
void SQ_PushFloatValSim5(void* pObj, f32 flVal);
void SQ_PushIntValSim5(void* pObj, s32 nVal);
void BaseAnim_DispatchEventSim5(void* self, s32 nId, f32 flCycle, void* pA, void* pB, void* pNull);
u8 Trace_CheckSpecialSim5(void* self, void* pA, void* pB, s32 nMask, void* pFilter, void* pTrace);
s32 strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)
const char* Entity_GetDebugNameSim5(void* self);
void ErrorMsgSim5(const char* pszFmt, ...);
u8* Part_SortPointsSim5(u8* pColl, void* pView, u8 bA, s32 nZero, u8 bB, s32* pOutCount, void* pOpData, void* pNull);

extern u8* g_pGlobalsSvrSim5;
extern void* g_pScriptEventFnSim5;
extern EntHandleSlotSim2 g_arrEntListSim5[];
extern const char g_szColonSim5[];
extern char g_szDbgSplitBufSim5[256];
extern const char g_szDbgWinNameSim5[];
extern const char g_szDotSim5[];
extern u8 g_RTTI_BaseEntSim5[];
extern u8 g_RTTI_PhysEntSim5[];
extern u32 g_nPlayerTouchWeightOffSim5;
extern IEngineTraceSim5* g_pEngineTraceSim5;
extern const char g_szKeyPrefixASim5[];
extern const char g_szKeyPrefixBSim5[];
extern const char g_szKeyBadCharSim5[];
extern const char g_szKeyErrASim5[];
extern const char g_szKeyErrBSim5[];
extern const char g_szKeyErrCSim5[];
extern const char g_szKeyErrNotFoundSim5[];
extern const char g_szEmptyStrSim5[];
extern char g_szKeyValOutBufSim5[256];
extern const char g_szModeASim5[];
extern const char g_szModeBSim5[];
extern const char g_szModeCSim5[];
extern const char g_szModeDSim5[];
extern const char g_szModeBadErrSim5[];
extern u8* g_pConVarModeASim5;
extern u8* g_pConVarModeBSim5;
extern u8* g_pConVarModeCSim5;
extern u8* g_pConVarModeDSim5;
}

// @decomp va=0x140b279c0 symbol=SQDbg_BreakLoop status=cleaned name=sub_140b279c0 subsys=particles
extern "C" void SQDbg_BreakLoop(u8* self) {
    typedef void (*CbFn)(u8);
    CbFn pfn = *(CbFn*)(*(u8**)(*(u8**)(self + 0xa10) + 0x60) + 0x43a8);
    if (pfn) {
        pfn(1);
    }
    *(u32*)(self + 0xa28) = 4;
    void* hWnd = FindWindowA(0, g_szDbgWinNameSim5);
    if (hWnd) {
        SetForegroundWindow(hWnd);
    }
    while (*(u32*)(self + 0xa28) == 4) {
        if (self[0xa78] != 0) {
            SQDbg_ProcessLoopSim5(self);
        } else {
            *(u32*)(self + 0xa28) = 0;
        }
        Sleep(10);
    }
    CbFn pfn2 = *(CbFn*)(*(u8**)(*(u8**)(self + 0xa10) + 0x60) + 0x43a8);
    if (pfn2) {
        pfn2(0);
    }
}

// @decomp va=0x140b1c6f0 symbol=CParticleCollection_SetFlagB1Recursive status=cleaned name=sub_140b1c6f0 subsys=particles
extern "C" void CParticleCollection_SetFlagB1Recursive(u8* self, f32 flVal, u8 bFlag) {
    *(f32*)(self + 0x7c) = flVal;
    self[0xb1] = bFlag;
    if (bFlag) {
        *(u32*)(self + 0x6f0) &= ~4u;
    }
    for (u8* pChild = *(u8**)(self + 0x1a0); pChild != 0; pChild = *(u8**)(pChild + 0x168)) {
        CParticleCollection_SetFlagB1Recursive(pChild, flVal, bFlag);
    }
}

// @decomp va=0x140bcfac0 symbol=Trace_CheckPointVisible status=cleaned name=sub_140bcfac0 subsys=particles
extern "C" bool Trace_CheckPointVisible(u8* self, u8* pTraceInfo, void* pFilter) {
    if (pTraceInfo[0x39] == 0 && *(f32*)(pTraceInfo + 0x30) > 0.0f) {
        return true;
    }
    if (pTraceInfo[0x38] != 0) {
        return false;
    }
    s32 nMask = ((IEntMaskSim5*)self)->GetTraceMask();
    u8 trA[0x180];
    u8 trB[0x180];
    u8 bHit;
    if (!Trace_CheckSpecialSim5(self, pTraceInfo + 0x10, pTraceInfo + 0x10, nMask, pFilter, trB)) {
        g_pEngineTraceSim5->TraceRay(*(void**)(self + 0x10), pTraceInfo + 0x10, pTraceInfo + 0x10, nMask, pFilter, trA);
        bHit = trA[0x39];
    } else {
        bHit = trB[0x39];
    }
    return bHit == 0;
}



// ============================================================================
// Batch J: Pure-Integer Entity, Model, Physics, Particle List & ConCmd Helpers
// ============================================================================

struct IEntParentSim7
{
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d)
    virtual u8* GetBaseAnimating() = 0; // slot 49 = 0x188
    VPAD4(e)
    virtual s32 LookupAttachment(const char* pszName) = 0; // slot 54 = 0x1b0
};

struct GlobalsEdictSim7
{
    u8 _pad00[0x34];
    s32 m_nMaxClients; // +0x34
    u8 _pad38[0x40];
    u8* m_pEdictData;  // +0x78
};

extern GlobalsEdictSim7* g_pGlobalsEdictSim7;
extern const char g_szUnknownEntSim7[];
extern const char g_szErrNoAnimSim7[];
extern const char g_szErrNoModelSim7[];
extern const char g_szErrNoAttachSim7[];
extern const char g_szErrTransmitSim7[];
extern "C" const char* Ent_GetClassnameSim7(u8* pEnt);
extern "C" void* Anim_GetModelHdrSim7(u8* pAnim);
extern "C" void Ent_WarnSim7(const char* pszFmt, ...);
extern "C" void Ent_DoSetParentSim7(u8* pEnt, u8* pParent, u8 bFlag, u32 nZero, s32 nAttach);

static __forceinline bool IsTransmitFlagSetSim7(u16 nFlags)
{
    if (nFlags & 4) return false;
    if (nFlags & 8) return true;
    if ((nFlags & 0x50) == 0x50) return true;
    return (nFlags & 0xa0) == 0x20;
}

struct IPhysInitEntSim7
{
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD4(e0) VPAD4(e1) VPAD4(e2) VPAD1(f0) VPAD1(f1)
    virtual void PreVPhysicsInit() = 0; // slot 174 = 0x570
};

struct IPhysSpaceSim7
{
    VPAD4(a)
    virtual void AddGeom(void* pGeom) = 0;    // +0x20
    virtual void RemoveGeom(void* pGeom) = 0; // +0x28
};

struct PhysEnvSim7
{
    u8 _pad00[0x08];
    IPhysSpaceSim7* m_pSpaceA; // +0x08
    u8* m_pActiveWorld;        // +0x10
    IPhysSpaceSim7* m_pSpaceB; // +0x18
};

struct IPhysObjSim7
{
    VPAD16(a) VPAD16(b)
    virtual s32 IsCollisionEnabled() = 0; // slot 32 = 0x100
    virtual void EnableCollisions(s32 bEnable) = 0; // slot 33 = 0x108
};

extern PhysEnvSim7* g_pPhysEnvSim7;
extern "C" void* Ent_GetAbsAnglesSim7(u8* pEnt);
extern "C" void* Ent_GetAbsOriginSim7(u8* pEnt);
extern "C" u8* Phys_CreateSolidSim7(u8* pEnt, s32 nModelIdx, void* pOrg, void* pAng, void* pSolid);
extern "C" void DxBody_UnlinkWorldSim7(u8* pBody);
extern "C" void DxBody_WakeUpSim7(u8* pBody);
extern "C" void Ent_SetPhysicsObjSim7(u8* pEnt, u8* pPhysObj);

struct IModelInfoSim7
{
    VPAD1(v0)
    virtual void* GetModel(s32 nIdx) = 0;         // +0x08
    virtual s32 GetModelIndex(const char* s) = 0; // +0x10
    VPAD1(v3) VPAD4(v4) VPAD4(v8)
    virtual s32 GetModelType(void* pMod) = 0;     // +0x60
};

struct IEntModelSim7
{
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d)
    virtual void* GetBaseAnimating() = 0; // slot 49 = 0x188
    VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) VPAD1(i0) VPAD1(i1)
    virtual void* GetBrushModel() = 0;    // slot 80 = 0x280
    virtual void ClearBrushModel() = 0;   // slot 81 = 0x288
};

extern IModelInfoSim7* g_pModelInfoSim7;
extern const char g_szErrPrecacheSim7[];
extern const char g_szErrorMdlSim7[];
extern const char g_szNullStrSim7[];
extern const char g_szErrBadModelTypeSim7[];
extern const char g_szErrMissingModelSim7[];
extern "C" s32 PrecacheModelSim7(const char* pszName);
extern "C" void LogWarnSim7(const char* pszFmt, ...);
extern "C" void Ent_SetModelIndexSim7(u8* pEnt, s32 nIdx);

struct PartLinkNodeSim7
{
    PartLinkNodeSim7* m_pNext; // +0x00
    PartLinkNodeSim7* m_pPrev; // +0x08
    PartLinkNodeSim7** m_pHead;// +0x10
};

struct PartSysMgrHostSim7
{
    u8 _pad00[0x100];
    void* m_pDefTable;
};

extern PartSysMgrHostSim7* g_pPartMgrSim7;
extern "C" u16 PartTbl_FindSim7(void* pTbl, const char* pszName);
extern "C" PartLinkNodeSim7** PartTbl_GetSlotSim7(void* pTbl, u16 nIdx);

struct IAnimSeqDurSim7
{
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d)
    VPAD16(e) VPAD4(f) VPAD1(g0) VPAD1(g1) VPAD1(g2)
    virtual f32 GetSeqDuration(void* pHdr, s32 nSeq) = 0; // slot 279 = 0x8b8
};

extern const char g_szErrBadBodygrpSim7[];
extern "C" void Anim_LockStudioHdrSim7(u8* pEnt);
extern "C" f32 Anim_GetSeqCycleRateImplSim7(u8* pEnt, void* pHdr, s32 nSeq);

static __forceinline u8* Anim_EnsureStudioHdrSim7(u8* pEnt)
{
    if (*(void**)(pEnt + 0xfd8) == 0)
    {
        if (g_pModelInfoSim7->GetModel(*(s16*)(pEnt + 0xde)))
        {
            Anim_LockStudioHdrSim7(pEnt);
        }
    }
    u8* pHdr = *(u8**)(pEnt + 0xfd8);
    if (pHdr && *(void**)(pHdr + 8) != 0)
    {
        return pHdr;
    }
    return 0;
}

// @decomp va=0x140f7d7c0 symbol=AnimState_GetSeqDuration status=cleaned name=CAnimState::GetSeqDuration subsys=particles
extern "C" f32 AnimState_GetSeqDuration(u8* pState)
{
    u8* pEnt = *(u8**)(pState + 0x1c0);
    if (!Anim_EnsureStudioHdrSim7(pEnt))
    {
        return 1.0f;
    }
    u8* pEnt2 = *(u8**)(pState + 0x1c0);
    s32 nSeq = *(s32*)(pEnt2 + 0xfe0);
    u8* pHdr = Anim_EnsureStudioHdrSim7(pEnt2);
    return ((IAnimSeqDurSim7*)pEnt2)->GetSeqDuration(pHdr, nSeq);
}

struct EntSlot48Sim7
{
    void* pEnt;
    u8 _pad08[0x28];
};

extern s32 g_nCmdPlayerIdxSim7;
extern const char g_szEmptyCmdSim7[];
extern EntSlot48Sim7 g_arrEntsSim7[];
extern "C" s32 ConCmd_AtoiSim7(const char* psz);
extern "C" bool Player_HasViewTargetSim7(u8* pPlayer);
extern "C" void Player_ClearViewTargetSim7(u8* pPlayer);
extern "C" void Player_SetViewTargetSim7(u8* pPlayer, void* pEnt);
extern "C" void Player_ApplyViewTargetSim7(u8* pPlayer);
extern "C" void* Item_CreateByNameSim7(const char* pszName);
extern "C" void Player_GiveItemSim7(u8* pPlayer, void* pItem, s32 nFlags);
extern "C" void* Ent_FindByNameSim7(u8* pPlayer, const char* pszName, void* pPrev);
extern "C" void Ent_FireInputSim7(const char* pszParam, s32 nId, void* pEnt, s32 nFlags);

struct ConVarRefSim7
{
    u8 _pad00[0x58];
    const char* m_pszStr; // +0x58
    u8 _pad60[0x0c];
    s32 m_nVal;           // +0x6c
};

extern u32 g_nCvarFlagsASim7;
extern ConVarRefSim7* g_pCvarASim7;
extern u32 g_nCvarFlagsBSim7;
extern ConVarRefSim7* g_pCvarBSim7;
extern ConVarRefSim7* g_pCvarCSim7;
extern const char g_szDefCvarStrSim7[];
extern "C" s32 Ent_LookupActionSim7(const char* pszName);


// ============================================================================
// Physics, Geometry & Joint Math Helpers (Batch K)
// ============================================================================

#include <math.h>
#include <malloc.h>

struct Vec3Sim8 { f32 x, y, z; };
struct Vec4Sim8 { f32 x, y, z, w; };

struct SAABBSim8
{
    f32 minX, minY, minZ; // +0x00, +0x04, +0x08
    f32 maxX, maxY, maxZ; // +0x0c, +0x10, +0x14
};

struct SSphereSim8
{
    f32 x, y, z; // +0x00, +0x04, +0x08
    f32 r;       // +0x0c
};

struct SJointInfo1Sim8
{
    s32 m;    // +0x00
    s32 nub;  // +0x04
};

extern "C" {
f32 Quat_FastAtan2Sim8(const __m128* pXY);
void Joint_CopyHelperSim8(void* pCopy);
}

// @decomp va=0x140f73340 symbol=dxJointLimitMotor_SetParam status=cleaned name=sub_140f73340 subsys=particles
extern "C" void dxJointLimitMotor_SetParam(f32* pLim, s32 nParam, f32 flVal)
{
    switch (nParam)
    {
    case 0: pLim[2] = flVal; break;
    case 1: pLim[3] = flVal; break;
    case 2: pLim[0] = flVal; break;
    case 3:
        if (flVal >= 0.0f) pLim[1] = flVal;
        break;
    case 4:
        if (flVal >= 0.0f && flVal <= 1.0f) pLim[4] = flVal;
        break;
    case 5: pLim[8] = flVal; break;
    case 6: pLim[5] = flVal; break;
    case 7: pLim[6] = flVal; break;
    case 8: pLim[7] = flVal; break;
    }
}

struct SCopy48Sim8 { u8 b[48]; };


// ============================================================================
// ParticleSys, AnimLayer, Bodygroup & Effects Helpers (Batch L)
// ============================================================================

#define SIM9_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define SIM9_CLAMP_CP(cp, cnt) ((0 > SIM9_MIN((cp), (cnt) - 1)) ? 0 : SIM9_MIN((cp), (cnt) - 1))

struct IMemAllocSim9
{
    virtual void _v0() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
};

struct IPartQuerySim9
{
    VPAD16(a) VPAD4(b) VPAD1(c0) VPAD1(c1) VPAD1(c2)
    virtual s32 QueryCP(u8* pColl, s32 nCP, s32 nMax, void* pBuf, void* pArg) = 0; // slot 23 = 0xb8
};

struct IEntPlayerSim9
{
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD4(e) VPAD1(f0)
    virtual u8 IsPlayer() = 0; // slot 93 = 0x2e8
};

struct SPartCPSim9
{
    u8 _pad00[0x50];
    f32 flLastTime;    // +0x50
    f32 flPrevTime;    // +0x54
    s32 nCurCount;     // +0x58
    s32 nPrevCount;    // +0x5c
    void* pCurBuf;     // +0x60
    void* pPrevBuf;    // +0x68
}; // sizeof = 0x70

struct SPartMgrSim9
{
    u8 _pad00[0x1a0];
    IPartQuerySim9* pQuery; // +0x1a0
};

struct SBodyPartSim9
{
    s32 nNameOff;
    s32 nNumModels;
    s32 nBase;
    s32 nModelOff;
}; // sizeof = 0x10

struct SUtlVecU16Sim9
{
    u16* pMem;         // +0x00
    s64 nAlloc;        // +0x08
    s64 nGrow;         // +0x10
    s32 nSize;         // +0x18
};

struct SNetGlobalsSim9
{
    u8 _pad00[0x78];
    u8* pEdictFlags;   // +0x78
};

extern "C" {
extern SNetGlobalsSim9* g_pNetGlobalsSim9;
extern IMemAllocSim9* g_pMemAllocSim9;
extern SPartMgrSim9* g_pPartMgrSim9;
extern const char g_szEmptySim9[];
extern SUtlVecU16Sim9 g_vecEffectEntsSim9;

IMemAllocSim9* CreateGlobalMemAllocSim9();
s32 V_stricmpSim9(const char* a, const char* b);
void Color_ValidateSim9(s32 nColor);
void ScriptErrorFmtSim9(const char* pszFmt, ...);
void AnimLayer_InitSim9(u8* pLayer, s32 nZero);
void BaseEnt_MarkAnimDirtySim9(u8* pEnt, s32 nFlag);
void AnimLayer_SetWeightSim9(u8* pLayer, f32 flWeight);
void BaseAnim_StopLayerSim9(u8* pEnt, s32 nLayer, s32 nMode);
void BaseAnim_ClearLayerSim9(u8* pEnt, s32 nLayer);
void UtlVecU16_GrowSim9(SUtlVecU16Sim9* pVec, s64 nDelta);
void Player_OnEffectsChangedSim9(u8* pEnt);
}

static __forceinline void Ent_MarkEdictFlagSim9(u8* pEnt, short nBit)
{
    u16 nEdict = *(u16*)(pEnt + 0x58);
    if ((s16)nEdict != -1)
    {
        _InterlockedOr16((volatile short*)(g_pNetGlobalsSim9->pEdictFlags + (s64)(s16)nEdict * 2 + 0x40), nBit);
    }
}

static __forceinline IMemAllocSim9* GetMemAllocSim9()
{
    IMemAllocSim9* p = g_pMemAllocSim9;
    if (!p)
    {
        p = CreateGlobalMemAllocSim9();
        g_pMemAllocSim9 = p;
    }
    return p;
}


// ============================================================================
// XML Debug Writer & Surface Properties Loader (Batch M)
// ============================================================================

#include <malloc.h>

struct IBaseFileSysSim10
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void* Open(const char* pName, const char* pMode, const char* pPathId, u32 nFlags) = 0; // +0x10
    virtual void Close(void* hFile) = 0;                                                           // +0x18
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void _v6() = 0;
    virtual size_t Size(void* hFile) = 0;                                                          // +0x38
};

struct IFileSystemFullSim10
{
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD4(e) VPAD4(f)
    virtual s32 ReadEx(void* pDst, s32 nDestSize, size_t nSize, void* hFile) = 0; // slot 60 = 0x1e0
};

struct IPhysSurfParserSim10
{
    virtual void _v0() = 0;
    virtual void ParseSurfaceData(const char* pFileName, const char* pText) = 0; // +0x08
};

extern "C" {
void SQDbg_ResizeXmlBufSim10(void* pVec, size_t nSize);
void SQDbg_SprintfSim10(char* pDst, const char* pFmt, const char* pArg);
void SQDbg_WriteXmlStrSim10(u8* pThis, const char* pStr);
bool SQDbg_FlushXmlBufSim10(u8* pThis, const char* pData, u32 nLen);
void Engine_ErrorSim10(const char* pFmt, ...);
}

