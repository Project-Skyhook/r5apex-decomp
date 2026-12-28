// @decomp-flags /fp:precise
// Particle attribute accessors, Squirrel helpers, and gameplay effect utilities.

#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef float f32;

struct SQObject16 {
    u32 m_nType;
    u32 m_nPad;
    union {
        u64 raw;
        s32 i;
        f32 f;
        u8* ptr;
    };
};

struct SQVMStub {
    u8 pad0[0x58];
    SQObject16* m_pStackBase; // +0x58
    u8* m_pSharedState;       // +0x60
};

#define VPAD1(n) virtual void p_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD16(n) VPAD4(n##_0) VPAD4(n##_1) VPAD4(n##_2) VPAD4(n##_3)
#define VPAD64(n) VPAD16(n##_0) VPAD16(n##_1) VPAD16(n##_2) VPAD16(n##_3)

struct IEngineTraceStub {
    VPAD1(p0) VPAD1(p1) VPAD1(p2)
    virtual void TraceRay(void* pRay, u32 nMask, void* pFilter, void* pTrace) = 0; // +0x18
};

struct IPlayerWeaponNotifyStub {
    VPAD1(p0)
    virtual void OnEvent(void* a2, void* a3, void* a4, f32 flArg, u8 bFlag, void* pObj) = 0; // +0x08
};

struct IEntityParentStub {
    VPAD16(a) VPAD4(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)
    virtual void SetParent(void* pParent, s32 nAttachment) = 0; // +0xf8
};

struct IEnginePlaylistStub {
    VPAD64(a) VPAD16(b) VPAD1(c)
    virtual void SetPlaylistVar(const char* a, const char* b) = 0;          // +0x288
    VPAD4(d)                                                                 // 4 slots -> +0x2b0
    virtual void ResetPlaylistVars() = 0;                                    // +0x2b0
    VPAD1(e0) VPAD1(e1) VPAD1(e2)                                            // 3 slots -> +0x2d0
    virtual u8 HasPlaylistVar(const char* pszKey) = 0;                       // +0x2d0
    virtual const char* GetCurrentPlaylistName() = 0;                        // +0x2d8
    virtual const char* GetPlaylistVarValue(const char* pszKey) = 0;         // +0x2e0
    VPAD1(f0)                                                                // 1 slot -> +0x2f0
    virtual const char* GetPlaylistVarValue2(const char* pszKey) = 0;        // +0x2f0
    VPAD4(g) VPAD1(h0)                                                       // 5 slots -> +0x320
    virtual const char* GetIndexedPlaylistVar(s32 idx, const char* k, u8 b) = 0; // +0x320
};

struct IDebugOverlayBoxStub {
    VPAD1(p0)
    virtual void AddBoxOverlay(const void* pOrigin, const void* pMins, const void* pMaxs, u32 r, u32 g, u32 b, u32 a, u8 bNoDepth, f32 flDuration) = 0; // +0x08
};

struct IParticleRendererMgrStub {
    VPAD16(a) VPAD16(b) VPAD1(c0) VPAD1(c1)                                  // 34 slots (+0x110)
    virtual s32 LookupSequenceA(void* pModel, const char* pszName) = 0;      // +0x110
    virtual s32 LookupSequenceB(void* pModel, const char* pszName) = 0;      // +0x118
    VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)                                   // 7 slots -> +0x158
    virtual void* FindOrLoadModel(const char* pszModel) = 0;                 // +0x158
    virtual s32 GetModelRenderSize() = 0;                                    // +0x160
};

struct IParticleOpSizeStub {
    VPAD1(p0) VPAD1(p1)
    virtual u64 GetPerSystemSize() = 0;  // +0x10
    virtual u64 GetPerParticleSize() = 0; // +0x18
    VPAD16(a) VPAD16(b) VPAD16(c)        // 48 slots -> +0x1a0? Wait: 4+48=52 -> 0x1a0; we need 0x198 = 51 slots!
};

struct IParticleOpSubmitStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d0) VPAD1(d1) VPAD1(d2)              // 51 = 0x33 slots (+0x198)
    virtual void SubmitRenderItem(void* pItem, void* pCtx) = 0;              // +0x198
};

struct ITriggerEntityStub {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD1(h0) VPAD1(h1) // 0xba = 186 slots (+0x5d0)
    virtual u32 GetTraceMask() = 0; // +0x5d0
};

struct INetFieldChangedEffStub {
    virtual void OnFieldChanged(void* pField) = 0; // +0x00
};

struct IModelInfoEff2Stub {
    VPAD1(p0)
    virtual void* GetModel(s32 idx) = 0;            // +0x08
    VPAD16(a) VPAD16(b) VPAD4(c)                    // 36 slots -> 38 = 0x26 (+0x130)
    virtual const char* GetModelScript(void* pModel) = 0; // +0x130
};

struct IdxSpaceStub {
    VPAD4(a)
    virtual void Add(void* pGeom) = 0; // +0x20
};

struct SQCallArg16 {
    u64 m_nVal;
    u32 m_nPad;
    u32 m_nType;
};

struct CEntityHandleEntry {
    void* m_pEntity;
    u32 m_nSerial;
    u32 m_nPad;
    void* m_pPrev;
    void* m_pNext;
    u64 m_nReserved[2];
};

struct CSweepNode8 {
    u16 m_nNext;
    u16 m_nPad[3];
};

struct CSweepEntryB8 {
    u8 pad0[0x08];
    u64 m_nA;
    u64 m_nB;
    s32 m_nC;
    u8 pad1[0x9c];
};

struct IParticleOpRenderStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d0) VPAD1(d1) // 50 = 0x32 slots (+0x190)
    virtual void RenderBatch(void* pCtx, void* pColl, void* pDef, void* pOpData) = 0; // +0x190
};

struct IEntityModelCheckStub {
    VPAD64(a) VPAD4(b) VPAD1(c0) VPAD1(c1) // 70 = 0x46 slots (+0x230)
    virtual u8 NeedsModelCheck() = 0;      // +0x230
};

struct IModelInfoEffStub {
    VPAD1(p0)
    virtual void* GetModel(s32 idx) = 0; // +0x08
};

struct ISaveStub {
    VPAD4(a) VPAD4(b) VPAD4(c) // 12 slots (+0x60)
    virtual void WriteInt(s32* pVal, s32 nCount) = 0; // +0x60
    VPAD4(d) VPAD4(e) VPAD1(f0)                       // 9 slots -> 0x16 (+0xb0)
    virtual void WriteString(const char* pszStr) = 0; // +0xb0
};

struct GlobalVarsEffStub {
    u8 pad0[0x3c];
    s32 m_nLoadType;          // +0x3c
    u8 pad1[0x18];
    const char* m_pszMapName; // +0x58
};

struct RenderBatchItem {
    u8* m_pCollection;
    u8* m_pData;
    u16 m_nOpIdx;
    u16 m_nFlags;
    u32 m_nPad;
};

struct RayCallbackCtx {
    void (*m_pfnCallback)(u32, void*, void*, void*);
    void* m_pUserData;
    void* m_pFilter;
    u32 m_nMask;
    f32 m_flMinT;
    f32 m_flMaxT;
};

struct ParticleDefMgrStub {
    u8 pad0[0x100];
    void* m_pPool;       // +0x100
    u8 pad1[0x150];
    u32* m_pHandles[2];  // +0x258 (stride 0x20 per bank!)
};

struct CEntityTableEntry {
    s32 m_nValue;
    u16 m_nSymbol;
    u16 m_nFlags;
};

struct CEntityTableStub {
    CEntityTableEntry* m_pEntries;
};

struct CConVarStub {
    u8 pad[0x6c];
    s32 m_nIntValue;
};

extern "C" {
extern void* g_vtable_CParticleRenderBase;
extern void* g_vtable_dxConvex;
extern void* g_vtable_CTraceFilterSimple;

extern GlobalVarsEffStub* g_pGlobalsEff;
extern u8 g_vecOriginZero[12];
extern u8 g_angOriginZero[12];
extern CEntityTableStub g_EntityTable;
extern void* g_pEntitySymbolMap;
extern s32 g_nMaxEntityTableVal;
extern IEngineTraceStub* g_pEngineTrace;
extern CConVarStub* g_pConVarDebugTrace;
extern IEnginePlaylistStub* g_pEnginePlaylist;
extern const char g_szEmptyStr[];
extern const char g_szLobbyMapName[];
extern const char g_szPlaylistWarn[];
extern void* g_pDefaultPhysicsGeom;
extern u8* g_pParticleMgrEff;
extern IModelInfoEffStub* g_pModelInfoEff;
extern const char g_szModelPrecacheWarn[];
extern u32 g_nMoveFieldOff_08;
extern u32 g_nMoveFieldOff_0c;
extern u32 g_nMoveFieldOff_10;
extern u32 g_nMoveFieldOff_18;
extern u32 g_nMoveFieldOff_14;
extern u32 g_nMoveFieldOff_28;
extern u32 g_nMoveFieldOff_30;
extern u32 g_nMoveFieldOff_38;
extern u32 g_nMoveFieldOff_40;
extern u32 g_nMoveFieldOff_48;
extern u32 g_nMoveFieldOff_50;
extern u8 g_bStructDefInited;
extern const char g_szStructTypeName[];
extern const char g_szStructFieldName[];
extern const char* g_pStructDef_00;
extern const char* g_pStructDef_08;
extern const char* g_pStructDef_10;
extern u64 g_pStructDef_18;
extern u64 g_pStructDef_70;
extern void* g_vtable_CParticleCollection;
extern volatile s64 g_nParticleMemTotal;
extern u16 g_nNextCollectionId;
extern IDebugOverlayBoxStub* g_pDebugOverlayBox;
extern CConVarStub* g_pConVarBoxDepth;
extern u8* g_pParticleSystemMgrPtr;
extern void* (*g_pfnAllocParticleBatch)(u32 nSize, u8 nTag);
extern void* g_pScriptCallbackSlotChange;
extern void* g_pScriptCallbackEntityEvent;
extern void* g_pScriptVMGlobal;
extern u8 g_ScriptEventClassDesc[];
extern IModelInfoEff2Stub* g_pModelInfoEff2;
extern const char g_szNoModelWarn[];
extern const char g_szPlaylistHasVarWarn[];
extern u8* g_pWeaponInfoTableEff;
extern const char g_szNoWeaponKVsWarn[];
extern const char g_szWrongWeaponKVTypeWarn[];
extern void* g_vtable_dxGeom;
extern u16 g_arrSweepFreeA[0x400];
extern u16 g_nSweepFreeHeadA;
extern s32 g_nSweepCountA;
extern s32 g_nSweepActiveA;
extern u8 g_arrSweepHashB[0x800];
extern s32 g_nSweepCountB;
extern u16 g_nSweepFreeHeadB;
extern CSweepNode8 g_arrSweepNodesB[0x4b0];
extern u8 g_SweepWorkspaceBase[];
extern f32 g_flSweepMin;
extern f32 g_flSweepMax;
extern s32 g_nSweepMode;
extern s32 g_nParticleRecordEnabled;
extern u8 g_bParticleRecordPaused;
extern u8* g_pParticleRecorder;
extern f32 g_flParticleRecordTimeNow;
extern f32 g_flParticleRecordTimeStart;
extern void (*g_pfnEnterCritSecEff)(void* pCs);
extern void (*g_pfnLeaveCritSecEff)(void* pCs);
extern u32 g_nBatchRenderCount;
extern u16 g_nBatchRenderFrame;
extern void* g_pBatchRenderBuf;
extern u32 g_arrBatchMaxCounts[];
extern CConVarStub* g_pConVarPlaylistStrict;
extern const char g_szPlaylistIntWarnFmt[];
extern const char g_szPlaylistIntWarnTag[];
extern s32 g_nMoveTableOffset;
extern s32 g_nMoveTableStride;
extern CEntityHandleEntry g_arrEntityHandleList[];

void* MemsetEff(void* dst, s32 val, u64 size);
void Ray_InitHull(void* pRay, const void* pStart, const void* pEnd, const void* pMins, const void* pMaxs, void* pExtra);
void DebugDrawTraceHull(void* pTrace, const void* pEnd);
void* CCollisionProperty_WorldSpaceCenter(void* pColl, void* pOut);
void* CPlayer_GetWeaponNotifyObj(void* self);
u8 CPlayer_CanNotifyWeapon(void* self, void* pObj);
void SQ_PushStringEff(SQVMStub* v, const char* pszStr, s32 nLen);
void CTrigger_TraceEntity(void* self, void* pStart, void* pEnd, u32 nMask, void* pIgnore, s32 nGroup, void* pTrace);
void* CBaseEntity_GetScriptInstance(void* self);
void SQ_CallScriptEvent(void* pVM, void* pFn, void* pArgs, s32 nArgs, void* pRet, void* pUnk);
void* SQ_CreateScriptObj(void* pVM, void* pDesc, void* pData, u32 nFlags);
void SQ_ReleaseScriptObj(void* pVM, void* pObj);
void SQ_InitBufferEff(void* pBuf);
void SQ_AppendStringEff(void* pBuf, const char* pszStr);
void SQ_PushBoolEff(SQVMStub* v, u8 bVal);
const char* CBaseEntity_GetClassnameEff(void* self);
void* KeyValues_FindKeyEff(void* pKV, const char* pszKey, u8 bCreate);
void KeyValues_CopySubkeyEff(void* pKV, void* pOut);
const char* KeyValues_GetStringEff(void* pKV, const char* pszKey, const char* pszDef);
void CUtlVector_EnsureCapacity1(void* pVec, s32 nCount);
void dxGeom_InitBase(void* self);
void CParticleCollection_SerializeFrame(void* self);
void CParticleRecorder_WriteChunk(void* pRec, void* pA, void* pB);
void CParticleRecorder_RecordColl(void* pRec, void* pColl);
void CParticleMgr_FlushRenderItems(void* pBegin, void* pEnd, void* pCtx);
void C_OP_RenderModels_PrepareItem(void* pOp, void* pItem, void* pCtx);
void C_OP_RenderModels_DrawItem(void* pOp, void* pData, void* pCtx, void* pColl);
void RenderCtx_PrepareModels(void* pCtx);
s32 StrtolEff(const char* pszStr, char** ppEnd, s32 nBase);
void* CBaseEntity_GetDataDesc(void* self);
s32 DataDesc_LookupField(const char* pszName, void* pDesc, s32 nType, s32 nDefault, void* pExtra);
void DataDesc_ReadIntField(void* pEnt, const char* pszName, s32 nFieldIdx, s32* pOut);

void* MemcpyBytes(void* dst, const void* src, u64 size);
void CBaseEntity_SetEffects(void* self, u32 nEffects);
s32 CEntityTable_AddEntry(CEntityTableStub* pTable);
u16 CSymbolMap_Insert(void* pMap, const char* pszKey, s32* pVal);
u64 PlayerHistory_Encode(void* pSrc, void* pOutBuf);
void dxGeom_Construct(void* self, void* pSpace, s32 bPlaceable);
void SQ_FreeObjectSlot(void* pSlot, void* pShared);
u8* SQ_EmitAstNode(void* self, void* pNode);
void CBaseEntity_SetMoveType(void* self, s32 nType, s32 nFlags);
void CCollisionProperty_SetSolidFlagsEff(void* pColl, u32 nFlags);
void CBaseEntity_SetLocalOriginAndAngles(void* self, const void* pOrg, const void* pAng);
void CBaseEntity_ClearParent(void* self);
void SQ_RaiseError(void* pShared, SQVMStub* v);
void* CEntityLink_Find(void* a, void* b, void* c);
void CEntityLink_Update(void* a, void* b);
s32 dxCollide_Test(void* pGeom1, void* pGeom2, void* pGeom3, void* pBuf);
void dxCollide_ProcessContacts(void* pSpace, void* pGeom1, void* pGeom2, void* pContacts, s32 nContacts);
s32 V_stricmp_Eff(const char* a, const char* b);
void DevWarning_Eff(const char* fmt, ...);
u8* Player_GetWeaponEntity(void* self);
void SQ_Script_SetWeaponVar(void* pEntObj, const char* pszVal);
void SQ_Script_SetWeaponVec(void* pEntObj, const void* pVec);
u8 PhysRay_TestBounds(void* pA, void* pB, void* pFilter, u32 nMask, f32 flMin, f32 flMax);
u16 PhysMap_Find(void* pMap, void* pKeyPtr);
void PhysObj_DestroyEntry(void* pObj);
void PhysMap_Unlink(void* pMap, u16 idx);
u8 ParticlePool_IsValid(void* pPool, u16 idx);
void* ParticlePool_GetDef(void* pPool, u16 idx);
void RBTree_Erase30(void* self, u8* pNode);
void OperatorDeleteEff(void* pMem, u64 size);
void CBaseEntity_SetModelInternal(void* self, const char* pszModel);
const char* ActivityList_NameForIndex(s32 nIndex);
void StdString_DestroyEff(void* pStr);
void SQ_RegisterStructDef(u64 nHash, void* pDef);
}

