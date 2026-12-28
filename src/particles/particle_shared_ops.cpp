// @decomp-flags /fp:precise
// Shared entity, movement, collision, and physics helper virtual methods.

#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct GlobalVarsStub {
    u8 pad0[0x30];
    f32 m_flFrameTime;
};

#define VPAD1(n) virtual void p_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD16(n) VPAD4(n##_0) VPAD4(n##_1) VPAD4(n##_2) VPAD4(n##_3)
#define VPAD64(n) VPAD16(n##_0) VPAD16(n##_1) VPAD16(n##_2) VPAD16(n##_3)

struct IEngineServerStub {
    VPAD64(a) VPAD64(b) VPAD4(c) VPAD1(d0) VPAD1(d1) VPAD1(d2)
    virtual void SetTimescale(f32 flScale) = 0; // +0x438
};

struct IEntityNotifyStub {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD4(d) VPAD4(e) VPAD4(f) VPAD1(g0) VPAD1(g1)
    virtual void GetWorldPosition(Vec3* pOut, u8 bFlag) = 0; // +0x4f0
};

struct INetworkStateChangedStub {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD16(e) VPAD16(f) VPAD16(g) VPAD1(h0) VPAD1(h1) VPAD1(h2)
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x998
};

extern "C" {
extern GlobalVarsStub* g_pGlobals;
extern IEngineServerStub* g_pEngineServer;
extern u8* g_pWeaponInfoTable;
extern u32 g_nPlayerDataOffset_327;
extern u32 g_nPlayerDataOffset_90;
extern u32 g_nPlayerDataOffset_142;

struct IPlaylistServiceStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) // 0x5a = 90 slots (+0x2d0)
    virtual u8 HasPlaylistVar(const char* pszKey) = 0;                                         // +0x2d0
    virtual const char* GetCurrentPlaylistName() = 0;                                          // +0x2d8
    VPAD4(i) VPAD1(j0) VPAD1(j1) VPAD1(j2)                                                     // 7 slots -> 0x63 (+0x318)
    virtual const char* GetPlaylistVarStringA(const char* a, u8 b, const char* c) = 0;         // +0x318
    VPAD1(k0) VPAD1(k1) VPAD1(k2)                                                              // 3 slots -> 0x67 (+0x338)
    virtual const char* GetPlaylistVarStringB(u8 a, u8 b) = 0;                                 // +0x338
    virtual const char* GetPlaylistVarStringC(const char* a, u8 b, u8 c) = 0;                  // +0x340
};

struct IStringTableStub {
    VPAD4(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1) // 14 slots (+0x70)
    virtual void AddString(const char* pszName) = 0; // +0x70
};

struct IDebugOverlayLineStub {
    VPAD16(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1) // 26 slots (+0xd0)
    virtual void AddLineOverlay(const void* pA, const void* pB, u32 r, u32 g, u32 b, u32 a, u8 bNoDepth, f32 flDuration) = 0; // +0xd0
};

struct IEntityScriptToggleStub {
    VPAD16(a) // 16 slots (+0x80)
    virtual void SetEnabled(u8 bVal) = 0; // +0x80
};

struct IEntityAttachLookupStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1) // 54 = 0x36 slots (+0x1b0)
    virtual s32 LookupAttachment(const char* pszName) = 0;     // +0x1b0
};

struct IFieldChangedStub {
    virtual void OnFieldChanged(void* pField) = 0; // +0x00
};

struct IClientListStub {
    VPAD4(a) // 4 slots (+0x20)
    virtual s32 GetMaxClients() = 0; // +0x20
};

struct ITriggerCheckStub {
    VPAD1(p0)
    virtual u8 IsActive() = 0; // +0x08
};

struct SQVMSharedStub {
    u8 pad0[0x54];
    s32 m_nStackBaseIdx;      // +0x54
    u8* m_pStackBase;         // +0x58
    u8* m_pSharedState;       // +0x60
    u8 pad1[0x10];
    s32 m_nTop;               // +0x78
};

struct IScriptTargetStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d0) // 49 = 0x31 slots (+0x188)
    virtual void* GetScriptObj() = 0;       // +0x188
};

struct IEntSlotProviderSharedStub {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD64(e) VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) VPAD1(h2) // +0xa58
    virtual u8* GetSlotArrayA() = 0; // +0xa58
    virtual u8* GetSlotArrayB() = 0; // +0xa60
};

struct IEntTypeCheckSharedStub {
    VPAD64(a) VPAD16(b) VPAD16(c) VPAD1(d0) VPAD1(d1) // 98 = 0x62 slots (+0x310)
    virtual u8 IsTargetValid() = 0;                    // +0x310
};

struct IPlaylistShared2Stub {
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2) VPAD1(e3) // 92 = 0x5c slots (+0x2e0)
    virtual const char* GetPlaylistVarVal(const char* pszKey) = 0;                // +0x2e0
};

struct IModelInfoSharedStub {
    VPAD1(p0)
    virtual void* GetModel(s32 idx) = 0; // +0x08
};

struct CEntHandleShared {
    void* m_pEntity;
    u32 m_nSerial;
    u32 m_nPad;
    u64 m_nReserved[4];
};

struct CEntTableEntryShared {
    s32 m_nValue;
    u16 m_nSym;
    u16 m_nFlags;
};

struct CPhysSlot48 {
    s32 m_nA;
    s16 m_nB;
    u16 m_nPad0;
    u64 m_nC;
    s32 m_nD;
    u64 m_nE;
    u32 m_nF;
    u32 m_nPad1;
    u64 m_nG;
    u64 m_nH;
    u32 m_nI;
    u32 m_nPad2;
    u64 m_nJ;
};

struct GlobalVarsShared2Stub {
    u8 pad0[0x3c];
    s32 m_nLoadType;
};

extern IPlaylistServiceStub* g_pPlaylistService;
extern IPlaylistShared2Stub* g_pPlaylistShared2;
extern IModelInfoSharedStub* g_pModelInfoShared;
extern GlobalVarsShared2Stub* g_pGlobalsShared2;
extern CEntHandleShared g_arrEntListShared[];
extern u32 g_nRingBufIdx;
extern char g_arrRingBufs[3][0x100];
extern const char g_szSlotVecBoundsWarn[];
extern s32 g_arrDirtyEntHandles[0x4100];
extern u16 g_arrDirtyEntFlags[0x4100];
extern u16 g_nDirtyEntCount;
extern u64 g_nDirtyEntState0;
extern u32 g_nDirtyEntState1;
extern u32 (*g_pfnGetCurrentThreadIdShared)();
extern u8 g_DefaultSQObj[];
extern const char g_szNegResizeErr[];
extern const char g_szArrayInsertErr[];
extern void* g_pScriptVMShared;
extern const char g_szNullTargetErr[];
extern const char g_szNullScriptObjWarn[];
extern void* g_pRenderModelsInitTarget;
extern u8 g_RenderModelsInitFn[];
extern u8** g_pPlaylistStatEntries;
extern s32 g_nPlaylistStatCount;
extern const char g_szPlaylistStatBoundsWarn[];
extern CEntTableEntryShared* g_pEntTableEntriesShared;
extern u8 g_EntSymbolMapShared[];
extern u8 g_bEntityLinksLocked;
extern const char g_szEntityLinksLockedWarn[];
extern const char g_szLinkAC0Warn[];
extern const char g_szLinkAC4Warn[];
extern u8* g_pPhysWorldPtr;
extern const char g_szSlot3BoundsWarn[];
extern const char g_szSlot9BoundsWarn[];
extern u8* g_pGlobalEntTablePtr;
extern u32 g_nHullMinsOffA;
extern u32 g_nHullMaxsOffA;
extern u32 g_nHullBaseOff;
extern u8* g_pParticlePoolMgr;
extern const char g_szPlaylistFlag1Key[];
extern const char g_szNoStudioHdrSharedWarn[];
extern const char g_szNoParentSharedWarn[];
extern const char g_szEventKeyA[];
extern const char g_szEventKeyB[];
extern const char g_szClientNullWarn[];
extern const char g_szClientBadValWarn[];
extern const char g_szClientBadIdWarn[];

void CParticleCollection_GetCPDir(void* pColl, s32 nCP, u8 bFlag, Vec3* pOut);
void VectorVectorsShared(const Vec3* pFwd, Vec3* pRight, Vec3* pUp);
void CParticleCollection_SetCPOrientation(void* pColl, s32 nCP, const Vec3* pFwd, const Vec3* pRight, const Vec3* pUp);
const char* SQType_GetBuiltinName(s32 nType);
void SQType_FormatCustom(void* self, char* pDst, u32 nSize);
u8 Playlist_GetOverrideBoolShared(const char* a, const char* b, u8 c);
void CStudioHdr_ComputePose(void* pHdr, void* pSeqDesc, s32 nSeq, void* pPose);
void SpinLock_AcquireWriteSlow(void* pLock);
void SpinLock_AcquireReadSlow(void* pLock);
u16* SymbolMap_InsertShared(void* pMap, u16* pOut, const char* pszKey);
void* SQ_GetScriptFieldPtr(SQVMSharedStub* v, s32 nType, s32 nFlag);
void SQ_PushIntShared(SQVMSharedStub* v, s32 nVal);
void SQ_PushFloatShared(SQVMSharedStub* v, f32 flVal);
void SQ_PushVecShared(SQVMSharedStub* v, const void* pVec);
void SQ_PushStrAShared(SQVMSharedStub* v, const char* pszStr, s32 nLen);
void SQ_PushStrBShared(SQVMSharedStub* v, const char* pszStr, s32 nLen);
u8 CEntity_ValidateWeaponSlot(void* pSlotMgr, void* pEnt);
s32 SQ_ThrowErrorShared(SQVMSharedStub* v, const char* pszErr);
void SQArray_ResizeInternal(void* pArr, s32 nNewSize, void* pFill);
void SQArray_ShrinkInternal(void* self);
s32 dxSweepSpace_ProcessEntry(void* pGeom, void* pOut);
void SQ_RaiseScriptErrorShared(void* pVM, const char* pszErr);
void CPlayer_SetScriptTargetInternal(void* self, void* pObj);
u8 ParticleTask_TryDispatch(void* pFn, void* a2, s64 a3, void* a4);
void ParticleTask_Queue(void* pFn, void* a2, s64 a3, void* a4, void* a5, u8 bFlag);
u16* SymbolMap_FindOrAddShared(void* pMap, u16* pOut, const char* pszKey);
void CUtlVector_GrowShared(void* pVec, s32 nCur, s32 nDelta);
u8 SQArray_InsertInternal(void* pArr, s32 nIdx, void* pObj);
s32 CSymbolMap_FindShared(void* pMap, const char* pszKey);
u32 EntityLink_LookupNext(u32 nIdx);
void* EntityLink_ResolvePtr(u32 nIdx);
u8 TraceFilter_CheckBaseShared(void* pEnt, void* pIgnore, void* pExtra, u32 nMask, u32 nGroup);
void* CBaseEntity_GetObjInternal(void* pEnt);
void CBaseAnimating_LockStudioHdrShared(void* self);
s32 CStudioHdr_LookupSeqShared(void* pHdr, const char* pszName);
const char* KeyValues_GetStrShared(void* pKV, const char* pszKey);
extern IStringTableStub* g_pStringTable;
extern IDebugOverlayLineStub* g_pDebugOverlayLine;
extern IEntityScriptToggleStub* g_pScriptToggle;
extern IClientListStub* g_pClientList;
extern s32 g_nPlaylistHistoryIdx;
extern char g_arrPlaylistNames[100][0x284];
extern u8 g_arrPlaylistRecords[100][0x284];
extern s32 g_arrPlaylistValues[100][0xa1];
extern const char g_szEmptyStrShared[];
extern const char g_szPlaylistWarnA[];
extern const char g_szPlaylistWarnB[];
extern const char g_szPlaylistWarnC[];
extern const char g_szHistoryNegWarn[];
extern const char g_szAttachName1[];
extern const char g_szAttachName2[];
extern const char g_szSlotBoundsWarn[];
extern const char g_szStateWarn[];
extern const char* g_arrStateNames[];
extern const char g_szRangeWarnA[];
extern const char g_szRangeWarnB[];
extern const char g_szRangeWarnC[];
extern const char g_szRangeWarnD[];
extern const char g_szClientRangeWarn[];
extern const char g_szSQPrintFmt[];
extern u8 g_bPhysTableInit;
extern u8 g_arrPhysTable[3][0x10];
extern u8 g_arrPartitionLocks[64];
extern u8 g_PartitionMutex;
extern void (*g_pfnEnterLock)(void* pMutex);
extern void* g_vtable_TraceFilterA;
extern void* g_vtable_TraceFilterB;

void GameMovement_BuildTraceFilter(void* pPlayer, void* pMoveData, void* pFilterOut);
void GameMovement_TracePlayerBBox(void* pFilter, void* pStart, void* pEnd, f32 flExtra, void* pTrace, u8 bFlag, void* pZero1, void* pZero2);
void CCollisionProperty_SetSolid(void* pColl, s32 nSolid);
void CCollisionProperty_SetSolidFlags(void* pColl, u32 nFlags);
void CCollisionProperty_CalcWorldCenter(void* pColl, Vec3* pOut);
void CGameMovement_CheckStuckHelper(void* pPlayer, void* pMoveData, f32 flFrameTime);
void CBaseEntity_ComputeAbsPos(void* self, Vec3* pOut);
void CPlayer_ComputeEyePos(void* self, Vec3* pOut);
void* MemsetZero(void* dst, s32 val, u64 size);
void CSaveRestore_RegisterBlock(void* pHandler, void* pInterface);
void V_strncpy_Shared(char* dst, const char* src, s32 maxLen);
u8* SQ_EmitAstNodeShared(void* self, void* pNode);
void* SQ_ReallocShared(void* pMem, u32 oldSize, u32 newSize, u32 tag);
s32 SQ_CallMethod(void* v, s32 nParams, s32 bRetVal, s32 bRaiseErr);
s32 SQ_OpHelperA(void* v, s32 arg);
s32 SQ_OpHelperB(void* v, s32 arg);
s32 SQ_OpHelperC(void* v);
s32 SQ_OpHelperD(void* v);
s32 SQ_OpHelperE(void* v);
s32 SQ_OpHelperF(void* v);
s32 SQ_OpHelperG(void* v, s32 arg);
void SQArray_ResizeZero(void* pVec, s32 nNewSize, void* pFill);
void SQArray_Finalize(void* self);
void DevWarning_Shared(const char* fmt, ...);
u8 Playlist_HasKey(const char* pszKey, u8 bFlag);
void SQ_PushBoolShared(SQVMSharedStub* v, u8 bVal);
void SQ_RaiseErrorShared(void* pShared, SQVMSharedStub* v);
void Playlist_SetKeyVal(s32 idx, const char* a, const char* b);
u8 CBaseGrenade_CanBounce(void* self);
void CBaseEntity_SetMoveTypeShared(void* self, s32 nType, s32 nFlags);
void CBaseGrenade_OnDetonate(void* self);
u8* CBaseEntity_GetWeaponData(void* self);
s32 CEntity_GetSlotValueA(void* self, s32 slot);
s32 CEntity_GetSlotValueB(void* self, s32 slot);
void CEntity_HandleSlotC(void* self, s32 slot);
u8 CClientMgr_SendEvent(void* self, s32 a, s32 b);
s32 SQ_ToString(SQVMSharedStub* v, s32 idx, s32 bFlag, s32* pLen, const char** ppStr);
void StdString_Destroy(void* pStr);
void OperatorDeleteSized(void* pMem, u64 size);
void dxSweepSpace_UnlinkBroadphase(void* pSpace, void* pGeomId);
void dxSpace_DirtyBounds(void* pSpace);
}

// @decomp va=0x140ba3a10 symbol=CGameMovement_vfunc_16 status=cleaned name=CGameMovement::vfunc_16 subsys=particles
extern "C" void CGameMovement_vfunc_16(u8* self, void* pStart, void* pEnd, f32 flExtra, void* pTrace) {
    u8 filterBuf[0x60];
    GameMovement_BuildTraceFilter(*(void**)(self + 8), *(void**)(self + 0x478), filterBuf);
    GameMovement_TracePlayerBBox(filterBuf, pStart, pEnd, flExtra, pTrace, 1, 0, 0);
}

// @decomp va=0x140bbed80 symbol=CGameTimescale_vfunc_1 status=cleaned name=CGameTimescale::vfunc_1 subsys=particles
extern "C" bool CGameTimescale_vfunc_1(u8* self) {
    *(u32*)(self + 0x24) = 0;
    *(u64*)(self + 0x2c) = 0;
    *(f32*)(self + 0x18) = 1.0f;
    *(u64*)(self + 0x1c) = 0x3f800000ULL;
    g_pEngineServer->SetTimescale(1.0f);
    return true;
}

// @decomp va=0x140b86c60 symbol=CEntityBlocker_vfunc_23 status=cleaned name=CEntityBlocker::vfunc_23 subsys=particles
extern "C" void CEntityBlocker_vfunc_23(u8* self) {
    u8* pColl = self + 0x328;
    CCollisionProperty_SetSolid(pColl, 2);
    CCollisionProperty_SetSolidFlags(pColl, *(u32*)(pColl + 0x28) | 1u);
}

// @decomp va=0x140acd9c0 symbol=shared_vfunc_acd9c0 status=cleaned name=shared_vfunc_acd9c0 subsys=particles
extern "C" void shared_vfunc_acd9c0(void* self, u8* pDst, const u8* pSrc) {
    *(u32*)(pDst + 0x70) = *(const u32*)(pSrc + 0x0);
    *(u32*)(pDst + 0x74) = *(const u32*)(pSrc + 0x4);
    *(u32*)(pDst + 0x78) = *(const u32*)(pSrc + 0x8);
    *(u32*)(pDst + 0x7c) = *(const u32*)(pSrc + 0xc);
    pDst[0x80] = pSrc[0x10];
}

// @decomp va=0x140ac2b60 symbol=shared_vfunc_ac2b60 status=cleaned name=shared_vfunc_ac2b60 subsys=particles
extern "C" void shared_vfunc_ac2b60(void* self, u8* pDst, const u8* pSrc) {
    struct Copy28 { u32 d[7]; };
    *(Copy28*)(pDst + 0x78) = *(const Copy28*)pSrc;
}

// @decomp va=0x140b3fd10 symbol=shared_vfunc_b3fd10 status=cleaned name=shared_vfunc_b3fd10 subsys=particles
extern "C" bool shared_vfunc_b3fd10(u8* self) {
    s64 idx = *(s32*)(self + 0x5b40);
    return g_pWeaponInfoTable[idx * 0x1e10 + 0x1a0] != 0;
}

// @decomp va=0x140bcfd60 symbol=shared_vfunc_bcfd60 status=cleaned name=shared_vfunc_bcfd60 subsys=particles
extern "C" void shared_vfunc_bcfd60(u8* self, u8 bSet) {
    u32 flags = *(u32*)(self + 0x230);
    if (bSet) {
        flags |= (1u << 8);
    } else {
        flags &= ~(1u << 8);
    }
    *(u32*)(self + 0x230) = flags;
}

// @decomp va=0x140ac2f00 symbol=shared_vfunc_ac2f00 status=cleaned name=shared_vfunc_ac2f00 subsys=particles
extern "C" void shared_vfunc_ac2f00(void* self, u8* pDst, const u8* pSrc) {
    struct Copy36 { u32 d[9]; };
    *(Copy36*)(pDst + 0x78) = *(const Copy36*)pSrc;
}