// @decomp va=0x140b03a10 symbol=CParticleAttrAccessor_InitFull status=cleaned name=sub_140b03a10 subsys=particles
extern "C" u8* CParticleAttrAccessor_InitFull(u8* self, u8* pParticles) {
    *(u64*)(self + 0x08) = *(u64*)(pParticles + 0x2f0) >> 2;
    *(u64*)(self + 0x10) = *(u64*)(pParticles + 0x228);
    *(u64*)(self + 0x18) = *(u64*)(pParticles + 0x310) >> 2;
    *(u64*)(self + 0x20) = *(u64*)(pParticles + 0x248);
    *(u64*)(self + 0x28) = *(u64*)(pParticles + 0x350) >> 2;
    *(u64*)(self + 0x30) = *(u64*)(pParticles + 0x288);
    *(u64*)(self + 0x38) = *(u64*)(pParticles + 0x320) >> 2;
    *(u64*)(self + 0x40) = *(u64*)(pParticles + 0x258);
    *(u64*)(self + 0x48) = *(u64*)(pParticles + 0x3a8) >> 2;
    *(u64*)(self + 0x50) = *(u64*)(pParticles + 0x2e0);
    *(u64*)(self + 0x58) = *(u64*)(pParticles + 0x330) >> 2;
    *(u64*)(self + 0x60) = *(u64*)(pParticles + 0x268);
    *(u64*)(self + 0x68) = *(u64*)(pParticles + 0x338) >> 2;
    *(u64*)(self + 0x70) = *(u64*)(pParticles + 0x270);
    *(u64*)(self + 0x78) = *(u64*)(pParticles + 0x358) >> 2;
    *(u64*)(self + 0x80) = *(u64*)(pParticles + 0x290);
    *(u64*)(self + 0xc8) = *(u64*)(pParticles + 0x328) >> 2;
    *(u64*)(self + 0xd0) = *(u64*)(pParticles + 0x260);
    *(u64*)(self + 0xa8) = *(u64*)(pParticles + 0x308) >> 2;
    *(u64*)(self + 0xb0) = *(u64*)(pParticles + 0x240);
    *(u64*)(self + 0xb8) = *(u64*)(pParticles + 0x398) >> 2;
    *(u64*)(self + 0xc0) = *(u64*)(pParticles + 0x2d0);
    *(u64*)(self + 0x88) = *(u64*)(pParticles + 0x370) >> 2;
    *(u64*)(self + 0x90) = *(u64*)(pParticles + 0x2a8);
    *(u64*)(self + 0x98) = *(u64*)(pParticles + 0x3b0) >> 2;
    *(u64*)(self + 0xa0) = *(u64*)(pParticles + 0x2e8);
    *(u8**)(self + 0x00) = pParticles;
    return self;
}

// @decomp va=0x140b04710 symbol=CParticleAttrAccessor_InitBasic status=cleaned name=sub_140b04710 subsys=particles
extern "C" u8* CParticleAttrAccessor_InitBasic(u8* self, u8* pParticles) {
    *(u64*)(self + 0x08) = *(u64*)(pParticles + 0x2f0) >> 2;
    *(u64*)(self + 0x10) = *(u64*)(pParticles + 0x228);
    *(u64*)(self + 0x18) = *(u64*)(pParticles + 0x310) >> 2;
    *(u64*)(self + 0x20) = *(u64*)(pParticles + 0x248);
    *(u64*)(self + 0x28) = *(u64*)(pParticles + 0x350) >> 2;
    *(u64*)(self + 0x30) = *(u64*)(pParticles + 0x288);
    *(u64*)(self + 0x38) = *(u64*)(pParticles + 0x320) >> 2;
    *(u64*)(self + 0x40) = *(u64*)(pParticles + 0x258);
    *(u64*)(self + 0x48) = *(u64*)(pParticles + 0x3a8) >> 2;
    *(u64*)(self + 0x50) = *(u64*)(pParticles + 0x2e0);
    *(u64*)(self + 0x58) = *(u64*)(pParticles + 0x330) >> 2;
    *(u64*)(self + 0x60) = *(u64*)(pParticles + 0x268);
    *(u64*)(self + 0x68) = *(u64*)(pParticles + 0x338) >> 2;
    *(u64*)(self + 0x70) = *(u64*)(pParticles + 0x270);
    *(u64*)(self + 0x78) = *(u64*)(pParticles + 0x358) >> 2;
    *(u64*)(self + 0x80) = *(u64*)(pParticles + 0x290);
    *(u64*)(self + 0xc8) = *(u64*)(pParticles + 0x328) >> 2;
    *(u64*)(self + 0xd0) = *(u64*)(pParticles + 0x260);
    *(u64*)(self + 0xa8) = *(u64*)(pParticles + 0x308) >> 2;
    *(u64*)(self + 0xb0) = *(u64*)(pParticles + 0x240);
    *(u64*)(self + 0xb8) = *(u64*)(pParticles + 0x398) >> 2;
    *(u64*)(self + 0xc0) = *(u64*)(pParticles + 0x2d0);
    *(u64*)(self + 0x88) = *(u64*)(pParticles + 0x370) >> 2;
    *(u64*)(self + 0x90) = *(u64*)(pParticles + 0x2a8);
    *(u64*)(self + 0xa0) = 0;
    *(u64*)(self + 0x98) = 0;
    *(u8**)(self + 0x00) = pParticles;
    return self;
}

// @decomp va=0x140afca80 symbol=CParticleRenderBase_Ctor status=cleaned name=sub_140afca80 subsys=particles
extern "C" u8* CParticleRenderBase_Ctor(u8* self) {
    *(void**)self = &g_vtable_CParticleRenderBase;
    *(u64*)(self + 0xb8) = 0;
    *(u64*)(self + 0xc0) = 0;
    *(u64*)(self + 0xc8) = 0;
    *(u64*)(self + 0xd0) = 0;
    *(u64*)(self + 0xd8) = 0;
    *(u64*)(self + 0xe0) = 0;
    *(u64*)(self + 0xe8) = 0;
    *(u64*)(self + 0xf0) = 0;
    *(u64*)(self + 0xf8) = 0;
    *(u64*)(self + 0x100) = 0;
    *(u64*)(self + 0x108) = 0;
    *(u64*)(self + 0x110) = 0;
    *(u64*)(self + 0x118) = 0;
    *(u64*)(self + 0x120) = 0;
    *(u64*)(self + 0x128) = 0;
    *(u64*)(self + 0x130) = 0;
    *(u64*)(self + 0x138) = 0;
    *(u64*)(self + 0x148) = 0;
    *(u64*)(self + 0x158) = 0;
    *(u64*)(self + 0x168) = 0;
    *(u64*)(self + 0x178) = 0;
    *(u64*)(self + 0x188) = 0;
    *(u64*)(self + 0x198) = 0;
    *(u64*)(self + 0x1a8) = 0;
    return self;
}

// @decomp va=0x140b38e60 symbol=CEntityTable_InsertEntry status=cleaned name=sub_140b38e60 subsys=particles
extern "C" void CEntityTable_InsertEntry(const char* pszKey, s32 nVal) {
    s32 idx = CEntityTable_AddEntry(&g_EntityTable);
    CEntityTableEntry* pEntry = &g_EntityTable.m_pEntries[idx];
    pEntry->m_nValue = nVal;
    s32 tmpIdx = idx;
    u16 sym = CSymbolMap_Insert(g_pEntitySymbolMap, pszKey, &tmpIdx);
    pEntry->m_nSymbol = sym;
    pEntry->m_nFlags = 0;
    s32 maxVal = g_nMaxEntityTableVal;
    if (nVal > maxVal) {
        maxVal = nVal;
    }
    g_nMaxEntityTableVal = maxVal;
}

// @decomp va=0x140bfb940 symbol=CPlayer_AppendHistoryEntry status=cleaned name=sub_140bfb940 subsys=particles
extern "C" u64* CPlayer_AppendHistoryEntry(u8* self, u64* pOut, void* pSrc) {
    u8* pRing = *(u8**)(self + 0x7238);
    u32 tmp[3];
    *(u64*)&tmp[0] = 0xffffffffffffffffULL;
    tmp[2] = 0xffffffffu;
    u64 count = PlayerHistory_Encode(pSrc, tmp);
    u32 cur = *(u32*)(pRing + 0x12c);
    pOut[0] = cur;
    pOut[1] = (u64)pRing;
    MemcpyBytes(pRing + ((u64)cur + 0x71) * 2, tmp, count * 2);
    *(u32*)(pRing + 0x12c) += (u32)count;
    return pOut;
}