// @decomp va=0x140acae60 symbol=shared_vfunc_acae60 status=cleaned name=shared_vfunc_acae60 subsys=particles
extern "C" void shared_vfunc_acae60(void* self, u8* pDst, const u8* pSrc) {
    struct Copy36 { u32 d[9]; };
    *(Copy36*)(pDst + 0x70) = *(const Copy36*)pSrc;
}

// @decomp va=0x140b3fcf0 symbol=shared_vfunc_b3fcf0 status=cleaned name=shared_vfunc_b3fcf0 subsys=particles
extern "C" u8 shared_vfunc_b3fcf0(u8* self) {
    s64 idx = *(s32*)(self + 0x5b40);
    return g_pWeaponInfoTable[idx * 0x1e10 + 0xa08];
}

// @decomp va=0x140b59bf0 symbol=shared_vfunc_b59bf0 status=cleaned name=shared_vfunc_b59bf0 subsys=particles
extern "C" Vec3* shared_vfunc_b59bf0(u8* self, Vec3* pOut) {
    CCollisionProperty_CalcWorldCenter(self + 0x328, pOut);
    return pOut;
}

// @decomp va=0x140b61fb0 symbol=shared_vfunc_b61fb0 status=cleaned name=shared_vfunc_b61fb0 subsys=particles
extern "C" Vec3* shared_vfunc_b61fb0(IEntityNotifyStub* self, Vec3* pOut) {
    self->GetWorldPosition(pOut, 0);
    return pOut;
}

// @decomp va=0x140b8ab20 symbol=CGameMovement_vfunc_11 status=cleaned name=CGameMovement::vfunc_11 subsys=particles
extern "C" void CGameMovement_vfunc_11(u8* self, void* pPlayer) {
    CGameMovement_CheckStuckHelper(pPlayer, self + 0x478, g_pGlobals->m_flFrameTime);
}



// @decomp va=0x140acabf0 symbol=shared_vfunc_acabf0 status=cleaned name=shared_vfunc_acabf0 subsys=particles
extern "C" void shared_vfunc_acabf0(void* self, u8* pDst, const u8* pSrc) {
    struct Copy24 { u32 d[6]; };
    *(Copy24*)(pDst + 0x70) = *(const Copy24*)pSrc;
}

// @decomp va=0x140b59b10 symbol=shared_vfunc_b59b10 status=cleaned name=shared_vfunc_b59b10 subsys=particles
extern "C" Vec3* shared_vfunc_b59b10(void* self, Vec3* pOut) {
    CBaseEntity_ComputeAbsPos(self, pOut);
    return pOut;
}

// @decomp va=0x140bd5da0 symbol=CPhysObjSaveRestoreOps_vfunc_3 status=cleaned name=CPhysObjSaveRestoreOps::vfunc_3 subsys=particles
extern "C" void CPhysObjSaveRestoreOps_vfunc_3(void* self, u8* pFieldInfo) {
    u8* pDesc = *(u8**)(pFieldInfo + 0x10);
    MemsetZero(*(void**)pFieldInfo, 0, (u64)(*(u16*)(pDesc + 0x14)) << 3);
}

// @decomp va=0x140be0b80 symbol=CPlayer_vfunc_151 status=cleaned name=CPlayer::vfunc_151 subsys=particles
extern "C" Vec3* CPlayer_vfunc_151(void* self, Vec3* pOut) {
    CPlayer_ComputeEyePos(self, pOut);
    return pOut;
}

// @decomp va=0x140ac38f0 symbol=shared_vfunc_ac38f0 status=cleaned name=shared_vfunc_ac38f0 subsys=particles
extern "C" void shared_vfunc_ac38f0(void* self, u8* pDst, const u8* pSrc) {
    *(Vec3*)(pDst + 0x78) = *(const Vec3*)pSrc;
}

// @decomp va=0x140acafa0 symbol=shared_vfunc_acafa0 status=cleaned name=shared_vfunc_acafa0 subsys=particles
extern "C" void shared_vfunc_acafa0(void* self, u8* pDst, const u8* pSrc) {
    struct Copy32 { u32 d[8]; };
    *(Copy32*)(pDst + 0x70) = *(const Copy32*)pSrc;
}

// @decomp va=0x140b72e40 symbol=CCollisionProperty_vfunc_30 status=cleaned name=CCollisionProperty::vfunc_30 subsys=particles
extern "C" f32 CCollisionProperty_vfunc_30(u8* self) {
    u8* pEnt = *(u8**)(self + 8);
    return *(f32*)(pEnt + 0xd18) + *(f32*)(pEnt + 0xd14);
}

// @decomp va=0x140ae5440 symbol=shared_vfunc_ae5440 status=cleaned name=shared_vfunc_ae5440 subsys=particles
extern "C" void shared_vfunc_ae5440(void* self, u8* pDst, const u8* pSrc) {
    struct Copy20 { u32 d[5]; };
    *(Copy20*)(pDst + 0x70) = *(const Copy20*)pSrc;
}

// @decomp va=0x140acd880 symbol=shared_vfunc_acd880 status=cleaned name=shared_vfunc_acd880 subsys=particles
extern "C" void shared_vfunc_acd880(void* self, u8* pDst, const u8* pSrc) {
    *(Vec3*)(pDst + 0x70) = *(const Vec3*)pSrc;
}

// @decomp va=0x140bd4810 symbol=CPhysSaveRestoreBlockHandler_vfunc_5 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_5 subsys=particles
extern "C" void CPhysSaveRestoreBlockHandler_vfunc_5(u8* self) {
    CSaveRestore_RegisterBlock(self, self ? (self + 0x10) : 0);
}

// @decomp va=0x140be0400 symbol=CPlayer_vfunc_327 status=cleaned name=CPlayer::vfunc_327 subsys=particles
extern "C" u64 CPlayer_vfunc_327(u8* self) {
    return *(u64*)(*(u8**)(self + 0x5f08) + g_nPlayerDataOffset_327);
}

// @decomp va=0x140bf2990 symbol=CPlayer_vfunc_90 status=cleaned name=CPlayer::vfunc_90 subsys=particles
extern "C" u8 CPlayer_vfunc_90(u8* self) {
    return *(*(u8**)(self + 0x5f08) + g_nPlayerDataOffset_90);
}

// @decomp va=0x140f50b00 symbol=CNPC_Bullseye_vfunc_29 status=cleaned name=CNPC_Bullseye::vfunc_29 subsys=particles
extern "C" void CNPC_Bullseye_vfunc_29(u8* self) {
    self[0x66ac] = (*(u32*)(self + 0x5b4) >> 0x14) & 1;
}

// @decomp va=0x140be04e0 symbol=CPlayer_vfunc_142 status=cleaned name=CPlayer::vfunc_142 subsys=particles
extern "C" u32 CPlayer_vfunc_142(u8* self) {
    return *(u32*)(*(u8**)(self + 0x5f08) + g_nPlayerDataOffset_142);
}

// @decomp va=0x140b44750 symbol=shared_vfunc_b44750 status=cleaned name=shared_vfunc_b44750 subsys=particles
extern "C" void shared_vfunc_b44750(u8* self, u32 bit) {
    *(u32*)(self + 0xd8) |= (1u << bit);
}

// @decomp va=0x140bd4590 symbol=CPhysSaveRestoreBlockHandler_vfunc_1 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_1 subsys=particles
extern "C" void CPhysSaveRestoreBlockHandler_vfunc_1(u8* self) {
    *(u32*)(self + 0x108) = 0;
    *(u64*)(self + 0x110) = 0;
}

// @decomp va=0x140b44780 symbol=shared_vfunc_b44780 status=cleaned name=shared_vfunc_b44780 subsys=particles
extern "C" void shared_vfunc_b44780(u8* self, u32 val) {
    u32* pVar = (u32*)(self + 0x88);
    if (*pVar != val) {
        INetworkStateChangedStub* pEnt = (INetworkStateChangedStub*)((u8*)pVar - 0x1278);
        pEnt->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140bb51a0 symbol=Playlist_RecordName status=cleaned name=sub_140bb51a0 subsys=particles
extern "C" void Playlist_RecordName(const char* pszName) {
    g_pStringTable->AddString(pszName);
    char* pDst = g_arrPlaylistNames[g_nPlaylistHistoryIdx];
    V_strncpy_Shared(pDst, pszName, 0x41);
    pDst[0x40] = 0;
}

// @decomp va=0x140b35820 symbol=SQ_BuildUnaryAstNode status=cleaned name=sub_140b35820 subsys=particles
extern "C" u8* SQ_BuildUnaryAstNode(u8* self, void* pChild) {
    u8* pNode = *(u8**)(self + 0x4208) + 0x40000;
    *(u32*)pNode = 6;
    u8* pRes = SQ_EmitAstNodeShared(self, pChild);
    *(s32*)(pNode + 0xc) = (s32)((pRes - pNode) >> 4);
    return SQ_EmitAstNodeShared(self, pNode);
}

// @decomp va=0x140b242d0 symbol=SQVectorObj_Reserve status=cleaned name=sub_140b242d0 subsys=particles
extern "C" void SQVectorObj_Reserve(u8* self, u32 nNewCap) {
    u32 cap = nNewCap ? nNewCap : 4u;
    *(void**)(self + 8) = SQ_ReallocShared(*(void**)(self + 8), *(u32*)(self + 0x14) << 4, cap << 4, *(u32*)self);
    *(u32*)(self + 0x14) = cap;
}

// @decomp va=0x140b1f790 symbol=SQ_Base_OpG status=cleaned name=sub_140b1f790 subsys=particles
extern "C" s32 SQ_Base_OpG(void* v) {
    SQ_OpHelperG(v, 1);
    return 1;
}

// @decomp va=0x140b59ef0 symbol=CBaseEntity_SetFlag25 status=cleaned name=sub_140b59ef0 subsys=particles
extern "C" void CBaseEntity_SetFlag25(u8* self, u8 bClear) {
    u32 flags = *(u32*)(self + 0x230);
    if (bClear) {
        flags &= ~(1u << 0x19);
    } else {
        flags |= (1u << 0x19);
    }
    *(u32*)(self + 0x230) = flags;
}

// @decomp va=0x140b1d740 symbol=SQArray_ResizeAndFinalize status=cleaned name=sub_140b1d740 subsys=particles
extern "C" void SQArray_ResizeAndFinalize(u8* self, s32 nNewSize, void* pFill) {
    SQArray_ResizeZero(self + 0x40, nNewSize, pFill);
    SQArray_Finalize(self);
}

// @decomp va=0x140b3d8b0 symbol=CWeapon_GetInfoFlagA09 status=cleaned name=sub_140b3d8b0 subsys=particles
extern "C" u8 CWeapon_GetInfoFlagA09(u8* self) {
    s64 idx = *(s32*)(self + 0x5b40);
    return g_pWeaponInfoTable[idx * 0x1e10 + 0xa09];
}

// @decomp va=0x140b3fcd0 symbol=CWeapon_GetInfoEntry status=cleaned name=sub_140b3fcd0 subsys=particles
extern "C" u8* CWeapon_GetInfoEntry(u8* self) {
    s64 idx = *(s32*)(self + 0x5b40);
    return g_pWeaponInfoTable + idx * 0x1e10;
}

// @decomp va=0x140b2b860 symbol=SQTable_GetFieldPtr status=cleaned name=sub_140b2b860 subsys=particles
extern "C" u8* SQTable_GetFieldPtr(u8* self, s32 idx) {
    u8* pDesc = *(u8**)(self + 8);
    s64 off = *(s16*)(pDesc + (s64)idx * 2 + 6);
    return self + (off << 4);
}

// @decomp va=0x140bb5af0 symbol=Playlist_GetHistoryRecord status=cleaned name=sub_140bb5af0 subsys=particles
extern "C" u8* Playlist_GetHistoryRecord(s32 nBack) {
    if (nBack < 0) {
        DevWarning_Shared(g_szHistoryNegWarn, nBack);
    }
    u32 idx = (u32)(g_nPlaylistHistoryIdx - nBack + 100) % 100u;
    return g_arrPlaylistRecords[idx];
}

// @decomp va=0x140bb5b50 symbol=Playlist_GetHistoryName status=cleaned name=sub_140bb5b50 subsys=particles
extern "C" char* Playlist_GetHistoryName(s32 nBack) {
    if (nBack < 0) {
        DevWarning_Shared(g_szHistoryNegWarn, nBack);
    }
    u32 idx = (u32)(g_nPlaylistHistoryIdx - nBack + 100) % 100u;
    return g_arrPlaylistNames[idx];
}

// @decomp va=0x140bc9b20 symbol=SQ_Playlist_SetKeyVal status=cleaned name=sub_140bc9b20 subsys=particles
extern "C" s32 SQ_Playlist_SetKeyVal(SQVMSharedStub* v) {
    u8* pBase = v->m_pStackBase;
    s32 idx = (*(u32*)(pBase + 0x10) == 0x5000002u) ? *(s32*)(pBase + 0x18) : (s32)(*(f32*)(pBase + 0x18));
    Playlist_SetKeyVal(idx, *(const char**)(pBase + 0x28) + 0x40, *(const char**)(pBase + 0x38) + 0x40);
    u8* pShared = v->m_pSharedState;
    if (*(s32*)(pShared + 0x4438) == 0) {
        return 0;
    }
    SQ_RaiseErrorShared(*(void**)(pShared + 0x4428), v);
    return -1;
}

// @decomp va=0x140be7950 symbol=CPlayer_SetNetByte5CC4 status=cleaned name=sub_140be7950 subsys=particles
extern "C" void CPlayer_SetNetByte5CC4(u8* self, u8 val) {
    u8* pVar = self + 0x5cc4;
    if (*pVar != val) {
        ((IFieldChangedStub*)(pVar - 0x234))->OnFieldChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140be7990 symbol=CPlayer_SetNetByte5CC5 status=cleaned name=sub_140be7990 subsys=particles
extern "C" void CPlayer_SetNetByte5CC5(u8* self, u8 val) {
    u8* pVar = self + 0x5cc5;
    if (*pVar != val) {
        ((IFieldChangedStub*)(pVar - 0x235))->OnFieldChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140bf31c0 symbol=CPlayer_SetNetByte6ECD status=cleaned name=sub_140bf31c0 subsys=particles
extern "C" void CPlayer_SetNetByte6ECD(u8* self, u8 val) {
    u8* pVar = self + 0x6ecd;
    if (*pVar != val) {
        ((IFieldChangedStub*)(pVar - 0xd))->OnFieldChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140f44db0 symbol=PhysPool_EncodeHandle status=cleaned name=sub_140f44db0 subsys=particles
extern "C" u32 PhysPool_EncodeHandle(u8* self, u8* pItem) {
    if (!pItem) {
        return 0;
    }
    u32 shift = *(u32*)(self + 0x88);
    u32 idx = (u32)((pItem - *(u8**)(self + 0x10)) >> 7) << shift;
    u32 gen = *(u32*)pItem << (*(u32*)(self + 0x84) + shift);
    return idx | gen;
}

// @decomp va=0x140b53040 symbol=CEntity_CheckSlotA status=cleaned name=sub_140b53040 subsys=particles
extern "C" s32 CEntity_CheckSlotA(void* self, u32 nSlot) {
    if (nSlot >= 3) {
        DevWarning_Shared(g_szRangeWarnA, nSlot);
        return 0;
    }
    return CEntity_GetSlotValueA(self, (s32)nSlot);
}

// @decomp va=0x140b53390 symbol=CEntity_CheckSlotB status=cleaned name=sub_140b53390 subsys=particles
extern "C" s32 CEntity_CheckSlotB(void* self, u32 nSlot) {
    if (nSlot >= 3) {
        DevWarning_Shared(g_szRangeWarnB, nSlot);
        return 0;
    }
    return CEntity_GetSlotValueB(self, (s32)nSlot);
}

// @decomp va=0x140b54380 symbol=shared_vfunc_b54380 status=cleaned name=shared_vfunc_b54380 subsys=particles
extern "C" void shared_vfunc_b54380(void* self, u32 nSlot) {
    if (nSlot >= 3) {
        DevWarning_Shared(g_szRangeWarnC, nSlot);
        return;
    }
    CEntity_HandleSlotC(self, (s32)nSlot);
}

// @decomp va=0x140bd5df0 symbol=PhysSave_GetTableEntry status=cleaned name=sub_140bd5df0 subsys=particles
extern "C" u8* PhysSave_GetTableEntry(s32 idx) {
    if (!g_bPhysTableInit) {
        g_bPhysTableInit = 1;
        *(u32*)(g_arrPhysTable[0] + 8) = 0;
        *(u32*)(g_arrPhysTable[1] + 8) = 1;
        *(u32*)(g_arrPhysTable[2] + 8) = 2;
    }
    return g_arrPhysTable[idx];
}

// @decomp va=0x140b803f0 symbol=CClientMgr_CheckAndSend status=cleaned name=sub_140b803f0 subsys=particles
extern "C" u8 CClientMgr_CheckAndSend(void* self, s32 nClient, s32 a, s32 b) {
    if (nClient < 0 || nClient > g_pClientList->GetMaxClients()) {
        DevWarning_Shared(g_szClientRangeWarn, nClient);
        return 0;
    }
    return CClientMgr_SendEvent(self, a, b);
}

// @decomp va=0x140b5d5e0 symbol=CBaseEntity_SetTriggerCallback status=cleaned name=sub_140b5d5e0 subsys=particles
extern "C" void CBaseEntity_SetTriggerCallback(u8* self, ITriggerCheckStub* pCb) {
    *(ITriggerCheckStub**)(self + 0x3b8) = pCb;
    CCollisionProperty_SetSolidFlags(self + 0x328, *(u32*)(self + 0x350) & ~(1u << 0xb));
    ITriggerCheckStub* pCur = *(ITriggerCheckStub**)(self + 0x3b8);
    if (pCur && pCur->IsActive()) {
        CCollisionProperty_SetSolidFlags(self + 0x328, *(u32*)(self + 0x350) | (1u << 0xb));
    }
}

// @decomp va=0x140bf56f0 symbol=CPlayer_SetScriptTarget status=cleaned name=sub_140bf56f0 subsys=particles
extern "C" void CPlayer_SetScriptTarget(void* self, IScriptTargetStub* pTarget) {
    if (!pTarget) {
        SQ_RaiseScriptErrorShared(g_pScriptVMShared, g_szNullTargetErr);
        return;
    }
    void* pObj = pTarget->GetScriptObj();
    if (!pObj) {
        DevWarning_Shared(g_szNullScriptObjWarn);
        return;
    }
    CPlayer_SetScriptTargetInternal(self, pObj);
}

// @decomp va=0x140b2a240 symbol=RBTree_RotateLeftPtr status=cleaned name=sub_140b2a240 subsys=particles
extern "C" void RBTree_RotateLeftPtr(u8** self, u8* pX) {
    u8* pY = *(u8**)(pX + 0x10);
    *(u8**)(pX + 0x10) = *(u8**)pY;
    if (!(*(u8**)pY)[0x19]) {
        *(u8**)(*(u8**)pY + 8) = pX;
    }
    *(u8**)(pY + 8) = *(u8**)(pX + 8);
    if (pX == *(u8**)(*self + 8)) {
        *(u8**)(*self + 8) = pY;
    } else if (pX == **(u8***)(pX + 8)) {
        **(u8***)(pX + 8) = pY;
    } else {
        *(u8**)(*(u8**)(pX + 8) + 0x10) = pY;
    }
    *(u8**)pY = pX;
    *(u8**)(pX + 8) = pY;
}

// @decomp va=0x140b48740 symbol=CBaseAnimating_LookupSeqChecked status=cleaned name=sub_140b48740 subsys=particles
extern "C" s32 CBaseAnimating_LookupSeqChecked(u8* self, const char* pszName) {
    if (!*(void**)(self + 0xfd8)) {
        if (g_pModelInfoShared->GetModel(*(s16*)(self + 0xde))) {
            CBaseAnimating_LockStudioHdrShared(self);
        }
    }
    u8* pHdr = *(u8**)(self + 0xfd8);
    if (!pHdr || !*(void**)(pHdr + 8)) {
        pHdr = 0;
        DevWarning_Shared(g_szNoStudioHdrSharedWarn);
    }
    return CStudioHdr_LookupSeqShared(pHdr, pszName);
}

// @decomp va=0x140bbec40 symbol=CGameEvent_CacheStrings status=cleaned name=sub_140bbec40 subsys=particles
extern "C" void CGameEvent_CacheStrings(u8* self) {
    const char* pszA = KeyValues_GetStrShared(self + 8, g_szEventKeyA);
    *(const char**)(self + 0x40) = (pszA && *pszA) ? pszA : 0;
    const char* pszB = KeyValues_GetStrShared(self + 8, g_szEventKeyB);
    *(const char**)(self + 0x48) = (pszB && *pszB) ? pszB : 0;
}


// --- Zero-Branch Particle Operators, Entity Accessors & Command Dispatch ---

struct Vec3Sh {
    f32 x, y, z;
};

struct Vec4Sh {
    f32 x, y, z, w;
};

struct IEntPosShStub {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD4(e) VPAD4(f) // 168 slots (+0x540)
    virtual Vec3Sh* GetCenterPos(Vec3Sh* pOut) = 0;            // +0x540
    VPAD16(g) VPAD1(h0) VPAD1(h1) VPAD1(h2)                    // 19 slots -> 188 (+0x5e0)
    virtual f32 GetZOffset() = 0;                              // +0x5e0
};

struct ISaveRestoreIOShStub {
    VPAD1(p0) VPAD1(p1)
    virtual void WriteFields(void* pObj, void* pDesc) = 0; // +0x10
    VPAD4(a) VPAD4(b) VPAD1(c0) VPAD1(c1)                  // 10 slots -> 13 (+0x68)
    virtual u16 ReadShort() = 0;                            // +0x68
};

struct ITimeScaleMgrShStub {
    VPAD64(a) VPAD64(b) VPAD4(c) VPAD1(d0) VPAD1(d1) VPAD1(d2) // 135 slots (+0x438)
    virtual void SetTimescale(f32 flVal) = 0;                   // +0x438
};

extern "C" {
extern const f32 g_arrInitVecSh[3];
extern const f32 g_flColorDiv255Sh;
extern const f32 g_arrPartRandTableSh[4096];
extern u16 g_nPhysSaveVerSh;
extern u8 g_PhysSaveDescSh[];
extern const f32 g_flRadiusHalfSh;
extern const Vec4Sh g_arrSolidDefaultsSh[4];
extern const f32 g_flTimescaleDefaultSh;
extern ITimeScaleMgrShStub* g_pTimeScaleMgrSh;
extern const f32 g_flGrenadeUpZSh;
extern void* g_vtable_PlayerFilterA;
extern void* g_vtable_PlayerFilterB;
extern u32 g_nPlayerStateOffSh;

void CPlayerDecoy_BaseInitSh(void* self);
void CCollisionProperty_SetBoundsSh(void* pColl, Vec3Sh* pMins, Vec3Sh* pMaxs);
void AngleMatrixSh(Vec3Sh* pAng, void* pOut);
Vec3Sh* CBaseEntity_EyePosSh(void* self, Vec3Sh* pOut);
void CBaseGrenade_DetonateVecSh(void* self, Vec3Sh* pDir, s32 nFlags);
}

struct CEntVecHelperSh {
    Vec3Sh GetVec560();
    Vec3Sh GetVec338();
    Vec3Sh GetVec5E60();
    Vec3Sh GetSum56C();
    Vec3Sh GetCenterPlusZ();
    Vec3Sh GetEyePlusZero();
};

// @decomp va=0x140b59c10 symbol=?GetCenterPlusZ@CEntVecHelperSh@@QEAA?AUVec3Sh@@XZ status=cleaned name=shared_vfunc_b59c10 subsys=particles
Vec3Sh CEntVecHelperSh::GetCenterPlusZ() {
    Vec3Sh res;
    ((IEntPosShStub*)this)->GetCenterPos(&res);
    f32 flZ = ((IEntPosShStub*)this)->GetZOffset();
    res.x += 0.0f;
    res.y += 0.0f;
    res.z += flZ;
    return res;
}

// @decomp va=0x140be1df0 symbol=?GetEyePlusZero@CEntVecHelperSh@@QEAA?AUVec3Sh@@XZ status=cleaned name=CPlayer::vfunc_150 subsys=particles
Vec3Sh CEntVecHelperSh::GetEyePlusZero() {
    Vec3Sh tmp;
    CBaseEntity_EyePosSh(this, &tmp);
    Vec3Sh out;
    out.x = tmp.x + 0.0f;
    out.y = tmp.y + 0.0f;
    out.z = tmp.z + 0.0f;
    return out;
}

// @decomp va=0x140b59ba0 symbol=?GetSum56C@CEntVecHelperSh@@QEAA?AUVec3Sh@@XZ status=cleaned name=shared_vfunc_b59ba0 subsys=particles
Vec3Sh CEntVecHelperSh::GetSum56C() {
    u8* self = (u8*)this;
    Vec3Sh out;
    out.x = *(f32*)(self + 0x56c) + *(f32*)(self + 0x444);
    out.y = *(f32*)(self + 0x570) + *(f32*)(self + 0x448);
    out.z = *(f32*)(self + 0x574) + *(f32*)(self + 0x44c);
    return out;
}

// @decomp va=0x140b66650 symbol=CBaseGrenade_vfunc_66 status=cleaned name=CBaseGrenade::vfunc_66 subsys=particles
extern "C" void CBaseGrenade_vfunc_66(void* self) {
    Vec3Sh dir;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = g_flGrenadeUpZSh;
    CBaseGrenade_DetonateVecSh(self, &dir, 0);
}

// @decomp va=0x140b59b80 symbol=?GetVec560@CEntVecHelperSh@@QEAA?AUVec3Sh@@XZ status=cleaned name=shared_vfunc_b59b80 subsys=particles
Vec3Sh CEntVecHelperSh::GetVec560() {
    return *(Vec3Sh*)((u8*)this + 0x560);
}

// @decomp va=0x140b5f460 symbol=?GetVec338@CEntVecHelperSh@@QEAA?AUVec3Sh@@XZ status=cleaned name=shared_vfunc_b5f460 subsys=particles
Vec3Sh CEntVecHelperSh::GetVec338() {
    return *(Vec3Sh*)((u8*)this + 0x338);
}

// @decomp va=0x140be0ba0 symbol=?GetVec5E60@CEntVecHelperSh@@QEAA?AUVec3Sh@@XZ status=cleaned name=CPlayer::vfunc_152 subsys=particles
Vec3Sh CEntVecHelperSh::GetVec5E60() {
    return *(Vec3Sh*)((u8*)this + 0x5e60);
}

// --- Single-Branch (jcc=1) Utility, Operator & Destructor Thunks ---

struct ISysBoolShStub {
    VPAD16(a)                         // 16 slots (+0x80)
    virtual void SetFlag(u8 bVal) = 0; // +0x80
};

struct IPlaylistValShStub {
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) // 90 slots (+0x2d0)
    virtual u8 Validate(const char* pszName) = 0;              // +0x2d0
};

extern "C" {
extern ISysBoolShStub* g_pSysBoolMgrSh;
extern const f32 g_flSlotScaleNumSh;
extern const f32 g_flSlotScaleDenSh;
extern const char g_szSlotFloatBoundsWarnSh[];
extern const char g_szSlotByteBoundsWarnSh[];
extern void* g_vtable_GameTimescaleSh;
extern void* g_vtable_AutoGameSysSh;
extern void* g_vtable_IGameSysPerFrameSh;
extern void* g_vtable_IGameSysBaseSh;
extern void* g_vtable_IGameSysServerSh;
extern void* g_vtable_DirtySysSh;
extern void* g_vtable_CollPropSh;
extern void* g_vtable_DataObjSysSh;
extern const f32 g_flConeCosSqSh;
extern IPlaylistValShStub* g_pPlaylistValSh;
extern const char g_szPlaylistValWarnSh[];
extern u8 g_bUseFixedTickSh;
extern u8* g_pGlobalsTickSh;
extern const f32 g_flMaxDeltaTickSh;
extern u32 g_nMoveOffA1Sh;
extern u32 g_nMoveOffA2Sh;
extern u32 g_nMoveOffB1Sh;
extern u32 g_nMoveOffB2Sh;
extern u8 g_arrDirtyMarkFlagsSh[64];
extern void (*g_pfnDirtyMarkInitSh)(void* pArr);
extern s32 g_nPlayerStrBaseOffSh;
extern u32 g_nPlayerStrFieldOffSh;
extern const char g_szEntBadTypeFmtSh[];
extern const char* g_arrEntTypeNamesSh[];

void CGameSystem_UnregisterSh(void* self);
void CCollisionProperty_DestroySh(void* self);
void OperatorDeleteSizedSh(void* p, u64 nSize);
void CParticleCollection_InitEmitterDistSh(void* pColl, s32 nCP, f32 flTime, void* pCtx);
f32 CPlayer_GetJumpTimeSh(void* self);
f32 CPlayer_GetJumpHeightSh(void* self);
u8 CBaseGrenade_CanChangeMoveSh(void* self);
void CBaseEntity_SetMoveTypeSh(void* self, s32 nType, s32 nFlags);
void CBaseGrenade_FinishDetonateSh(void* self);
void* SQStructInstance_DtorSh(void* self);
u8* CBaseEntity_GetWeaponDataSh(void* self);
}

// @decomp va=0x140bf0a40 symbol=Vec2D_DotConeCheck status=cleaned name=sub_140bf0a40 subsys=particles
extern "C" bool Vec2D_DotConeCheck(const f32* pA, const f32* pB) {
    f32 by = pB[1];
    f32 bx = pB[0];
    f32 dot = by * pA[1] + bx * pA[0];
    if (dot >= 0.0f) {
        return false;
    }
    return (dot * dot) > ((bx * bx + by * by) * g_flConeCosSqSh);
}

// --- Wave 5 Batch B: Medium Zero-Float & Entry-Block MemAlloc Functions ---

struct UtlVecIntSh4 {
    s32* pData;
    s64 nAlloc;
    s64 nGrow;
    s32 nCount;
    s32 pad;
};

struct IParticleRenderSh4 {
    VPAD64(a) VPAD16(b) // 80 slots = 0x280? Wait: 0x190 / 8 = 50 slots!
};

struct IPartRendObjSh4 {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d0) VPAD1(d1) // 50 slots (+0x190)
    virtual void RenderBatch(void* pCtx, void* pColl, void* pSys, void* pMat) = 0; // +0x190
};

struct PartBatchItemSh4 {
    u8* pColl;    // +0x00
    u64 pad08;    // +0x08
    u16 nOpIdx;   // +0x10
    u16 nKey;     // +0x12
    u32 pad14;    // +0x14
};

struct PhysMapNodeSh4 {
    u16 nPrev;
    u16 nNext;
    u32 pad04;
    void* pKey;
    void* pVal;
};

struct EntSlotSh4 {
    void* pEnt;
    u32 nSerial;
    u32 pad0c;
    void* pPrev;
    EntSlotSh4* pNext;
    u64 pad20[2];
};

struct RBNodeSh4 {
    RBNodeSh4* pLeft;
    RBNodeSh4* pParent;
    RBNodeSh4* pRight;
    u8 nColor;
    u8 bIsNil;
};

struct RBTreeSh4 {
    RBNodeSh4* pHead;
    u64 nSize;
};

struct IActSaveSh4 {
    VPAD4(a) VPAD4(b) VPAD4(c) // 12 slots (+0x60)
    virtual void WriteHeader(void* pData, s32 nCount) = 0; // +0x60
    VPAD4(d) VPAD4(e) VPAD1(f0) // +0x68..+0xac (9 slots)
    virtual void WriteString(const char* pszStr) = 0;      // +0xb0
};

struct SQAstNodeSh4 {
    s32 nType;
    s32 nPad4;
    union {
        struct { s32 nVal8; s32 nVal12; };
        u8* pPtr8;
    };
};

struct DirtyBitObjSh4 {
    virtual void OnChange(void* pField) = 0;
    u32 nMask;      // +0x08
    u32 pad0c;      // +0x0c
    u32 pad10;      // +0x10
    u32 arrVals[2]; // +0x14
};

struct StudioBodyPartSh4 {
    s32 nNameOff;
    s32 nNumModels;
    s32 nBase;
    s32 nModelOff;
};

struct StudioModelSh4 {
    u8 pad00[0x40];
    s32 nNameOff;
    u8 pad44[0x44];
};

struct AnimDescEntrySh4 {
    u64 pad00;
    u64 pad08;
    const char* pszName;
    u64 pad18;
};

struct ShortListSh4 {
    u16 arr[40];
    s64 nCount;
};

struct IMemAllocSh4 {
    virtual void v0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct Vec4NodeSh4 {
    u64 a, b, c;
    u32 d;
    u32 pad;
};

struct SweepQueueSh4 {
    u32 nState;
    u32 pad04;
    Vec4NodeSh4* pCur;
    Vec4NodeSh4* pHead;
    Vec4NodeSh4* pTail;
};

extern "C" {
void UtlVec_EnsureCapSh4(UtlVecIntSh4* v, s32 nCap);
void UtlVec_GrowSh4(UtlVecIntSh4* v, s64 nDelta);
void SweepSpace_InsertBatchSh4(void* pSpace, void** ppGeoms, s32 nCount);
u16 PhysMap_FindSh4(void* pMap, void** ppKey);
void PhysObj_DestroySh4(void* pObj);
void PhysMap_UnlinkSh4(void* pMap, u16 nIdx);
void CBaseEntityList_RemoveIndexSh4(void* self, s64 nIdx);
__declspec(dllimport) void DeleteCriticalSection(void* pCS);
__declspec(dllimport) void EnterCriticalSection(void* pCS);
__declspec(dllimport) void LeaveCriticalSection(void* pCS);
void RBTree_EraseSubtreeSh4(RBTreeSh4* self, RBNodeSh4* pNode);
void OperatorDeleteSh4(void* p, u64 nSize);
void StdString_DestroySh4(void* pStr);
const char* Activity_GetNameSh4(s32 nAct);
void PartCP_DestroySh4(void* pElem);
u64 strlen(const char* s);
#pragma intrinsic(strlen)
bool BufWriter_FlushSh4(void* self, const char* pData, u32 nLen);
void* memmove(void* dst, const void* src, u64 n);
s32 V_stricmpSh4(const char* a, const char* b);
IMemAllocSh4* CreateMemAllocSh4();
void dxSpace_CtorSh4(void* self, void* a1, void* a2);
void* AnimObj_InitSh4(void* pMem, void* pArg);

extern u8* g_pSweepSpaceGlobalSh4;
extern void* g_vtable_CBaseEntityListSh4;
extern u8 g_csWindListSh4[40];
extern u8* g_arrWindEntsSh4[1];
extern s64 g_nWindEntCountSh4;
extern const char g_szEmptyNameSh4[];
extern u16 g_arrShortLookupSh4[];
extern IMemAllocSh4* g_pMemAllocSh4;
extern u64 g_arrSQMemStatsSh4[];
extern u64 g_nSQTotalMemSh4;
extern void* g_vtable_SQNativeClosureSh4;
extern void* g_vtable_dxSweepSpaceSh4;
}

static __forceinline void UtlVecInt_PushBackSh4(UtlVecIntSh4* v, s32 val) {
    s64 idx = v->nCount;
    s64 delta = (s64)(s32)(idx + 1) - v->nAlloc;
    s32 cur = (s32)idx;
    if (delta > 0) {
        UtlVec_GrowSh4(v, delta);
        cur = v->nCount;
    }
    v->nCount = cur + 1;
    v->pData[idx] = val;
}

// @decomp va=0x140bc39a0 symbol=ScriptSig_Init1_23 status=cleaned name=sub_140bc39a0 subsys=particles
extern "C" void ScriptSig_Init1_23(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0xd;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 1);
    UtlVecInt_PushBackSh4(v, 0x23);
}

// @decomp va=0x140bc3710 symbol=ScriptSig_Init2_5_5 status=cleaned name=sub_140bc3710 subsys=particles
extern "C" void ScriptSig_Init2_5_5(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 5;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 2);
    UtlVecInt_PushBackSh4(v, 5);
    UtlVecInt_PushBackSh4(v, 5);
}

// @decomp va=0x140bc3860 symbol=ScriptSig_Init2_22_D status=cleaned name=sub_140bc3860 subsys=particles
extern "C" void ScriptSig_Init2_22_D(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 2);
    UtlVecInt_PushBackSh4(v, 0x22);
    UtlVecInt_PushBackSh4(v, 0xd);
}

// @decomp va=0x140bc3900 symbol=ScriptSig_Init2_D_D status=cleaned name=sub_140bc3900 subsys=particles
extern "C" void ScriptSig_Init2_D_D(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 2);
    UtlVecInt_PushBackSh4(v, 0xd);
    UtlVecInt_PushBackSh4(v, 0xd);
}

// @decomp va=0x140bc3a10 symbol=ScriptSig_Init3_23_1_3 status=cleaned name=sub_140bc3a10 subsys=particles
extern "C" void ScriptSig_Init3_23_1_3(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 3);
    UtlVecInt_PushBackSh4(v, 0x23);
    UtlVecInt_PushBackSh4(v, 1);
    UtlVecInt_PushBackSh4(v, 3);
}

// @decomp va=0x140b86d90 symbol=CBaseEntityList_DtorImpl status=cleaned name=sub_140b86d90 subsys=particles
extern "C" void CBaseEntityList_DtorImpl(u8* self) {
    EntSlotSh4* pCur = *(EntSlotSh4**)(self + 0x300008);
    *(void**)self = &g_vtable_CBaseEntityListSh4;
    while (pCur) {
        EntSlotSh4* pNext = pCur->pNext;
        CBaseEntityList_RemoveIndexSh4(self, pCur - (EntSlotSh4*)(self + 8));
        pCur = pNext;
    }
    *(u64*)(self + 0x380050) = 0;
    DeleteCriticalSection(self + 0x300028);
}

// --- Entry-Block g_pMemAlloc Functions ---

static __forceinline IMemAllocSh4* GetMemAllocSh4() {
    IMemAllocSh4* p = g_pMemAllocSh4;
    if (!p) {
        p = CreateMemAllocSh4();
        g_pMemAllocSh4 = p;
    }
    return p;
}

// @decomp va=0x140f79c40 symbol=PhysBuf_FreeAndReset status=cleaned name=sub_140f79c40 subsys=particles
extern "C" void PhysBuf_FreeAndReset(u8* self) {
    void* pBuf = *(void**)(self + 0x18);
    GetMemAllocSh4()->Free(pBuf);
    *(u64*)(self + 0x00) = 1;
    *(u64*)(self + 0x18) = 0;
    *(u64*)(self + 0x08) = 0;
    *(u64*)(self + 0x10) = 0;
    *(u64*)(self + 0x28) = 0;
    *(u32*)(self + 0x30) = 0;
    *(u64*)(self + 0x38) = 0;
    *(u64*)(self + 0x40) = 0;
    *(s64*)(self + 0x20) = -1;
}

// --- Wave 5 Batch F1: MemAlloc::Free, SQ Vector Free & SQ String Native Helpers ---

struct SQRefObjSh5 {
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    s32 m_nRefCount;            // +0x08 (after vptr)
};

struct SQVal16Sh5 {
    u32 m_nType;
    u32 m_nPad;
    union {
        u8* ptr;
        SQRefObjSh5* pRef;
    };
};

struct UtlMemGlobalSh5 {
    void* m_pData;
    s64 m_nAlloc;
    s64 m_nGrow;
};

struct SQVec40ItemSh5 {
    SQVal16Sh5 key;
    u8 pad[0x18];
};

extern "C" {
void SQElem70_DtorSh5(u8* pElem);
void SQ_ToStringSh5(u8* pVM, s32 nIdx);
void SQ_GetTypeNameSh5(u8* pVM, SQVal16Sh5* pVal, SQVal16Sh5* pOut);
void SQ_TypeMismatchErrSh5(u8* pVM, const char* pszFmt, const char* pszExp, const char* pszGot);
char* strncpy(char* dst, const char* src, u64 n);
void SQDbg_AddBreakSh5(void* pDbg, const char* pszStr);
void SQDbg_RemoveBreakSh5(void* pDbg, const char* pszStr);
void SQDbg_SetWatchSh5(void* pDbg, const char* pszKey, const char* pszVal);

extern u8* g_pFreeListHeadSh5;
extern u8* g_pFreeListTailSh5;
extern UtlMemGlobalSh5 g_UtlMemGlob1Sh5;
extern UtlMemGlobalSh5 g_UtlMemGlob2Sh5;
extern UtlMemGlobalSh5 g_UtlMemGlob3Sh5;
extern UtlMemGlobalSh5 g_UtlMemGlob4Sh5;
extern UtlMemGlobalSh5 g_UtlMemGlob5Sh5;
extern const char g_szSQStrExpectedSh5[];
extern const char g_szSQStrFmtSh5[];
extern const char g_szSQEmptyStrSh5[];
extern const char g_szSQPrintFmtSh5[];
}

// --- Wave 5 Batch H1: RBTree InsertRebalance, Particle Emitters/Renderers & Physics Helpers ---

struct RBTree16Node12Sh6 {
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u32 m_Data;
}; // sizeof = 12

struct RBTree16Sh6 {
    u64 m_pad00;
    RBTree16Node12Sh6* m_pNodes; // +0x08
    u8 m_pad10[0x10];
    u16 m_Root;                  // +0x20
};

struct RBTree8Node24Sh6 {
    u8 m_Left;
    u8 m_Right;
    u8 m_Parent;
    u8 m_Tag;
    u8 m_pad04[20];
}; // sizeof = 24

struct RBTree8Sh6 {
    u64 m_pad00;
    RBTree8Node24Sh6* m_pNodes; // +0x08
    u8 m_pad10[0x10];
    u8 m_Root;                  // +0x20
};

struct IPartOpEmitSh6 {
    VPAD16(a) VPAD4(b) VPAD4(c)                                            // 24 slots (+0xc0)
    virtual u32 Emit(void* pColl, f32 flDt, void* pCtx) = 0;               // +0xc0
};

struct IPartCondSh6 {
    VPAD4(a) VPAD1(b0) VPAD1(b1)                                           // 6 slots (+0x30)
    virtual u8 IsUnconditional() = 0;                                      // +0x30
};

struct IDecalMatSh6 {
    VPAD4(a) VPAD4(b) VPAD4(c) VPAD1(d0)                                   // 13 slots (+0x68)
    virtual void Release() = 0;                                            // +0x68
};

struct IDeletableSh6 {
    virtual void ScalarDelete(s32 nFlags) = 0;                             // +0x00
};

struct ISaveRestoreEntSh6 {
    VPAD16(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD4(e)                         // 44 slots (+0x160)
    virtual void* GetEntity() = 0;                                         // +0x160
};

struct IEntCheck240Sh6 {
    VPAD64(a) VPAD4(b) VPAD4(c)                                            // 72 slots (+0x240)
    virtual void* GetPhysObj240() = 0;                                     // +0x240
};

struct IPhysSleepB8Sh6 {
    VPAD16(a) VPAD4(b) VPAD1(c0) VPAD1(c1) VPAD1(c2)                       // 23 slots (+0xb8)
    virtual void WakeB8() = 0;                                             // +0xb8
};

struct EntHandleSlotSh6 {
    u8* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad0c;
    u64 m_nPad10[4];
}; // sizeof = 0x30

struct PhysOutputMsgSh6 {
    u32 m_nZero0;
    u32 m_nPad4;
    u32 m_nVal8;
    u32 m_nPadC;
    s32 m_nNeg1;
    u32 m_nZero14;
};

extern "C" {
extern f32 g_flEmitFullDtSh6;
extern void* g_pMatSysDecalSh6;
extern f32 g_flJointNegInfSh6;
extern f32 g_flJointPosInfSh6;
extern s32 g_nPhysObjVecCountSh6;
extern IDeletableSh6** g_ppPhysObjVecDataSh6;
extern u8* g_pPhysSaveListHeadSh6;
extern EntHandleSlotSh6 g_arrEntListSh6[];
extern const char g_szAttachTagSh6[];
extern u8* g_pGlobalsAnimSh6;
extern f32 g_flAnimTimeoutSh6;

RBTree16Node12Sh6* RBTree16_GetNodeSh6(RBTree16Sh6* self, u16 idx);
void RBTree16_RotateLeftSh6(RBTree16Sh6* self, u16 idx);
void RBTree16_RotateRightSh6(RBTree16Sh6* self, u16 idx);
RBTree8Node24Sh6* RBTree8_GetNodeSh6(RBTree8Sh6* self, u8 idx);
void RBTree8_RotateLeftSh6(RBTree8Sh6* self, u8 idx);
void RBTree8_RotateRightSh6(RBTree8Sh6* self, u8 idx);
void PartSprites_InitCtxSh6(void* pCtx, u8* pColl, u8 bFlag, f32 flParam, f32 flZero, void* pData, void* pNull);
void* PartSprites_SortSh6(u8* pColl, void* pView, u8 bFlag, s32 nZero, u8 bOne, s32* pCountOut, void* pOpData, void* pNull);
void PartSprites_RenderASh6(u8* self, void* pArgA, void* pArgB, void* pCtx, void* pView, void* pSorted, s32 nCount, void* pNull);
void PartSprites_RenderBSh6(u8* self, void* pArgA, void* pArgB, void* pCtx, void* pView, void* pSorted, s32 nCount, void* pNull);
u8 PartColl_CalcEmitDtSh6(u8* self, void* pOp, f32* pOutDt, u8 bFlag);
void PartColl_InitNewParticlesSh6(u8* self, s32 nStart, s32 nCount, u32 nEmitMask, u8 bFlag);
void C_OP_RenderDecal_BaseV45Sh6(u8* self);
f32 dxJoint_GetAngleSh6(void* pBodyA, void* pBodyB, void* pAxisA, void* pAxisB);
s32 dxJointLimot_TestRotSh6(void* pLimot, f32 flAngle);
void* memmove(void* dst, const void* src, u64 n);
void PhysSaveRestore_WriteObjSh6(void* pState, void* pEnt, void* pField, void* pData, s32 nCount);
void Ent_FireOutputSh6(u8* pOut, PhysOutputMsgSh6* pMsg, void* pA, void* pB, f32 flDelay);
void Ent_SetAttachSh6(u8* self, const char* pszTag, u8* pOther, s32 nZero, u8 bOne);
u8* CBaseAnim_GetModelPtrSh6(u8* self);
s32 CStudioHdr_GetSeqActSh6(u8* pHdr, s32 nSeq, void* pNull);
}

struct AnimOwnerFlagsSh6 {
    u8 pad0000[0x13b5];
    u8 m_bLayerFlags[64];
};

// @decomp va=0x140f7be30 symbol=AnimState_CheckActivityRange status=cleaned name=sub_140f7be30 subsys=particles
extern "C" u8 AnimState_CheckActivityRange(u8* self, s32 nMin, s32 nMax, f32 flStartTime) {
    if (self[0x13c] != 0) {
        return 0;
    }
    u8* pOwner = *(u8**)(self + 0x1c0);
    s32 nSeq = *(s32*)(pOwner + 0xfe0);
    s32 nAct;
    if (nSeq == -1) {
        nAct = -1;
    } else if (!CBaseAnim_GetModelPtrSh6(pOwner)) {
        nAct = -1;
    } else {
        nAct = CStudioHdr_GetSeqActSh6(CBaseAnim_GetModelPtrSh6(pOwner), nSeq, 0);
    }
    if (nAct >= nMin && nAct <= nMax) {
        return (*(u8**)(self + 0x1c0))[0xcf4];
    }
    return (*(f32*)(g_pGlobalsAnimSh6 + 0x10) - flStartTime) > g_flAnimTimeoutSh6;
}




// ============================================================================
// Batch I: Movement, Collision, and ODE Physics Helpers
// ============================================================================

struct Vec3Sh7 { f32 x, y, z; };
struct Vec4Sh7 { f32 x, y, z, w; };

struct AABBSh7 { f32 min[3]; f32 max[3]; };

extern u32 g_nOffVecBaseSh7;
extern u32 g_nOffHullMinSh7;
extern u32 g_nOffHullMaxSh7;
extern u32 g_nOffHullMidSh7;

extern "C" void Player_PreHullAdjustSh7(u8* pPlayer);
extern "C" void Move_BuildTraceParamsSh7(u8* pPlayer, void* pIgnore, u8* pOutParams);
extern "C" void Move_TraceRaySh7(u8* pParams, const Vec3Sh7* pStart, const Vec3Sh7* pEnd, u8* pTrace);
extern "C" void Move_CategorizePositionSh7(u8* pMove, s32 bFlag);

struct IGroundMoveCbSh7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void OnHitWall(u8* pTrace, Vec3Sh7* pVel) = 0; // +0x20
};

extern IGroundMoveCbSh7* g_pGroundMoveVtblSh7;
extern u8 g_GroundMoveObjSh7[];
extern "C" void Move_StepSlideSh7(u8* pParams, const Vec3Sh7* pStart, const Vec3Sh7* pEnd, f32 flStep, u8 bFlag, Vec3Sh7* pOut);

struct IPhysPropsSh7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void GetPhysicsProperties(s32 idx, void* pA, void* pB, f32* pFriction, void* pD) = 0; // +0x20
    virtual void _v5() = 0;
    virtual u8* GetSurfaceData(s32 idx) = 0; // +0x30
    virtual IPhysPropsSh7* GetSurfaceProps() = 0; // +0x38
};

struct EntHandleSlotSh7
{
    void* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad;
    u8 _pad10[0x20];
}; // size 0x30

extern u8 g_PhysPropsMgrSh7[];
extern EntHandleSlotSh7 g_arrEntHandlesSh7[];

struct ICollisionPropSh7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void _v6() = 0;
    virtual void _v7() = 0;
    virtual void _v8() = 0;
    virtual void _v9() = 0;
    virtual void _v10() = 0;
    virtual void _v11() = 0;
    virtual void _v12() = 0;
    virtual void _v13() = 0;
    virtual void _v14() = 0;
    virtual void _v15() = 0;
    virtual void _v16() = 0;
    virtual void _v17() = 0;
    virtual void _v18() = 0;
    virtual void _v19() = 0;
    virtual void _v20() = 0;
    virtual void _v21() = 0;
    virtual void _v22() = 0;
    virtual void _v23() = 0;
    virtual void _v24() = 0;
    virtual void _v25() = 0;
    virtual void _v26() = 0;
    virtual void _v27() = 0;
    virtual void _v28() = 0;
    virtual void _v29() = 0;
    virtual void _v30() = 0;
    virtual void _v31() = 0;
    virtual void _v32() = 0;
    virtual void _v33() = 0;
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x110
};