// @decomp va=0x140f678e0 symbol=dxConvex_Ctor status=cleaned name=sub_140f678e0 subsys=particles
extern "C" u8* dxConvex_Ctor(u8* self, void* pSpace) {
    dxGeom_Construct(self, pSpace, 1);
    *(u32*)(self + 0x10) = 4;
    *(void**)self = &g_vtable_dxConvex;
    *(u32*)(self + 0x2ea8) = 0;
    *(u32*)(self + 0x2ec0) = 0;
    *(u32*)(self + 0x2ed0) = 0;
    *(u32*)(self + 0x2ee0) = 0;
    *(u64*)(self + 0x2eb0) = 0;
    *(u64*)(self + 0x2eb8) = 0;
    *(u64*)(self + 0x2ec8) = 0;
    *(u64*)(self + 0x2ed8) = 0;
    *(f32*)(self + 0x2eac) = 1.0f;
    return self;
}

// @decomp va=0x140b30000 symbol=SQ_Free7Slots status=cleaned name=sub_140b30000 subsys=particles
extern "C" void SQ_Free7Slots(void* unused, u8* pSlots, void* pShared) {
    SQ_FreeObjectSlot(pSlots + 0x00, pShared);
    SQ_FreeObjectSlot(pSlots + 0x10, pShared);
    SQ_FreeObjectSlot(pSlots + 0x20, pShared);
    SQ_FreeObjectSlot(pSlots + 0x30, pShared);
    SQ_FreeObjectSlot(pSlots + 0x40, pShared);
    SQ_FreeObjectSlot(pSlots + 0x50, pShared);
    SQ_FreeObjectSlot(pSlots + 0x60, pShared);
}

// @decomp va=0x140b35870 symbol=SQ_BuildBinaryAstNode status=cleaned name=sub_140b35870 subsys=particles
extern "C" u8* SQ_BuildBinaryAstNode(u8* self, void* pLeft, void* pRight) {
    u8* pNode = *(u8**)(self + 0x4208) + 0x40000;
    *(u32*)pNode = 7;
    u8* pL = SQ_EmitAstNode(self, pLeft);
    *(s32*)(pNode + 8) = (s32)((pL - pNode) >> 4);
    u8* pR = SQ_EmitAstNode(self, pRight);
    *(s32*)(pNode + 0xc) = (s32)((pR - pNode) >> 4);
    return SQ_EmitAstNode(self, pNode);
}

// @decomp va=0x140b5fdc0 symbol=CBaseEntity_AttachOrDetachParent status=cleaned name=sub_140b5fdc0 subsys=particles
extern "C" void CBaseEntity_AttachOrDetachParent(u8* self, void* pParent) {
    if (pParent) {
        ((IEntityParentStub*)self)->SetParent(pParent, -1);
        CBaseEntity_SetMoveType(self, 0, 0);
        CBaseEntity_SetEffects(self, 1);
        u8* pColl = self + 0x328;
        CCollisionProperty_SetSolidFlagsEff(pColl, *(u32*)(pColl + 0x28) | 4u);
        CBaseEntity_SetLocalOriginAndAngles(self, g_vecOriginZero, g_angOriginZero);
        CBaseEntity_SetEffects(self, 0x80);
    } else {
        CBaseEntity_ClearParent(self);
        CBaseEntity_SetEffects(self, 0x80);
    }
}

// @decomp va=0x140bccf40 symbol=CEntityLink_SyncPair status=cleaned name=sub_140bccf40 subsys=particles
extern "C" void CEntityLink_SyncPair(void* pEntA, void* pEntB, void* pCtx) {
    void* pA = CEntityLink_Find(pEntA, pEntB, pCtx);
    void* pB = CEntityLink_Find(pEntB, pEntA, pCtx);
    if ((pA == 0) != (pB == 0)) {
        CEntityLink_Update(pEntB, pEntA);
        CEntityLink_Update(pEntA, pEntB);
    }
}

// @decomp va=0x140f5f2b0 symbol=dxSpace_CollidePair status=cleaned name=sub_140f5f2b0 subsys=particles
extern "C" void dxSpace_CollidePair(void* pSpace, void* pGeom1, u8* pGeom2) {
    u8 contactBuf[0x30];
    u8 scratchBuf[0xad0];
    s32 nContacts = dxCollide_Test(pGeom1, pGeom2, pGeom2, scratchBuf);
    if (nContacts > 0) {
        void* pTarget = *(void**)(pGeom2 + 0x70) ? (void*)pGeom2 : g_pDefaultPhysicsGeom;
        dxCollide_ProcessContacts(pSpace, pGeom1, pTarget, contactBuf, nContacts);
    }
}

// @decomp va=0x140bc76f0 symbol=SQ_Playlist_SetVar status=cleaned name=sub_140bc76f0 subsys=particles
extern "C" s32 SQ_Playlist_SetVar(SQVMStub* v) {
    SQObject16* pBase = v->m_pStackBase;
    u8* pVal = pBase[2].ptr;
    u8* pKey = pBase[1].ptr;
    const char* pszMap = g_pGlobalsEff->m_pszMapName;
    if (V_stricmp_Eff(pszMap ? pszMap : g_szEmptyStr, g_szLobbyMapName) != 0) {
        DevWarning_Eff(g_szPlaylistWarn);
    }
    g_pEnginePlaylist->SetPlaylistVar((const char*)(pKey + 0x40), (const char*)(pVal + 0x40));
    u8* pShared = v->m_pSharedState;
    if (*(s32*)(pShared + 0x4438) == 0) {
        return 0;
    }
    SQ_RaiseError(*(void**)(pShared + 0x4428), v);
    return -1;
}

// @decomp va=0x140bc7670 symbol=SQ_Playlist_ResetVars status=cleaned name=sub_140bc7670 subsys=particles
extern "C" s32 SQ_Playlist_ResetVars(SQVMStub* v) {
    const char* pszMap = g_pGlobalsEff->m_pszMapName;
    if (V_stricmp_Eff(pszMap ? pszMap : g_szEmptyStr, g_szLobbyMapName) != 0) {
        DevWarning_Eff(g_szPlaylistWarn);
    }
    g_pEnginePlaylist->ResetPlaylistVars();
    u8* pShared = v->m_pSharedState;
    if (*(s32*)(pShared + 0x4438) == 0) {
        return 0;
    }
    SQ_RaiseError(*(void**)(pShared + 0x4428), v);
    return -1;
}

// @decomp va=0x140b61bf0 symbol=CBaseEntity_SetModelChecked status=cleaned name=sub_140b61bf0 subsys=particles
extern "C" bool CBaseEntity_SetModelChecked(u8* self, const char* pszModel) {
    if (g_pGlobalsEff->m_nLoadType != 2 && ((IEntityModelCheckStub*)self)->NeedsModelCheck()) {
        DevWarning_Eff(g_szModelPrecacheWarn);
        return false;
    }
    CBaseEntity_SetModelInternal(self, pszModel);
    return g_pModelInfoEff->GetModel(*(s16*)(self + 0xde)) != 0;
}

// @decomp va=0x140bc6e70 symbol=SQ_Playlist_HasVar status=cleaned name=sub_140bc6e70 subsys=particles
extern "C" s32 SQ_Playlist_HasVar(SQVMStub* v) {
    u8* pKey = v->m_pStackBase[1].ptr;
    u8 bFound = g_pEnginePlaylist->HasPlaylistVar((const char*)(pKey + 0x40));
    if (!bFound) {
        DevWarning_Eff(g_szPlaylistHasVarWarn, (const char*)(pKey + 0x40));
    }
    SQ_PushBoolEff(v, bFound);
    u8* pShared = v->m_pSharedState;
    if (*(s32*)(pShared + 0x4438) == 0) {
        return 1;
    }
    SQ_RaiseError(*(void**)(pShared + 0x4428), v);
    return -1;
}

// @decomp va=0x140b0faa0 symbol=CParticleCollection_FinishRecording status=cleaned name=sub_140b0faa0 subsys=particles
extern "C" void CParticleCollection_FinishRecording(u8* self) {
    if (g_nParticleRecordEnabled && !*(void**)(self + 0x198) && !g_bParticleRecordPaused) {
        g_pfnEnterCritSecEff(g_pParticleRecorder + 0x100);
        CParticleCollection_SerializeFrame(self);
        u8* pRecData = *(u8**)(self + 0xb8);
        *(f32*)(*(u8**)(pRecData + 0x38) + 0x18) = g_flParticleRecordTimeNow - g_flParticleRecordTimeStart;
        u8* pRecData2 = *(u8**)(self + 0xb8);
        CParticleRecorder_WriteChunk(g_pParticleRecorder + 0x130, *(void**)(pRecData2 + 0x38), *(void**)(pRecData2 + 0x68));
        CParticleRecorder_RecordColl(g_pParticleRecorder + 0x130, self);
        *(s32*)(g_pParticleRecorder + 0x128) += 1;
        g_pfnLeaveCritSecEff(g_pParticleRecorder + 0x100);
    }
    (*(u8**)(self + 0xb8))[0xc] = 1;
    (*(u8**)(self + 0xb8))[0xd] = 0;
    *(u32*)(*(u8**)(self + 0xb8) + 4) = 0;
    *(u64*)(*(u8**)(self + 0xb8) + 0x18) = 0;
}


// --- Extended Entity Table, Particle Sprites, and Script GC Marking ---

struct EntTableRec12Eff {
    s32 m_nId;
    s32 m_nFlags;
    u16 m_nSym;
    u16 m_nExtra;
};

struct IWeaponCastEffStub {
    VPAD64(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1) // 74 slots (+0x250)
    virtual u8* AsWeapon() = 0;                      // +0x250
};

struct ISQClassMarkEffStub {
    VPAD1(p0) VPAD1(p1)
    virtual void Mark(void* pChain) = 0; // +0x10
};

struct IWeaponEventEffStub {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD64(e) VPAD4(f) VPAD1(g0) VPAD1(g1) VPAD1(g2) VPAD1(g3) // 328 slots (+0xa40)
    virtual void OnEquipPre(s32 a2, void* pWeapon) = 0;                                                  // +0xa40
    VPAD4(h)                                                                                             // 4 slots -> 333 (+0xa68)
    virtual void OnEquipPost(void* pWeapon, s32 nAct, f32 flDelay, f32 flTime, u8 bFlag) = 0;            // +0xa68
};

struct IWeaponNetNotifyEffStub {
    virtual void OnChanged(void* pField) = 0; // +0x00
};

struct ITeamScriptMgrEffStub {
    VPAD4(a) VPAD4(b)                                                           // 8 slots (+0x40)
    virtual void RegisterSlot(u8 bFlag, const char* pszVal, s32 nDef, void* p) = 0; // +0x40
};

extern "C" {
extern void* g_pEntTableSymMapEff;
extern EntTableRec12Eff* g_pEntTableArrEff;
extern s32 g_nEntTableCountEff;
extern s32 g_nEntTableMaxIdEff;
extern const char g_szEquipBadSlotWarn[];
extern const char g_szEquipBadTypeWarn[];
extern const char g_szEquipNullWepWarn[];
extern const char g_szSQFieldBoundsWarn[];
extern const char g_szSQFieldTypeWarn[];
extern const char* g_arrSQFieldTypeNames[];
extern u8 g_arrTeamSlotsUsed[32];
extern const char g_szTeamSlotDupWarn[];
extern const char g_szTeamSlotNoAssetWarn[];
extern const char g_szTeamSlotRangeWarn[];
extern ITeamScriptMgrEffStub* g_pTeamScriptMgrEff;
extern f32 g_flEquipAnimTimeEff;

s32 CSymbolMap_FindEff2(void* pMap, const char* pszKey);
s32 CUtlVector_AddToTailEff(void* pVec);
u16 CSymbolMap_InsertEff(void* pMap, const char* pszKey, s32* pIdx);
u16 Weapon_GetInvalidClassIdEff();
void CBaseEntity_EquipWeaponInternal(void* self, s32 nSlot, void* pWep, s32 nFlags);
void ParticleSprites_DrawBatch(u8* pStart, u8* pEnd, void* pState, void* pUnused, u8* pCtx);
u8* SQ_GetScriptObjTableEff(SQVMStub* v);
s32 ScriptObjTable_FindFieldEff(u8* pTable, s32 idx, const char* pszKey);
void SQ_PushIntEff(SQVMStub* v, s32 nVal);
s32 TeamAsset_PrecacheCheckEff(const char* pszName);
void SQ_MarkObjectEff(void* pObj, void* pChain);
u8 CStudioHdr_IsValidEff(void* pHdr);
void CStudioHdr_LoadSeqActivityEff(void* pHdr, s32 nSeq);
}

// @decomp va=0x140b41c30 symbol=CStudioHdr_GetSeqActivityInfo status=cleaned name=sub_140b41c30 subsys=particles
extern "C" s32 CStudioHdr_GetSeqActivityInfo(u8* self, s32 nSeq, s32* pWeightOut) {
    if (!self || !CStudioHdr_IsValidEff(self)) {
        if (pWeightOut) {
            *pWeightOut = 0;
        }
        return 0;
    }
    u8* pVirt = *(u8**)(self + 0x10);
    u8* pDesc;
    if (!pVirt) {
        u8* pStudio = *(u8**)(self + 8);
        u32 idx = ((u32)nSeq < *(u32*)(pStudio + 0xc0)) ? (u32)nSeq : 0u;
        pDesc = pStudio + *(s32*)(pStudio + 0xc4) + (s64)(s32)idx * 0xd0;
    } else {
        pDesc = *(u8**)(*(u8**)(pVirt + 8) + (s64)nSeq * 0x18 + 8);
    }
    if ((*(u32*)(pDesc + 0xc) & 0x1000) == 0) {
        CStudioHdr_LoadSeqActivityEff(self, nSeq);
    }
    if (pWeightOut) {
        *pWeightOut = *(s32*)(pDesc + 0x14);
    }
    return *(s32*)(pDesc + 0x10);
}