extern Vec3Sh7 g_vecOriginZeroSh7;
extern Vec3Sh7 g_vecOriginZero2Sh7;

#pragma pack(push, 4)
struct CCollisionPropSh7 : ICollisionPropSh7
{
    void* m_pOuter;       // +0x08
    u64 m_vecMins0;       // +0x10
    u32 m_vecMins2;       // +0x18
    u64 m_vecMaxs0;       // +0x1c
    u32 m_vecMaxs2;       // +0x24
    u32 m_nSolidFlags;    // +0x28
    u8 m_nSolidType;      // +0x2c
    u8 m_nTriggerBloat;   // +0x2d
    u8 m_nSurroundType;   // +0x2e
    u8 _pad2f;
    u16 m_nDirty;         // +0x30
    u16 _pad32;
    u8 m_nPad34;          // +0x34
    u8 _pad35[3];
    u32 m_nPad38;         // +0x38
    u32 m_nPad3c;         // +0x3c
    u64 m_vecSurMin0;     // +0x40
    u32 m_vecSurMin2;     // +0x48
    u64 m_vecSurMax0;     // +0x4c
    u32 m_vecSurMax2;     // +0x54
    Vec3Sh7 m_vecSpecMin; // +0x58
    Vec3Sh7 m_vecSpecMax; // +0x64
    u32 m_nRadius;        // +0x70