// @decomp va=0x140b53910 symbol=CBaseEntity_OnEquipWeapon status=cleaned name=sub_140b53910 subsys=particles
extern "C" void CBaseEntity_OnEquipWeapon(u8* self, s32 nSlot, u8* pWep) {
    ((IWeaponEventEffStub*)self)->OnEquipPre(nSlot, pWep);
    if (pWep[0x129b] != 1) {
        ((IWeaponNetNotifyEffStub*)(pWep + 0x1258))->OnChanged(pWep + 0x129b);
        pWep[0x129b] = 1;
    }
    if ((u32)(*(s32*)(pWep + 0x2750) - 4) <= 1u) {
        *(u32*)(self + 0x1714) = *(u32*)(pWep + 8);
    }
    if (self[0x1718] != 0) {
        u8* pInfo = *(u8**)(pWep + 0x15a8);
        if (pInfo[0x275] != 0) {
            u8 bFlag = (*(s32*)(pWep + 0x2750) == 2 && pInfo[0x274] != 0) ? 1 : 0;
            ((IWeaponEventEffStub*)self)->OnEquipPost(pWep, 0x317, g_flEquipAnimTimeEff, g_flEquipAnimTimeEff, bFlag);
        }
    }
}


// --- Single-Branch (jcc=1) Playlist, Player Stats, and Script Object Releases ---

struct IPlaylistExtEffStub {
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2) // 91 slots (+0x2d8)
    virtual const char* GetCurrentPlaylist() = 0;                        // +0x2d8
    VPAD4(f) VPAD4(g)                                                    // 8 slots -> 100 (+0x318? wait 91+1+7=99 -> 0x318)
};

struct IPlaylistExt2EffStub {
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2) // 91 slots (+0x2d8)
    virtual const char* GetCurrentPlaylist() = 0;                        // +0x2d8
    VPAD4(f) VPAD1(g0) VPAD1(g1) VPAD1(g2)                               // 7 slots -> 99 (+0x318)
    virtual const char* GetMapByName(const char* a, u8 b, const char* c) = 0; // +0x318
    VPAD1(h0) VPAD1(h1) VPAD1(h2)                                        // 3 slots -> 103 (+0x338)
    virtual const char* GetMapByIdx(u8 a, u8 b) = 0;                     // +0x338
    virtual const char* GetMapByPair(const char* a, u8 b, u8 c) = 0;     // +0x340
};

struct ISQReleaseEffStub {
    virtual void Destroy(s32 nFlags) = 0; // +0x00
};

struct IMemAllocFreeEffStub {
    VPAD4(a) VPAD1(b0)
    virtual void Free(void* p) = 0; // +0x28
};

struct IEntAttach2EffStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1) // 54 slots (+0x1b0)
    virtual s32 LookupAttachment(const char* pszName) = 0;      // +0x1b0
};

extern "C" {
extern IPlaylistExt2EffStub* g_pPlaylistExtEff;
extern const char g_szPlaylistMapWarnA[];
extern const char g_szPlaylistMapWarnB[];
extern const char g_szPlaylistMapWarnC[];
extern s32 g_nAttrBaseOffAEff;
extern s32 g_nAttrStrideAEff;
extern u32 g_nAttrFieldOffAEff;
extern s32 g_nAttrBaseOffBEff;
extern s32 g_nAttrStrideBEff;
extern u32 g_nAttrFieldOffBEff;
extern const char g_szRingNegWarnEff[];
extern u32 g_nRingCurIdxEff;
extern u32 g_arrRingStatsEff[];
extern s64 g_nSQTotalMemEff;
extern s64 g_arrSQPerVMMemEff[];
extern IMemAllocFreeEffStub* g_pMemAllocEff;
extern const char g_szWepAttachA[];
extern const char g_szWepAttachB[];
extern u32 g_nMoveLimitOffA;
extern u32 g_nMoveLimitOffB;
extern u32 g_nMoveLimitOffC;

IMemAllocFreeEffStub* GetMemAllocEff();
u8 Playlist_GetBoolEff(const char* pszKey, u8 bDef);
void SQ_PushBoolEff2(SQVMStub* v, u8 bVal);
void* SQ_ReallocScratchEff(void* pOld, s32 nOld, s32 nNew, u32 nTag);
}

// --- Loop-Free Particle Simulation, Physics & Entity Helpers ---

#include <immintrin.h>

struct Vec3Eff2 {
    f32 x, y, z;
};

struct Vec4Eff2 {
    f32 x, y, z, w;
};

struct EntHandleSlotEff2 {
    void* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad0c;
    u64 m_nPad10[4];
}; // sizeof = 0x30

struct IPartMgrAttrEff2 {
    VPAD16(a) VPAD4(b)                                  // 20 slots (+0xa0)
    virtual s32 LookupAttr(const char* pszName) = 0;    // +0xa0
};

struct IPartRenderCtxEff2 {
    VPAD1(p0)
    virtual void Release() = 0;                         // +0x08
    VPAD64(a) VPAD16(b) VPAD16(c) VPAD1(d0)             // 97 slots -> 97 (+0x308)
    virtual void DrawA(void* pDesc, void* pArg, s32 nArg, u8 bFlag) = 0; // +0x308
    VPAD1(e0) VPAD1(e1) VPAD1(e2)                       // 3 slots -> 101 (+0x328)
    virtual void DrawB(void* pDesc, void* pArg, s32 nArg, u8 bFlag) = 0; // +0x328
    VPAD1(f0) VPAD1(f1) VPAD1(f2)                       // 3 slots -> 105 (+0x348)
    virtual void DrawC(s32 nStart, s32 nCount, s32 nArg, u8 bFlag, void* pArg) = 0; // +0x348
    virtual void UploadData(s32 nId, void* pData, s32 nBytes) = 0; // +0x350
};

struct IPartMatSysEff2 {
    VPAD64(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1)     // 74 slots (+0x250)
    virtual u32 GetRenderFlags() = 0;                   // +0x250
    VPAD16(e0) VPAD16(e1) VPAD16(f) VPAD1(g0) VPAD1(g1) VPAD1(g2)   // 51 slots -> 126 (+0x3f0)
    virtual IPartRenderCtxEff2* GetRenderContext() = 0; // +0x3f0
};

struct IPartOpSimDispatchEff2 {
    VPAD16(a0) VPAD16(a1) VPAD4(b)                      // 36 slots (+0x120)
    virtual void SimScalar(void* pColl, s32 nStart, s32 nCount, s32 nArg5, void* pCtx) = 0; // +0x120
    virtual void SimSIMD(void* pColl, s32 nStart, s32 nCount, s32 nArg5, void* pCtx) = 0;   // +0x128
};

struct IPartEventSysEff2 {
    VPAD4(a0) VPAD4(a1) VPAD4(b) VPAD1(c0)              // 13 slots (+0x68)
    virtual void* GetAssetA(u16 nId, s32 nZero) = 0;    // +0x68
    VPAD4(d)                                            // 4 slots -> 18 (+0x90)
    virtual void* GetAssetB(u16 nId) = 0;               // +0x90
    VPAD4(e)                                            // 4 slots -> 23 (+0xb8)
    virtual void SetOrigin(void* pPos) = 0;             // +0xb8
    virtual void SetScale(f32 flScale, s32 nZero) = 0;  // +0xc0
    virtual void Dispatch(s32 nZero, void* pEvt, void* pArg3, s32 nArg4) = 0; // +0xc8
};

struct PartDrawRangeRecEff2 {
    u64 m_nPad00;
    u8* m_pEntry;
    u64 m_nPad10;
}; // sizeof = 0x18

struct PartDrawDesc24Eff2 {
    Vec4Eff2 m_v0;
    u32 m_nStart;
    u32 m_nCount;
};

struct PartEventDataEff2 {
    void* m_pA;      // +0x00
    void* m_pB;      // +0x08
    u64 m_nZ10;      // +0x10
    u64 m_nZ18;      // +0x18
    Vec4Eff2 m_row0; // +0x20
    Vec4Eff2 m_row1; // +0x30
    Vec4Eff2 m_row2; // +0x40
    s32 m_nNegOne;   // +0x50
    u32 m_nVal18;    // +0x54
    u16 m_nVal14;    // +0x58
    u16 m_nZero5a;   // +0x5a
    u16 m_nArg5;     // +0x5c
    u16 m_nPad5e;
    u8 m_nByte20;    // +0x60
    u8 m_pad61[7];
};

struct IPlayerNetNotifyEff2 {
    virtual void OnChanged(void* pField) = 0; // +0x00
};

struct CPlayerVecHelperEff2 {
    Vec3Eff2 GetViewVecAOut();
};

extern "C" {
extern const f32 g_arrZeroDirEff2[3];
extern const f32 g_flOneEff2;
extern Vec3Eff2 g_vecPlayerViewAEff2;
extern Vec3Eff2 g_vecPlayerViewBEff2;
extern u8* g_pPartMgrEff2;
extern u8* g_pPartSysTableEff2;
extern void* g_pScriptVMEff2;
extern u8* g_pGlobalsEff2;
extern const f32 g_flGrenadeMinTimeEff2;
extern EntHandleSlotEff2 g_arrEntHandlesEff2[];
extern IPartMatSysEff2* g_pPartMatSysEff2;
extern u32 g_nCurPartBufIdEff2;
extern u32 g_arrPartBufIdsEff2[];
extern u8 g_PartUploadTagA[];
extern u8 g_PartUploadTagB[];
extern u8 g_bPartDrawEnabledEff2;
extern PartDrawRangeRecEff2* g_pPartDrawRangesEff2;
extern PartDrawDesc24Eff2 g_PartDrawDescEff2;
extern u32 g_nPartDrawStrideEff2;
extern u32 g_nPartDrawBaseOffEff2;
extern u8 g_PartDrawTagEff2[];
extern u32 g_nPartDrawExtraEff2;
extern void* g_pPartEventSysA;
extern void* g_pPartEventSysB;
extern IPartEventSysEff2* g_pPartEventSysC;

u8 dMass_SetTrimeshRawEff2(f32* pMass, void* pA, s32 nB, void* pC, s32 nD);
void dMass_CheckEff2(f32* pMass);
void CPlayer_ComputeViewAEff2(u8* self, Vec3Eff2* pOut, u8 bFlag);
void CPlayer_ComputeViewBEff2(u8* self, Vec3Eff2* pOut);
void CStudioHdr_GetSeqMoveEff2(void* pHdr, s32 nSeq, void* pPose, Vec3Eff2* pOut);
void dxSweepSpace_UnlinkEff2(u8* self, void* pSlot);
void dxSpace_RemoveEff2(u8* self, u8* pGeom);
u8 PartSysPool_IsValidEff2(void* pPool, u16 nHandle);
void* PartSysPool_GetEff2(void* pPool, u16 nHandle);
void* CBaseEntity_GetScriptObjEff2(u8* self);
void SQ_CallScriptFuncEff2(void* pVM, void* pFn, void* pArgs, s32 nArgs, void* pA, void* pB);
void CPlayer_GetEyePosEff2(u8* pPlayer, Vec3Eff2* pOut);
void CPlayer_SetFlagEff2(u8* pPlayer, s32 nFlag, s32 nZero);
void CGameMovement_UpdateEff2(u8* self, s32 nZero);
u8 CPlayer_CheckStateEff2(u8* pPlayer);
void* CWeapon_GetScriptDataEff2(u8* self);
s32 WeaponMod_FindIdxEff2(void* pMod, void* pData, s32 nType, s32 nNegOne, void* pZero);
void WeaponMod_EvalFloatEff2(void* pOwner, void* pMod, s32 nIdx, f32* pOut);
f32 CPlayer_GetBaseSpeedEff2(u8* self);
f32 CPlayer_GetSpeedMultAEff2(u8* self, s32 nMode);
f32 CPlayer_GetSpeedMultBEff2(u8* self, s32 nMode);
void CPropDoor_DetachOwnerEff2(void* pOwner, u8* self, s32 nZero);
void CPropDoor_CleanupEff2(void* pSub);
void CPropDoor_BaseDtorEff2(u8* self);
f32 CPlayer_GetZoomFracEff2(u8* self);
void ParticleRender_PreUploadEff2(void* a1, void* a2, void* a3, void* a4, s32 nArg5);
u8 PartUpload_CheckA(void* pTag, u8* pDesc, s64 nNegOne, s32 nZero);
void PartUpload_CheckB(void* pTag, u8* pDesc, s64 nNegOne, s32 nZero, void* pZero, u8 bOne);
void CParticleCollection_GetCPPosEff2(void* pColl, s32 nCP, f32 flTime, Vec3Eff2* pOut);
}


// --- Entity List, Debug Naming, Physics Destroy & Particle Operator Helpers ---

struct CEntListSlot48Eff3 {
    void* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad0c;
    CEntListSlot48Eff3* m_pPrev;
    CEntListSlot48Eff3* m_pNext;
    u64 m_nPad20[2];
};

struct IHandleEntEff3 {
    virtual void SetRefEHandle(u32* pHandle) = 0; // +0x00
};

struct IEntListNotifyEff3 {
    VPAD1(p0) VPAD1(p1)
    virtual void OnRemoveEntity(void* pEnt, u32* pHandle) = 0; // +0x10
};

struct IEntDebugInfoEff3 {
    VPAD64(a) VPAD4(b) VPAD1(c0) VPAD1(c1)        // 70 slots (+0x230)
    virtual u8 IsType230() = 0;                    // +0x230
    VPAD1(d0) VPAD1(d1)                            // 2 slots -> 73 (+0x248)
    virtual u8* AsWeaponObj() = 0;                 // +0x248
    VPAD16(e) VPAD1(f0) VPAD1(f1) VPAD1(f2)        // 19 slots -> 93 (+0x2e8)
    virtual u8 IsPlayer() = 0;                     // +0x2e8
    virtual u8 IsTouchFilterA() = 0;               // +0x2f0
    VPAD1(g0)                                      // 1 slot -> 96 (+0x300)
    virtual u8 IsTouchFilterB() = 0;               // +0x300
};

struct IPhysMgrEff3 {
    VPAD4(a)                                       // 4 slots (+0x20)
    virtual void OnRemoveObj(void* pObj) = 0;      // +0x20
};

struct IPhysObjEff3 {
    VPAD4(a) VPAD4(b) VPAD4(c) VPAD1(d0)           // 13 slots (+0x68)
    virtual void SetOwner(void* pNull) = 0;        // +0x68
};

struct CParticleCP70Eff3 {
    u32 m_pos[3];
    u32 m_prevPos[3];
    u8 m_pad18[0x58];
};

extern "C" {
extern u32 g_nDebugNameRingIdxEff3;
extern char g_arrDebugNameRingEff3[8][0x80];
extern const char g_szNullEntNameEff3[];
extern const char g_szEmptyStrEff3[];
extern const char g_szDebugNameWithSubFmtEff3[];
extern const char g_szDebugNameNoSubFmtEff3[];
extern const char g_szDTBoundsRowWarnEff3[];
extern const char g_szDTBoundsColWarnEff3[];
extern const char g_szDTTypeMismatchWarnEff3[];
extern const char* g_arrDTTypeNamesEff3[];
extern u8* g_pGlobalsEff3;
extern u8 g_PhysMgrGlobalEff3[];
extern IPhysMgrEff3* g_pPhysMgrPtrEff3;
extern u8* g_pPhysDeferCheckEff3;
extern u8 g_bPhysDeferFlagAEff3;
extern u8 g_bPhysDeferFlagBEff3;
extern u8 g_PhysDeferQueueEff3[];
extern u8* g_pPartMgrAttrEff3;
extern u8* g_pGlobalsNetEff3;

u16 Weapon_GetInvalidClassIdEff3();
void V_snprintf_Eff3(char* pBuf, s32 nMax, const char* pszFmt, ...);
u8* SQ_GetDatatableHeaderEff3(SQVMStub* v);
void SQ_PushEntityEff3(SQVMStub* v, u8* pEnt);
void CUtlBuffer_GrowEff3(u8* pBuf, s64 nDelta);
void CPlayer_FlushLogPairEff3(u8* self, void* pA, void* pB);
void CUtlBuffer_ResetEff3(u8* pBuf, s32 a, s32 b);
void PhysObj_DestroyImmediateEff3(void* pObj);
void PhysDeferQueue_PushEff3(void* pQueue, void** ppObj);
u8* CBaseCombatChar_GetActiveWeaponEff3(u8* self);
u8 CBaseEntity_IsTouchIgnoredEff3(u8* pEnt);
void StdString_DtorEff3(u8* pStr);
void CBaseEntity_SpawnBaseEff3(u8* self);
void CBaseEntity_PostSpawnNetEff3(u8* self);
void CCollisionProperty_SetSolidFlagsEff3(u8* pColl, u32 nFlags);
void CCollisionProperty_UpdateBoundsEff3(u8* pColl);
void CCollisionProperty_MarkDirtyEff3(u8* pColl);
void CCollisionProperty_SetSolidTypeEff3(u8* pColl, u32 nType);
}

// --- Wave 5 Batch C: Loop-Free XMM, Physics, ODE Joint & Particle Operator Functions ---
#include <math.h>
typedef double f64;

struct Vec3Eff4 {
    f32 x, y, z;
};

struct Vec4Eff4 {
    f32 x, y, z, w;
};

struct Simd4Eff4 {
    __m128 v;
};

struct IVFuncD0Eff4 {
    VPAD16(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1) // 26 slots (+0xd0)
    virtual f32 GetMass() = 0;                       // +0xd0
};

struct IEntIsPlayerEff4 {
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD4(e) VPAD1(f0) // 93 slots (+0x2e8)
    virtual u8 IsPlayer() = 0;                                // +0x2e8
};

struct IClientNetEff4 {
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD16(d) VPAD4(e) VPAD4(f) VPAD1(g0) VPAD1(g1) // 170 slots (+0x550)
    virtual void SendFloat(void* pClient, s32 a, s32 b, f32 flVal) = 0;            // +0x550
};

struct IPhysImpactTargetEff4 {
    virtual void* GetObject() = 0; // +0x00
};

struct IPhysImpactCB_Eff4 {
    VPAD64(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1)                                  // 102? Wait: 0x1f0 / 8 = 62 slots!
};

struct IPhysImpactObjEff4 {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD4(e) VPAD4(f) VPAD1(g0) VPAD1(g1) // 62 slots (+0x1f0)
    virtual void OnImpact(void* pState, void* pInfo, void* pFlag) = 0;            // +0x1f0
};

struct IDirtyGeomEff4 {
    VPAD1(p0)
    virtual void UpdateBounds() = 0; // +0x08
};

struct PhysEventMsgEff4 {
    u32 m_nZero0;
    u32 m_nPad4;
    u32 m_nVal8;
    u32 m_nPadC;
    s32 m_nNeg1;
    u32 m_nZero14;
};

struct JointLimotEff4 {
    f32 vel;
    f32 fmax;
    f32 lostop;
    f32 histop;
    f32 fudge_factor;
    f32 normal_cfm;
    f32 stop_erp;
    f32 stop_cfm;
    f32 bounce;
    s32 limit;
    f32 limit_err;
};

struct ODEWorldEff4 {
    u8 pad[0x30];
    f32 global_erp;
    f32 global_cfm;
};

struct ODEV4Eff4 {
    u64 lo;
    u64 hi;
};

extern "C" {
void PhysEvent_SendEff4(u8* pTarget, PhysEventMsgEff4* pMsg, void* pA, void* pB, f32 flVal);
void Player_SendEvent334Eff4(void* self, s32 nVal, f32 flVal);
f32 floorf(f32 x);
void SQ_ReleaseRefEff4(void* pVM, void* pCopy, s32 nTag);
void BaseAnim_ClearRefEff4(void* self);
void BaseAnim_MarkDirtyEff4(void* self, s32 nFlags);
void BaseAnim_PostSetEff4(void* self);
void BaseAnim_NotifySetEff4(void* self);
void Part_CullDistanceEff4(Vec3Eff4* pPos, f32 flDist, s32 nA, s32 nB, s32 nC, u8 bFlag);
void CollProp_WorldToLocalEff4(void* self, const Vec3Eff4* pIn, Vec3Eff4* pOut);
void CollProp_LocalToWorldEff4(void* self, const Vec3Eff4* pIn, Vec3Eff4* pOut);
void ErrorMsgEff4(const char* pszMsg);
f32 Player_GetCamBlendEff4(void* self);
void Player_GetCamBaseOffsetEff4(Vec3Eff4* pOut, void* self);
void PhysImpact_PreProcessEff4(void* self, void* pInfo);
void PhysImpact_BeginLockEff4();
void PhysImpact_InitStateEff4(u8* pState, void* pA, void* pB, f32 flDt, s32 nZero);
void PhysImpact_SetRayEff4(u8* pState, Vec3Eff4* pDir, Vec3Eff4* pPos, f32 flScale);
void PhysImpact_EndLockEff4();
void PhysDebug_AddBoxEff4(void* pMgr, s32 a, void* pSimd, s32 b, void* pCtx);

extern f32 g_flPiEff4;
extern f32 g_flInv2PiEff4;
extern f32 g_flTwoPiEff4;
extern f32 g_flMassRatioEff4;
extern void* g_pScriptVMEff4;
extern u32 g_nPlayerFlagOffEff4;
extern u32 g_nPlayerValOffEff4;
extern f32 g_flAnimInvalidTimeEff4;
extern u8* g_pGlobalsAnimEff4;
extern f32 g_flAnimRoundHalfEff4;
extern f32 g_flWrapOneEff4;
extern f32 g_flClampOneEff4;
extern f32 g_flODEInfinityEff4;
extern f32 g_flStepThreshEff4;
extern IClientNetEff4* g_pClientNetEff4;
extern const char g_szNotPlayerErrEff4[];
extern f32 g_flCamOneEff4;
extern f32 g_flNormOneEff4;
extern f32 g_flNormEpsEff4;
extern u32 g_nPlayerMaxSpeedOffEff4;
extern u32 g_nPlayerSpeedSubOffEff4;
extern u8* g_pGlobalsPhysEff4;
extern f32 g_flImpactScaleEff4;
extern u8* g_pConVarPhysDbgEff4;
extern void* g_vtable_PhysDbgCtxEff4;
extern u8 g_PhysDbgMgrEff4[];
}

// @decomp va=0x140bfb930 symbol=CPlayer_vfunc_334 status=cleaned name=CPlayer::vfunc_334 subsys=particles
extern "C" void CPlayer_vfunc_334(void* self, u8* pOther, void* unused, f32 flVal) {
    Player_SendEvent334Eff4(self, *(s32*)(pOther + 0x2930) + 1, flVal);
}

// @decomp va=0x140ae9060 symbol=shared_vfunc_ae9060 status=cleaned name=shared_vfunc_ae9060 subsys=particles
extern "C" void shared_vfunc_ae9060(void* self, u8* pDst, const f32* pSrc) {
    _mm_store_ss((f32*)(pDst + 0x70), _mm_load_ss(pSrc));
}

// @decomp va=0x140b46860 symbol=BaseAnim_ReleaseScriptObj status=cleaned name=sub_140b46860 subsys=particles
extern "C" void BaseAnim_ReleaseScriptObj(u8* self) {
    void* pVM = g_pScriptVMEff4;
    if (pVM) {
        u8* pObj = *(u8**)(self + 0x610);
        if (pObj) {
            alignas(16) f32 copy[4];
            __m128 v = _mm_loadu_ps((const f32*)pObj);
            (*(s32*)(pObj + 0x10))++;
            _mm_store_ps(copy, v);
            SQ_ReleaseRefEff4(pVM, copy, 0x1c);
            (*(s32*)(pObj + 0x10))--;
        }
    }
    BaseAnim_ClearRefEff4(self);
}

// @decomp va=0x140b51d80 symbol=BaseAnim_SetFloatFE4AndNotify status=cleaned name=sub_140b51d80 subsys=particles
extern "C" void BaseAnim_SetFloatFE4AndNotify(u8* self, f32 flVal) {
    if (*(f32*)(self + 0xfe4) != flVal) {
        *(f32*)(self + 0xfe4) = flVal;
        BaseAnim_MarkDirtyEff4(self, 8);
        BaseAnim_PostSetEff4(self);
    }
    BaseAnim_NotifySetEff4(self);
}

// @decomp va=0x140b4e6c0 symbol=BaseAnim_SetFloatFE4 status=cleaned name=sub_140b4e6c0 subsys=particles
extern "C" void BaseAnim_SetFloatFE4(u8* self, f32 flVal) {
    if (*(f32*)(self + 0xfe4) != flVal) {
        *(f32*)(self + 0xfe4) = flVal;
        BaseAnim_MarkDirtyEff4(self, 8);
        BaseAnim_PostSetEff4(self);
    }
}

// @decomp va=0x140be93a0 symbol=Player_CheckStatExceeded status=cleaned name=sub_140be93a0 subsys=particles
extern "C" bool Player_CheckStatExceeded(u8* self) {
    u8* pData = *(u8**)(self + 0x5f08);
    if (pData[g_nPlayerFlagOffEff4] == 0) {
        return false;
    }
    f32 flVal = *(f32*)(pData + g_nPlayerValOffEff4);
    if (flVal < 0.0f) {
        return true;
    }
    return flVal > (f32)*(s32*)(self + 0x5ab4);
}