    __declspec(noinline) void InitProp(void* pOuter);
};
#pragma pack(pop)

struct Mat34PosSh7
{
    __m128 row0;
    __m128 row1;
    __m128 row2;
};

extern u8* g_pPhysWorldSh7;
extern u8 g_PhysRegListSh7[];
extern "C" void DxGeom_LinkToBodySh7(u8* pGeom);
extern "C" void DxGeom_UpdateOffsetPosSh7(u8* pGeom);
extern "C" void DxGeom_NotifyBodyChangeSh7(void* pList, u8* pEntry);

struct IDxGeomUpdSh7
{
    virtual void _v0() = 0;
    virtual void ComputeAABB() = 0; // +0x08
};

struct ConVarPhysSh7
{
    u8 _pad00[0x6c];
    s32 m_nVal;
};

struct BoxQueryCbSh7
{
    void* vtbl;
    void* pBody;
    void* pUserData;
    void* pEnt;
    void* pArray;
};

extern ConVarPhysSh7* g_pCvarPhysDebugSh7;
extern void* g_vtable_BoxQuerySh7;
extern u8 g_PhysBroadphaseSh7[];
extern "C" void Broadphase_QueryBoxesSh7(void* pBp, s32 n1, __m128* pBoxes, s32 n2, BoxQueryCbSh7* pCb);