// @decomp va=0x140b5d210 symbol=Anim_SetTimeTicks status=cleaned name=sub_140b5d210 subsys=particles
extern "C" void Anim_SetTimeTicks(u8* self, s32 nLayer, f32 flTime) {
    s32 nTicks;
    if (flTime == g_flAnimInvalidTimeEff4) {
        nTicks = -1;
    } else {
        nTicks = (s32)(flTime / *(f32*)(g_pGlobalsAnimEff4 + 0x44) + g_flAnimRoundHalfEff4);
    }
    if (nLayer < 0) {
        *(s32*)(self + 0x8c) = nTicks;
    } else {
        *(s32*)(*(u8**)(self + 0x98) + (s64)nLayer * 0x20 + 0x1c) = nTicks;
    }
}

// @decomp va=0x140bb61d0 symbol=ClientNet_SendPlayerFloat status=cleaned name=sub_140bb61d0 subsys=particles
extern "C" void ClientNet_SendPlayerFloat(u8* pEnt, s32 nA, s32 nB, f32 flVal) {
    if (pEnt && ((IEntIsPlayerEff4*)pEnt)->IsPlayer()) {
        g_pClientNetEff4->SendFloat(*(void**)(pEnt + 0x5ee8), nA, nB, flVal);
    } else {
        ErrorMsgEff4(g_szNotPlayerErrEff4);
    }
}

// --- Wave 5 Batch H2: Precache, KeyValues, Hitboxes, CombatChar & Entity Helpers ---
typedef signed char s8;

struct ISoundPrecacheEff6 {
    VPAD4(a) VPAD4(b)                                                           // 8 slots (+0x40)
    virtual void Precache(u8 bFlag, const char* pszName, s32 nNeg1, void* pNull) = 0; // +0x40
};

struct IScriptPostInitEff6 {
    VPAD16(a) VPAD4(b) VPAD4(c)                                                 // 24 slots (+0xc0)
    virtual void OnPostInit() = 0;                                              // +0xc0
};

struct IKeyValuesSysEff6 {
    VPAD1(p0)
    virtual u8* AllocKeyValues(s32 nSize) = 0;                                  // +0x08
    virtual void FreeKeyValues(void* pMem) = 0;                                 // +0x10
    VPAD1(p1)
    virtual const char* GetStringForSymbol(s32 nSym) = 0;                       // +0x20
    VPAD4(a) VPAD1(b0)                                                          // 5 slots -> 10 (+0x50)
    virtual s32 GetSymbolForString(s32* pCaseOut, const char* pszName, u8 bCreate) = 0; // +0x50
};

struct IModelInfoEff6 {
    VPAD1(p0)
    virtual void* GetModel(s32 nIdx) = 0;                                       // +0x08
};

struct IEntBoneMatEff6 {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) VPAD1(i0) // 285 slots (+0x8e8)
    virtual void GetBoneTransform(s32 nBone, void* pOutMat) = 0;                // +0x8e8
};

struct IDebugBoxEff6 {
    VPAD1(p0)
    virtual void AddBox(void* pMat, void* pMins, void* pMaxs, u32 r, u32 g, u32 b, u32 a, u8 bDepth, f32 flDur) = 0; // +0x08
};

struct ISoundGuardEff6 {
    virtual void Pop(s32 nSaved) = 0;                                           // +0x00
    virtual s32 Push() = 0;                                                     // +0x08
    VPAD1(p0)
    virtual void Flush(s32 nZero, s32 nOne) = 0;                                // +0x18
};

struct ICombatWepEff6 {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD64(e) VPAD1(f0) VPAD1(f1) VPAD1(f2) // 323 slots (+0xa18)
    virtual u8 CanUseWeapon(u8* pWep, s32 nZero) = 0;                           // +0xa18
    VPAD4(g) VPAD1(h0) VPAD1(h1) VPAD1(h2)                                      // 7 slots -> 331 (+0xa58)
    virtual u8* GetWeaponInvA() = 0;                                            // +0xa58
    virtual u8* GetWeaponInvB() = 0;                                            // +0xa60
    VPAD16(i) VPAD16(j)                                                         // 32 slots -> 365 (+0xb68)
    virtual void NotifySlotA(void* pField) = 0;                                 // +0xb68
    VPAD1(k0) VPAD1(k1)                                                         // 2 slots -> 368 (+0xb80)
    virtual void NotifySlotB(void* pField) = 0;                                 // +0xb80
};

struct ITouchMgrEff6 {
    VPAD1(p0)
    virtual u8* FindTouchList(u8* pEnt) = 0;                                    // +0x08
};

struct IClientConVarEff6 {
    VPAD16(a) VPAD16(b) VPAD16(c)                                               // 48 slots (+0x180)
    virtual const char* GetClientValue(s32 nIdx, const char* pszKey) = 0;       // +0x180
};

struct WepClassRec24Eff6 {
    u64 pad00;
    u64 pad08;
    u8* pInfo;
}; // sizeof = 0x18

struct AnimEntry32Eff6 {
    u64 f00;
    u64 f08;
    const char* pszName;
    u64 f18;
};

struct HashRegRecEff6 {
    void* pVtbl;
    const char* pszNameA;
    const char* pszNameB;
    u64 nZero18;
    u8 pad20[0x48];
    u64 nZero68;
};

extern "C" {
extern ISoundPrecacheEff6* g_pSoundPrecacheEff6;
extern const char g_szPrecache01Eff6[];
extern const char g_szPrecache02Eff6[];
extern const char g_szPrecache03Eff6[];
extern const char g_szPrecache04Eff6[];
extern const char g_szPrecache05Eff6[];
extern const char g_szPrecache06Eff6[];
extern const char g_szPrecache07Eff6[];
extern const char g_szPrecache08Eff6[];
extern const char g_szPrecache09Eff6[];
extern const char g_szPrecache10Eff6[];
extern const char g_szPrecache11Eff6[];
extern const char g_szPrecache12Eff6[];
extern const char g_szPrecache13Eff6[];
extern const char g_szPrecache14Eff6[];
extern void* g_pScriptVMPrecacheEff6;
extern u8* g_pGlobalsPrecacheEff6;
extern void* g_pScriptPostInitFnEff6;
extern s32 g_nPostInitCountEff6;
extern IScriptPostInitEff6** g_ppPostInitArrEff6;

extern u8 g_KeyValuesSysEff6[];
extern u8* g_pFileSysEff6;
extern void* g_pKVTargetMgrEff6;
extern const char g_szKVRootNameEff6[];
extern const char g_szKVPathIdEff6[];
extern const char g_szKVSubKeyTagEff6[];
extern const char g_szKVEmptyDefEff6[];
extern const char g_szKVLoadErrFmtEff6[];

extern IModelInfoEff6* g_pModelInfoEff6;
extern IDebugBoxEff6* g_pDebugBoxEff6;
extern u8 g_bHitboxColorREff6;
extern u8 g_bHitboxColorGEff6;
extern u8 g_bHitboxColorBEff6;
extern u8* g_pConVarHitboxDepthEff6;
extern f32 g_flPlayerActDefDurEff6;
extern const char g_szEmptyModelNameEff6[];
extern const char g_szAttachBadIdxWarnEff6[];
extern const char g_szAttachNoModelWarnEff6[];
extern f32 g_flAnimEventMaxCycleEff6;
extern u8 g_SoundGuardEff6[];
extern u8* g_pGlobalsSoundEff6;
extern u8 g_AnimStrPoolEff6[];
extern WepClassRec24Eff6* g_pWepClassArrEff6;
extern ITouchMgrEff6* g_pTouchMgrEff6;
extern void* g_pTouchFreeListEff6;
extern s32 g_nTouchFreeCountAEff6;
extern s32 g_nTouchFreeCountBEff6;
extern u8 g_bHashRegInitEff6;
extern u8 g_HashRegVtblEff6[];
extern const char g_szHashRegNameEff6[];
extern HashRegRecEff6 g_HashRegObjEff6;
extern IClientConVarEff6* g_pClientConVarEff6;
extern const char g_szClientFloatKeyEff6[];
extern f32 g_flClientMinEff6;
extern f32 g_flClientMaxEff6;

void SQ_CallPostInitEff6(void* pVM, void* pFn, void* a, s32 b, void* c, void* d);
u8 KV_LoadFromFileEff6(u8* pKV, void* pFS, const char* pszFile, const char* pszPathId, void* pNull);
s32 V_stricmpEff6(const char* a, const char* b);
const char* KV_GetStringEff6(u8* pKV, const char* pszKey, const char* pszDef);
void KV_ProcessEntryEff6(const char* pszVal, void* pMgr, void* pFS);
void WarningMsgEff6(const char* pszFmt, const char* pszArg);
void KV_CleanupEff6(u8* pKV);
void CBaseAnim_LockStudioHdrEff6(u8* self);
void* memcpy(void* dst, const void* src, u64 n);
u64 Wep_CollectModsEff6(u8* pWep, s32* pOutArr);
u8 AnimState_CheckLayerEff6(u8* pState, s32 nSlot, s32 nAct);
void Player_ResetLayerEff6(u8* self, s32 nSlot);
void Player_StartLayerEff6(u8* self, s32 nSlot, s32 nAct, f32 flA, f32 flB, f32 flC, u8 bFlag);
s32 CBaseAnim_LookupAttachEff6(u8* self, const char* pszName);
const char* CBaseEnt_GetModelNameEff6(u8* self);
f32 CBaseAnim_GetAttachDurInnerEff6(u8* self, u8* pHdr, s32 nIdx);
s32 CStudioHdr_GetAnimEventEff6(u8* pHdr, s32 nSeq, u8* pEvtOut, f32 flStart, f32 flEnd, s32 nIdx);
void Ent_EmitSoundAEff6(u8* self, u8* pSelf2, const char* pszName);
void Ent_EmitSoundBEff6(u8* self, const char* pszName);
s32 Player_LookupStatIdxEff6(const char* pszKey, u8* pFlagOut);
void Stat_ReadFloatEntEff6(void* pObj, const char* pszKey, s32 nIdx, f32* pOut);
void Stat_ReadFloatDefEff6(const char* pszKey, s32 nIdx, f32* pOut);
s32 Ent_LookupStatIdxEff6(u8* self, const char* pszKey);
s32 Anim_FindEntryEff6(u8* self, const char* pszName);
const char* StrPool_InternEff6(void* pPool, const char* pszStr);
void UtlVec32_GrowEff6(void* pVec, s32 nAdd);
u8 Ent_IsInHandleRangeEff6(u8* self, u8* pEnt);
void TouchLink_OnBreakEff6(u8* self, u8* pOther);
void TouchLink_ClearHeadEff6(u8* self, void* pNull);
void HashReg_RegisterEff6(u64 nHash, HashRegRecEff6* pObj);
f32 V_atofEff6(const char* pszStr);
}

struct AutoKVEff6 {
    u8* p;
    ~AutoKVEff6() {
        if (p) {
            KV_CleanupEff6(p);
            ((IKeyValuesSysEff6*)g_KeyValuesSysEff6)->FreeKeyValues(p);
        }
    }
};

// Keep the local array address and the null check visible to the optimizer.
template<class T>
static __forceinline T* LayerPointer(T* ptr)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(ptr))));
}

// @decomp va=0x140bfb820 symbol=CPlayer_vfunc_333 status=cleaned name=CPlayer::vfunc_333 subsys=particles
extern "C" void CPlayer_vfunc_333(u8* self, u8* pWep, s32 nAct, f32 flA, f32 flB, u8 bFlag) {
    u8* pState = *(u8**)(self + 0x7238);
    s32 arrMods[3];
    *(u64*)&arrMods[0] = 0xffffffffffffffffull;
    arrMods[2] = -1;
    u64 nNumMods = Wep_CollectModsEff6(pWep, arrMods);
    u32 nSavedCount = *(u32*)(pState + 0x12c);
    memcpy(pState + 0xe2 + (u64)nSavedCount * 2, LayerPointer(arrMods), nNumMods * 2);
    *(u32*)(pState + 0x12c) += (u32)nNumMods;
    s32 nSlot = *(s32*)(pWep + 0x2930);
    if (!(AnimState_CheckLayerEff6(pState, nSlot + 1, nAct) && 0.0f >= *(f32*)(self + (s64)nSlot * 4 + 0x61d8))) {
        Player_ResetLayerEff6(self, nSlot + 1);
        Player_StartLayerEff6(self, nSlot + 1, nAct, flA, flB, g_flPlayerActDefDurEff6, bFlag);
    }
    if (LayerPointer(pState)) {
        *(u32*)(pState + 0x12c) = nSavedCount;
    }
}

// @decomp va=0x140b47550 symbol=CBaseAnimating_GetAttachDuration status=cleaned name=sub_140b47550 subsys=particles
extern "C" f32 CBaseAnimating_GetAttachDuration(u8* self, const char* pszName) {
    if (!*(void**)(self + 0xfd8)) {
        const int modelIndex = *(s16*)(self + 0xde);
        if (g_pModelInfoEff6->GetModel(modelIndex)) {
            CBaseAnim_LockStudioHdrEff6(self);
        }
    }
    u8* pHdr = *(u8**)(self + 0xfd8);
    if (!pHdr || !*(void**)(pHdr + 8)) {
        DevWarning_Eff(g_szAttachNoModelWarnEff6, CBaseEnt_GetModelNameEff6(self));
        return 0.0f;
    }
    s32 nIdx = CBaseAnim_LookupAttachEff6(self, pszName);
    if (nIdx <= 0) {
        const char* pszClass = *(const char**)(self + 0x68);
        if (!pszClass) {
            pszClass = g_szEmptyModelNameEff6;
        }
        DevWarning_Eff(g_szAttachBadIdxWarnEff6, pszName, CBaseEnt_GetModelNameEff6(self), pszClass);
        return 0.0f;
    }
    return CBaseAnim_GetAttachDurInnerEff6(self, pHdr, nIdx);
}

// --- Wave 5 Batch G1: Entity Transmit Flags (vfunc_32 family), NetVar & Player Helpers ---

struct IModelInfoV32Eff5 {
    VPAD1(p0)
    virtual void* GetModel(s32 nIdx) = 0;         // +0x08
    VPAD4(a) VPAD4(b) VPAD1(c0) VPAD1(c1)         // 10 slots -> 12 (+0x60)
    virtual s32 GetModelType(void* pModel) = 0;   // +0x60
};

struct IEntV32Eff5 {
    VPAD16(a) VPAD16(b)                           // 32 slots (+0x100)
    virtual u32 GetParentFlags() = 0;             // +0x100
    VPAD16(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) // 60 slots -> 93 (+0x2e8)
    virtual u8 IsPlayer() = 0;                    // +0x2e8
};

struct IEntStat8E8Eff5 {
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD64(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD4(h) VPAD1(i0) // 285 slots (+0x8e8)
    virtual u32* GetHandleStat(u32* pOut, u32 nOff) = 0; // +0x8e8
};

struct StatFieldDesc32Eff5 {
    u64 pad00;
    u32 pad08;
    u32 m_nType;   // +0x0c
    u32 m_nOffset; // +0x10
    u32 pad14;
    u64 pad18;
}; // sizeof = 0x20

extern "C" {
extern IModelInfoV32Eff5* g_pModelInfoV32Eff5;
extern u8* g_pConVarV32GlobalEff5;
extern StatFieldDesc32Eff5 g_arrStatDescsEff5[];
extern const char g_szStatWrongTypeErrEff5[];
extern u8 g_RTTI_BaseEntEff5[];
extern u8 g_RTTI_SubEntEff5[];
extern u8* g_pGlobalsTickEff5;
extern f32 g_flNextThinkDeltaEff5;
extern f32 g_flHullZDefEff5;
extern u32 g_nHullOffBaseEff5;
extern u32 g_nHullOffAEff5;
extern u32 g_nHullOffBEff5;
extern f32 g_flAnimFracThreshEff5;

u8* CBaseEntity_GetParentWeaponEff5(u8* self);
u8 CPlayer_GetMoveTypeEff5(u8* self);
s32 Ent_LookupStatIdxEff5(u8* self, const char* pszName);
s32 Player_LookupStatIdxEff5(const char* pszName, u8* pFlagOut);
void Ent_UnlinkThinkEff5(u8* pSub);
void Ent_SetNextThinkEff5(u8* self, f32 flTime, s32 nZero);
void Player_InitBoundsEff5(Vec3Eff4* pOff, void* pMins, void* pMaxs);
void Player_PostClearStateEff5(u8* self);
u8* CBaseAnimating_GetModelPtrEff5(u8* self);
s32 CStudioHdr_GetSeqActEff5(u8* pHdr, s32 nSeq, void* pZero);
}

static __forceinline u32 ComputeBaseTransmitFlagsEff5(u8* self) {
    u32 flags = (*(u32*)(self + 0x624) != 0) ? 1u : 0u;
    void* pModel = g_pModelInfoV32Eff5->GetModel(*(s16*)(self + 0xde));
    bool bIsBrush = (pModel && g_pModelInfoV32Eff5->GetModelType(pModel) == 1);
    if (!bIsBrush) {
        flags |= 0x80u;
    }
    u32 hParent = *(u32*)(self + 0x310);
    u8* pParent = 0;
    if (hParent != 0xffffffffu) {
        EntHandleSlotEff2* pSlot = &g_arrEntHandlesEff2[hParent & 0xffffu];
        if (pSlot->m_nSerial == (hParent >> 16)) {
            pParent = (u8*)pSlot->m_pEnt;
        }
    }
    if (pParent && !((IEntV32Eff5*)self)->IsPlayer()) {
        u32 nParFlags = ((IEntV32Eff5*)pParent)->GetParentFlags();
        nParFlags &= (!bIsBrush ? 0x8fu : 0xfu);
        if (((IEntV32Eff5*)pParent)->IsPlayer()) {
            nParFlags |= 0x80u;
        }
        flags |= nParFlags;
    }
    return flags;
}



// ============================================================================
// Batch I: Entity, Player, Grenade, Think, and Script Helpers
// ============================================================================

struct Vec3Eff7 { f32 x, y, z; };

struct EntHandleSlotEff7
{
    void* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad;
    u8 _pad10[0x20];
}; // size 0x30

extern EntHandleSlotEff7 g_arrEntHandlesEff7[];

struct IEngineTraceEff7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void TraceRay(void* pRay, u32 nMask, void* pFilter, void* pTrace) = 0; // +0x18
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void _v6() = 0;
    virtual void ClipRayToEntity(void* pRay, void* pEnt, u32 nMask, void* pFilter, void* pTrace) = 0; // +0x38
};

struct ITraceFilterEff7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void AddPassEnt(void* pEnt) = 0; // +0x30
};

struct TraceFilterSimpleEff7
{
    void* vtbl;           // +0x00 (rsp+0x30)
    u32 m_nPad08;         // +0x08 (rsp+0x38)
    u32 m_nPad0c;
    u64 m_nZero10;        // +0x10 (rsp+0x40)
    u64 m_nZero18;        // +0x18 (rsp+0x48)
    s32 m_nCollisionGrp;  // +0x20 (rsp+0x50)
    u32 m_nPad24;
    void* m_pPassPtr;     // +0x28 (rsp+0x58)
    s64 m_nCap;           // +0x30 (rsp+0x60)
    s64 m_nGrow;          // +0x38 (rsp+0x68)
    u64 m_nZero40;        // +0x40 (rsp+0x70)
    u8 m_inlineBuf[0x80]; // +0x48 (rsp+0x78)
    u64 m_nTail0;         // +0xc8 (rsp+0xf8)
    void* m_pOwner;       // +0xd0 (rsp+0x100)
    u64* m_ppLink;        // +0xd8 (rsp+0x108)
};

struct TraceSurface16Eff7
{
    u64 a;
    u64 b;
};

extern IEngineTraceEff7* g_pEngineTraceEff7;
extern void* g_vtable_TraceFilterEff7;
extern __m128i g_vecInitTraceFilterEff7;
extern TraceSurface16Eff7 g_vecInitTraceSurfEff7;
extern "C" void Ray_InitEff7(void* pRay, const void* pStart, const void* pEnd, const void* pMins, const void* pMaxs, const void* pExtra);
extern "C" void* memset(void* dst, int val, size_t len);
#pragma function(memset)
extern "C" void TraceFilter_ReserveEff7(void* pVec);
extern "C" void TraceFilter_DestroyEff7(void* pFilter);

struct IImpactDispatchEff7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void _v6() = 0;
    virtual void _v7() = 0;
    virtual s32 LookupEffect(u8 bFlag, const char* pszName, s32 nDef, u64 zero) = 0; // +0x40
};

extern IImpactDispatchEff7* g_pImpactSysEff7;
extern const char g_szImpactEffA7[];
extern const char g_szImpactEffB7[];
extern u32 g_nOffViewEffA1;
extern u32 g_nOffViewEffA2;
extern u32 g_nOffViewEffB1;
extern u32 g_nOffViewEffB2;
extern u32 g_nOffViewEffC1;
extern u32 g_nOffViewEffC2;
extern u32 g_nOffViewEffD1;
extern u32 g_nOffViewEffD2;
extern "C" void Player_TraceViewEff7(u8* pState, u8* pPlayer, u8* pTraceOut);
extern "C" void Player_TraceImpactEff7(u8* pOrigin, f32 flStart, f32 flEnd, u8* pTraceOut);
extern "C" void Player_DispatchImpactEff7(u8* pTrace, s32 nUnused, s32 nEffIdx, u8* pPlayer, u64 nFlags);
extern "C" void Player_ApplyViewParamEff7(u8* pPlayer, u8* pPlayer2, void* pA, void* pB);
extern "C" void Player_ApplyViewParamFinalEff7(u8* pPlayer, u8* pPlayer2, void* pA, void* pB);

struct DamageEventEff7
{
    Vec3Eff7 m_vecPos;      // +0x00
    Vec3Eff7 m_vecDir;      // +0x0c
    u64 m_nZero18;          // +0x18
    __m128 m_vZero20;       // +0x20
    u32 m_nArg12;           // +0x30
    s32 m_nVictimIdx;       // +0x34
    s32 m_nAttackerIdx;     // +0x38
    f32 m_flScale;          // +0x3c
    u64 m_nZero40;          // +0x40
    u64 m_nZero48;          // +0x48
    u8 m_nHitGroup;         // +0x50
    u8 _pad51[3];
    u32 m_nArg8;            // +0x54
    u32 m_nZero58;          // +0x58
    u32 m_nOne5c;           // +0x5c
    u32 m_nArg6;            // +0x60
    u32 m_nZero64;          // +0x64
    u32 m_nArg10;           // +0x68
    u8 m_nZero6c;           // +0x6c
    u8 _pad6d[3];
    s32 m_nNegOne70;        // +0x70
    u8 _pad74[0xc];
    u8 m_nZero80;           // +0x80
};

extern const char g_szDmgEventEff7[];
extern "C" void DispatchDamageEventEff7(const char* pszName, DamageEventEff7* pEvt, u64 nMask);

struct GlobalsThinkEff7
{
    u8 _pad00[0x10];
    f32 m_flCurTime;      // +0x10
    u8 _pad14[0x2c];
    s32 m_nTickCount;     // +0x40
    f32 m_flTickInterval; // +0x44
};

extern GlobalsThinkEff7* g_pGlobalsThinkEff7;
extern "C" void Think_SetCurTimeEff7(GlobalsThinkEff7* pGlobals, s32 nTick, u8* pEnt, f32 flTime, s32 nNextTick);
extern "C" void Think_SetNextThinkEff7(u8* pEnt, f32 flTime, void* pCtx);
extern "C" void Think_CheckDispatchEff7(u8* pEnt, u8 bFlag);
extern "C" void Think_PostDispatchEff7(u8* pEnt, s32 nCtx, f32 flCurTime);

extern u32 g_hWorldEntEff7;
extern "C" void CombatChar_PreFilterHookEff7();
extern "C" void CombatChar_PostFilterHookEff7();
extern "C" void CombatChar_DoTraceEff7(u8* pThis, u8* pInfo, void* pFilter);

struct CombatFilterEff7
{
    void* vtbl;
    u32 nZero08;
    u32 nPad0c;
    u64 nZero10;
    u64 nZero18;
    u32 nZero20;
    u32 nPad24;
    void* pPassPtr;
    s64 nCap;
    s64 nGrow;
    u64 nZero40;
    u8 inlineBuf[0x80];
    u64 nZeroC8;
    u8 bZeroD0;
};

struct IAttachResetEff7
{
    virtual void ResetHandle(s32* pHandle) = 0;
};

extern "C" bool Player_HasAimParentEff7(u8* pPlayer);
extern "C" void Player_CalcAimLocalEff7(u8* pPlayer, Vec3Eff7* pOut, const Vec3Eff7* pIn);
extern "C" void Player_CalcAimWorldEff7(u8* pPlayer, Vec3Eff7* pOut, const Vec3Eff7* pIn);

extern "C" s32 Think_FindContextEff7(u8* pEnt, const char* pszName);
extern "C" s32 Think_AddContextEff7(u8* pEnt, const char* pszName);

struct CEntThinkEff7
{
    u8 _pad00[0x38];
    void* m_pfnThink;
    u8 _pad40[0x58];
    u8* m_pContexts;

    __declspec(noinline) void* SetThinkFunction(void* pfnThink, f32 flTime, const char* pszCtx);
};

extern "C" void Grenade_SetAbsAnglesEff7(u8* pEnt, const Vec3Eff7* pAng);
extern "C" void Grenade_SetLocalAnglesEff7(u8* pEnt, const Vec3Eff7* pAng);