struct PhysEnvPtrSh7
{
    u8 _pad00[0x10];
    void* m_pActiveWorld;
};

extern PhysEnvPtrSh7* g_pPhysEnvSh7;
extern "C" void DxBody_EnableSh7(u8* pBody);
extern "C" void DxBody_WakeUpSh7(u8* pBody);

struct PhysCmdQueueStateSh7
{
    void* pA;
    void* pB;
};

struct PhysImpulseCmdSh7
{
    s32 nEntIdx;
    f32 fx, fy, fz;
    s32 nFlags;
};

extern PhysCmdQueueStateSh7* g_pPhysQueueStateSh7;
extern u8 g_bPhysThreadedSh7;
extern u8 g_PhysCmdQueueSh7[];
extern "C" void PhysQueue_EnqueueSh7(void* pQueue, PhysImpulseCmdSh7* pCmd);
extern "C" void PhysQueue_ExecImmediateSh7(PhysImpulseCmdSh7* pCmd);

// @decomp va=0x140f51d00 symbol=PhysicsObject_vfunc_49 status=cleaned name=PhysicsObject::vfunc_49 subsys=particles
extern "C" void PhysicsObject_vfunc_49(u8* pThis, const Vec3Sh7* pForce)
{
    u8* pBody = *(u8**)(pThis + 8);
    f32 fx = pForce->x * 60.0f;
    f32 fy = pForce->y * 60.0f;
    f32 fz = pForce->z * 60.0f;
    u8* pEnt = *(u8**)(*(u8**)(pBody + 0x270) + 0x18);
    PhysImpulseCmdSh7 cmd;
    cmd.nEntIdx = pEnt ? *(s32*)(pEnt + 8) : -1;
    cmd.fx = fx;
    cmd.fy = fy;
    cmd.fz = fz;
    cmd.nFlags = 0;
    PhysCmdQueueStateSh7* pQ = g_pPhysQueueStateSh7;
    if (pQ && pQ->pA && pQ->pB && g_bPhysThreadedSh7)
    {
        PhysQueue_EnqueueSh7(g_PhysCmdQueueSh7, &cmd);
    }
    else
    {
        PhysQueue_ExecImmediateSh7(&cmd);
    }
}