// @decomp va=0x140b673d0 symbol=CBaseGrenade_vfunc_312 status=cleaned name=CBaseGrenade::vfunc_312 subsys=particles
extern "C" void CBaseGrenade_vfunc_312(u8* pEnt)
{
    f32 flA = *(f32*)(pEnt + 0x1640);
    if (flA > 0.0f)
    {
        *(f32*)(pEnt + 0x23ec) = flA;
    }
    else
    {
        flA = *(f32*)(pEnt + 0x23ec);
    }
    f32 flB = *(f32*)(pEnt + 0x163c);
    if (flB > 0.0f)
    {
        *(f32*)(pEnt + 0x23f0) = flB;
    }
    else
    {
        flB = *(f32*)(pEnt + 0x23f0);
    }
    if (flA != flB)
    {
        Vec3Eff7 vAng = *(Vec3Eff7*)(pEnt + 0x560);
        vAng.x = 0.0f;
        vAng.z = 0.0f;
        Grenade_SetAbsAnglesEff7(pEnt, &vAng);
        vAng = *(Vec3Eff7*)(pEnt + 0x3e8);
        vAng.x = 0.0f;
        vAng.z = 0.0f;
        Grenade_SetLocalAnglesEff7(pEnt, &vAng);
    }
}

#define VPAD1_E7(n) virtual void p_##n() = 0;
#define VPAD4_E7(n) VPAD1_E7(n##_0) VPAD1_E7(n##_1) VPAD1_E7(n##_2) VPAD1_E7(n##_3)
#define VPAD16_E7(n) VPAD4_E7(n##_0) VPAD4_E7(n##_1) VPAD4_E7(n##_2) VPAD4_E7(n##_3)
#define VPAD64_E7(n) VPAD16_E7(n##_0) VPAD16_E7(n##_1) VPAD16_E7(n##_2) VPAD16_E7(n##_3)

struct IEntTargetQueryEff7
{
    VPAD64_E7(a) VPAD64_E7(b) VPAD64_E7(c) VPAD64_E7(d)
    VPAD64_E7(e) VPAD16_E7(f)
    virtual u8* GetTargetInfo() = 0; // slot 332 = 0xa60
};

struct IEntStudioEff7
{
    VPAD16_E7(a) VPAD16_E7(b) VPAD16_E7(c) VPAD1_E7(d)
    virtual void* GetModelPtr() = 0; // slot 49 = 0x188
};

extern const char g_szEmptyAttachEff7[];
extern "C" const char* Studio_GetAttachmentNameEff7(void* pHdr, s32 nAttach);

extern "C" f32 fmodf(f32 x, f32 y);

extern u32 g_nOffDefaultFovEff7;

extern u8 g_TraceTypeTagEff7[];
extern const char g_szTraceNullErrEff7[];
extern "C" void* SQ_CheckUserDataEff7(void* pObj, void* pObj2, void* pTag);
extern "C" void SQ_ReportErrorEff7(const char* pszMsg);

extern "C" bool SQ_GetThisEntityEff7(u8* pVM, u8** ppOutEnt);
extern "C" void SQ_RaiseVmErrorEff7(void* pCtx, u8* pVM);

// @decomp va=0x140bc9c00 symbol=SQ_SetEntityExpireTime status=cleaned name=SQ_SetEntityExpireTime subsys=particles
extern "C" s32 SQ_SetEntityExpireTime(u8* pVM)
{
    u8* pEnt;
    if (!SQ_GetThisEntityEff7(pVM, &pEnt))
    {
        return -1;
    }
    u8* pStack = *(u8**)(pVM + 0x58);
    f32 flDelta = (*(u32*)(pStack + 0x10) == 0x5000004u) ? *(f32*)(pStack + 0x18) : (f32)(*(s32*)(pStack + 0x18));
    f32 flRes = 0.0f;
    if (flDelta != 0.0f)
    {
        flRes = (g_pGlobalsThinkEff7->m_flCurTime - *(f32*)(pEnt + 0x23c8)) + flDelta;
    }
    *(f32*)(pEnt + 0x24a8) = flRes;
    u8* pShared = *(u8**)(pVM + 0x60);
    if (*(s32*)(pShared + 0x4438) == 0)
    {
        return 0;
    }
    SQ_RaiseVmErrorEff7(*(void**)(pShared + 0x4428), pVM);
    return -1;
}

// ============================================================================
// Entity, Overlay, AnimState & GameMovement Helpers (Batch K)
// ============================================================================

#include <stdarg.h>

struct IEntNetNotifyEff8
{
    VPAD64(a) VPAD64(b) VPAD64(c) VPAD16(d) VPAD16(e) VPAD4(f) VPAD1(g0)
    virtual void OnNetVarChanged(void* pField) = 0; // slot 229 = 0x728
};

struct IEntVelCheckEff8
{
    VPAD64(a) VPAD64(b) VPAD16(c) VPAD4(d) VPAD4(e) VPAD4(f) VPAD1(g0) VPAD1(g1)
    virtual void GetVel(Vec3Eff2* pOut, s32 nZero) = 0; // slot 158 = 0x4f0
};

struct IEntImpactEff8
{
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)
    virtual void DispatchImpact(void* pHit, void* a3, void* a4, void* a5, u16 a6, void* a7, void* a8, void* a9, void* a10, s64 a11) = 0; // slot 91 = 0x2d8
};

struct IPlayerCheckEff8
{
    VPAD64(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD4(e) VPAD1(f0)
    virtual u8 IsPlayer() = 0; // slot 93 = 0x2e8
};

struct IDebugOverlayEff8
{
    VPAD4(a) VPAD4(b) VPAD1(c0) VPAD1(c1) VPAD1(c2)
    virtual void AddText(f32 x, f32 y, f32 dur, s32 r, s32 g, s32 b, s32 a, const char* pszText, s32 nZero) = 0; // slot 11 = 0x58
};

struct SOverlayStateEff8
{
    f32 x;       // +0x00
    f32 y;       // +0x04
    f32 dy;      // +0x08
    s32 nLine;   // +0x0c
};

struct ITraceFilterEff8
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void SetIgnore(void* pEnt) = 0; // +0x30
};

struct STraceFilterStackEff8
{
    void* pVtbl;             // +0x00 (rsp+0x20)
    s32 nGroup;              // +0x08 (rsp+0x28)
    u32 _pad0c;              // +0x0c
    void* pA;                // +0x10 (rsp+0x30)
    void* pB;                // +0x18 (rsp+0x38)
    s32 nExtra;              // +0x20 (rsp+0x40)
    u32 _pad24;              // +0x24
    void** pMem;             // +0x28 (rsp+0x48)
    s64 nCap;                // +0x30 (rsp+0x50)
    s64 nGrow;               // +0x38 (rsp+0x58)
    s64 nSize;               // +0x40 (rsp+0x60)
    void* arrInline[16];     // +0x48 (rsp+0x68..0xe8)
    void* pF0;               // +0xc8 (rsp+0xe8)
    void* pF1;               // +0xd0 (rsp+0xf0)
    void** ppOwnerSlot;      // +0xd8 (rsp+0xf8)
    void* pF3;               // +0xe0 (rsp+0x100)
};

extern "C" {
extern u8* g_pGlobalsEff8;
extern Vec3Eff2 g_vecOriginEff8;
extern IDebugOverlayEff8* g_pDebugOverlayEff8;
extern u32 g_nAnimDelayOffEff8;
extern void* g_vtable_TraceFilterGM8[];

void ScriptErrorEff8(const char* pszMsg);
u64* COM_GetPrintOptsEff8();
s32 __stdio_common_vsprintf_eff8(u64 opts, char* buf, size_t n, const char* fmt, void* loc, va_list va);
void UtlVec_EnsureCapEff8(void* pVec);
void GameMove_CheckStuckEff8(u8* pGM);
void TraceFilter_DtorEff8(void* pFilter);
}

// @decomp va=0x140b5f2b0 symbol=shared_vfunc_b5f2b0 status=cleaned name=shared_vfunc_b5f2b0 subsys=particles
extern "C" bool shared_vfunc_b5f2b0(IEntVelCheckEff8* pEnt)
{
    Vec3Eff2 v;
    pEnt->GetVel(&v, 0);
    if (g_vecOriginEff8.x == v.x && g_vecOriginEff8.y == v.y && g_vecOriginEff8.z == v.z)
        return false;
    return true;
}

// @decomp va=0x140b4d4f0 symbol=Ent_IsSpecialEventCode status=cleaned name=sub_140b4d4f0 subsys=particles
extern "C" bool Ent_IsSpecialEventCode(s32 nCode)
{
    switch (nCode)
    {
    case 0x48:
    case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
    case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
    case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
    case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e:
    case 0x5f: case 0x60: case 0x61: case 0x63: case 0x65:
    case 0x6b: case 0x6c: case 0x73:
        return true;
    default:
        return false;
    }
}


// ============================================================================
// Entity Lifecycle, Skydive, Highlight & Velocity Helpers (Batch L)
// ============================================================================

#include <intrin.h>

struct IBeamSpawnEff9
{
    VPAD16(a) VPAD4(b) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3)
    virtual void PostSpawn() = 0; // slot 24 = 0xc0
};

struct IPhysObjVelEff9
{
    VPAD16(a) VPAD16(b) VPAD4(c) VPAD4(d)
    virtual void SetVelocity(const Vec3Eff2* pVel, void* pAngVel) = 0; // slot 40 = 0x140
};

struct IEntVelVtblEff9
{
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD1(d0)
    virtual void* GetAnimObj() = 0; // slot 49 = 0x188
    VPAD16(e) VPAD4(f)
    virtual u8 IsNPC230() = 0;      // slot 70 = 0x230
    VPAD16(g) VPAD4(h) VPAD1(i0) VPAD1(i1)
    virtual u8 IsPlayer2E8() = 0;   // slot 93 = 0x2e8
};

struct SScriptArgEff9
{
    void* pVal;
    u32 nPad;
    u32 nType;
};

struct SColor4Eff9
{
    u8 r; u8 _p1[3];
    u8 g; u8 _p2[3];
    u8 b; u8 _p3[3];
    u8 a; u8 _p4[3];
};

struct SNetGlobalsEff9
{
    u8 _pad00[0x10];
    f32 flCurTime;       // +0x10
    u8 _pad14[0x64];
    u8* pEdictFlags;     // +0x78
};

extern "C" {
extern SNetGlobalsEff9* g_pNetGlobalsEff9;
extern void* g_pScriptCbEndFreefallEff9;
extern void* g_pScriptCbFreefall2Eff9;
extern void* g_pScriptCbFreefall1Eff9;
extern void* g_pScriptHostEff9;
extern Vec3Eff2 g_vecZeroEff9;
extern Vec3Eff2 g_angZeroEff9;
extern void* g_fnThinkPtrEff9;

void BaseEnt_SpawnMinimapEff9(u8* pEnt);
void BaseEnt_SpawnSharedEff9(u8* pEnt);
void BaseEnt_SpawnBeamEff9(u8* pEnt, s32 a, s32 b);
void Collision_SetSolidEff9(u8* pColl, s32 nSolid);
void BaseEnt_UpdateTransmitEff9(u8* pEnt);
void BaseEnt_AddEffectsEff9(u8* pEnt, s32 nEff);
void BaseEnt_SetNextThinkEff9(u8* pEnt, f32 flTime, const char* pszCtx);
void BaseEnt_SetAbsVelImplEff9(u8* pEnt, const Vec3Eff2* pVel);
void BaseEnt_SetAbsAngVelImplEff9(u8* pEnt, const Vec3Eff2* pVel);
void BaseEnt_SetParentEff9(u8* pEnt, u8* pParent, s32 nAttach, s32 nFlags);
void BaseEnt_SetLocalOriginEff9(u8* pEnt, const Vec3Eff2* pOrg);
void BaseEnt_SetLocalAnglesEff9(u8* pEnt, const Vec3Eff2* pAng);
void BaseEnt_ClearFreefallEff9(u8* pEnt);
void BaseEnt_CallFreefall1Eff9(u8* pEnt);
void* BaseEnt_GetScriptInstEff9(u8* pEnt);
void Script_InvokeCbEff9(void* pHost, void* pCb, SScriptArgEff9* pArgs, s32 nArgs, void* pRet, void* pCtx);
const char* BaseEnt_GetDebugNameEff9(u8* pEnt);
void ScriptErrorFmtEff9(const char* pszFmt, ...);
bool Highlight_IsValidEff9(u8* pEnt);
void Highlight_RefreshEff9(u8* pEnt);
bool Vec_IsValidEff9(const Vec3Eff2* pVec);
void Anim_OnVelocityChangedEff9(void* pAnim);
void Player_OnVelocityChangedEff9(u8* pEnt);
s32 V_stricmpEff9(const char* a, const char* b);
void ParseColorEff9(SColor4Eff9* pOut, const char* pszVal);
bool BaseEnt_KeyValueEff9(u8* pEnt, const char* pszKey, const char* pszVal);
}

static __forceinline void Ent_MarkEdictFlagEff9(u8* pEnt, short nBit)
{
    u16 nEdict = *(u16*)(pEnt + 0x58);
    if ((s16)nEdict != -1)
    {
        _InterlockedOr16((volatile short*)(g_pNetGlobalsEff9->pEdictFlags + (s64)(s16)nEdict * 2 + 0x40), nBit);
    }
}