extern "C" f32 DxJointHinge_GetAngleSh7(u8* pJoint);
extern "C" s32 DxLimitMotor_TestRotationalLimitSh7(u8* pLimot, f32 flAngle);

struct dxJointHingeSh7
{
    u8 _pad00[0x110];
    u8 m_limot[0x30]; // +0x110 (+0x114=fmax, +0x118=lostop, +0x11c=histop)
    f32 m_flMotor2;   // +0x140
    u8 _pad144[0x1c];
    s32 m_nFlag160;   // +0x160

    __declspec(noinline) void GetInfo1(s32* pInfo);
};


// ============================================================================
// Allocator, UtlVector & Squirrel Object Lifecycle Helpers (Batch L)
// ============================================================================

#include <string.h>

struct IMemAllocSh8
{
    virtual void _v0() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void Free(void* pMem) = 0;     // +0x28
};

struct ISQDtorSh8
{
    virtual void Destroy(s32 nFlags) = 0;  // +0x00
};

struct SPhysMeshBufsSh8
{
    void* pBuf0;       // +0x00
    void* pBuf8;       // +0x08
    void* pBuf10;      // +0x10
    s32 nCountA;       // +0x18
    s32 nCountB;       // +0x1c
    u64 nField20;      // +0x20
};

struct SUtlMemSh8
{
    void* pMem;        // +0x00
    s64 nAllocCount;   // +0x08
    s64 nGrowSize;     // +0x10
};

struct SUtlVecSh8
{
    SUtlMemSh8 mem;    // +0x00
    s32 nSize;         // +0x18
};

struct SPartPairVecSh8
{
    u8 _pad00[0x08];
    SUtlMemSh8 memA;   // +0x08
    s64 nSizeA;        // +0x20
    u8 _pad28[0x20];
    SUtlMemSh8 memB;   // +0x48
    s64 nSizeB;        // +0x60
};

struct SPartListVecSh8
{
    void* pVtbl;       // +0x00
    SUtlMemSh8 mem;    // +0x08
    s32 nSize;         // +0x20
};

struct SSQNullObjSh8
{
    u64 type;
    u64 raw;
};

extern "C" {
extern IMemAllocSh8* g_pMemAllocSh8;
extern s64 g_nSQTotalMemSh8;
extern s64 g_arrSQBucketMemSh8[];
extern void* g_vtable_PartListVecSh8[];
extern void* g_vtable_SQArraySh8[];
extern void* g_vtable_SQTableSh8[];
extern void* g_vtable_SQWeakRefSh8[];

IMemAllocSh8* CreateGlobalMemAllocSh8();
void OperatorDeleteSizedSh8(void* pMem, size_t nSize);
void SQArray_ResizeSh8(void* pVec, s32 nCount, const SSQNullObjSh8* pDef);
void SQTable_AllocNodesSh8(void* pTbl, s32 nCap);
}

static __forceinline IMemAllocSh8* GetMemAllocSh8()
{
    IMemAllocSh8* p = g_pMemAllocSh8;
    if (!p)
    {
        p = CreateGlobalMemAllocSh8();
        g_pMemAllocSh8 = p;
    }
    return p;
}

static __forceinline void UtlMem_PurgeSh8(SUtlMemSh8* pMem)
{
    if (pMem->nGrowSize >= 0)
    {
        if (pMem->pMem)
        {
            GetMemAllocSh8()->Free(pMem->pMem);
            pMem->pMem = nullptr;
        }
        pMem->nAllocCount = 0;
    }
}

