// @decomp-flags /fp:precise
// Particle operators, entity collision/movement, and script helper methods.

#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef float f32;
typedef double f64;

struct Vec3 {
    f32 x, y, z;
};

struct alignas(16) Vec4x2 {
    __m128 a;
    __m128 b;
};

#define VPAD1(n) virtual void p_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD16(n) VPAD4(n##_0) VPAD4(n##_1) VPAD4(n##_2) VPAD4(n##_3)
#define VPAD64(n) VPAD16(n##_0) VPAD16(n##_1) VPAD16(n##_2) VPAD16(n##_3)

struct IEngineStub {
    VPAD16(a) VPAD16(b) VPAD16(c)
    virtual const char* GetClientConVarValue(s32 nEntIdx, const char* pszName) = 0; // +0x180
    VPAD16(d) VPAD16(e) VPAD4(f) VPAD4(g) VPAD1(h0)
    virtual u8 HasPlaylist(const char* pszName) = 0; // +0x2d0
    virtual const char* GetCurrentPlaylistName() = 0; // +0x2d8
    virtual const char* GetPlaylistVar(const char* pszKey) = 0; // +0x2e0
    VPAD4(i) VPAD1(j0) VPAD1(j1)
    virtual const char* GetPlaylistGamemodeVar(const char* pszName, u8 idx, const char* pszKey) = 0; // +0x318
    VPAD1(k0) VPAD1(k1) VPAD1(k2)
    virtual const char* GetCurrentPlaylistGamemodeVarByIdx(u8 a, u8 b) = 0; // +0x338
    virtual const char* GetPlaylistGamemodeVarByIdx(const char* pszName, u8 a, u8 b) = 0; // +0x340
};

struct IEngineTimescaleStub {
    VPAD64(a) VPAD64(b) VPAD4(c) VPAD1(d0) VPAD1(d1) VPAD1(d2)
    virtual void SetTimescale(f32 flScale) = 0; // +0x438
};

struct IModelInfoStub {
    VPAD1(a0)
    virtual void* GetModel(s32 nModelIndex) = 0; // +0x08
};

struct IBaseAnimatingStub {
    VPAD16(a) VPAD16(b) VPAD16(c) VPAD4(d) VPAD1(e0) VPAD1(e1)
    virtual s32 LookupAttachment(const char* pszName) = 0; // +0x1b0
};

struct ISaveStub {
    VPAD1(a0) VPAD1(a1)
    virtual void WriteFields(void* pData, const void* pMap) = 0; // +0x10
    VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1)
    virtual u16 GetVersion() = 0; // +0x68
};

struct IPhysRestoreStub {
    VPAD16(a) VPAD16(b) VPAD4(c) VPAD4(d) VPAD4(e)
    virtual void* GetPhysObj() = 0; // +0x160
};

struct IPhysicsObjectStub {
    VPAD16(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1)
    virtual f32 GetMass() = 0; // +0xd0
};

struct IDebugOverlayStub {
    VPAD16(a) VPAD4(b) VPAD4(c) VPAD1(d0) VPAD1(d1)
    virtual void AddBoxOverlay(const void* a, const void* b, u32 c, u32 d, u32 e, u32 f, u8 g, f32 h) = 0; // +0xd0
};

struct INotify0Stub {
    virtual void Notify(void* pVar) = 0; // +0x00
};

struct IEntityEventStub {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual void OnClear(void* pEnt) = 0; // +0x18
};

struct IServerFlagStub {
    VPAD16(a)
    virtual void SetFlag(bool bVal) = 0; // +0x80
};

struct CGlobalVarsStub {
    u8 pad0[0x10];
    f32 m_flCurTime;     // +0x10
    u8 pad1[0x1c];
    f32 m_flFrameTime;   // +0x30
    u8 pad2[0x08];
    s32 m_nGameState;    // +0x3c
};

struct CVarIntStub {
    u8 pad0[0x6c];
    s32 m_nValue;
};

struct CSQVMStub {
    u8 pad0[0x54];
    s32 m_nStackBase;    // +0x54
    u8* m_pStackBasePtr; // +0x58
    u8* m_pSharedState;  // +0x60
    u8 pad1[0x10];
    s32 m_nTop;          // +0x78
    u8 pad2[0x0c];
    u8* m_pStackVals;    // +0x88
};

struct CSQSharedStateStub {
    u8 pad0[0x4428];
    void* m_pErrorCtx;   // +0x4428
    u8 pad1[0x08];
    s32 m_nErrorFlag;    // +0x4438
};

struct CPlayerSettingsStub {
    u8 pad0[0x5f08];
    u8* m_pSettings;     // +0x5f08
    u8 pad1[0x224];
    f32 m_flScale;       // +0x6134
    u8 pad2[0x148];
    s32 m_nMoveMode;     // +0x6280
    u8 pad3[0x378];
    Vec3 m_vecStandMin;  // +0x65fc
    Vec3 m_vecStandMax;  // +0x6608
    Vec3 m_vecDuckMin;   // +0x6614
    Vec3 m_vecDuckMax;   // +0x6620
};

struct CCollisionOuterStub {
    u8 pad0[0x58];
    u16 m_uEntIndex;     // +0x58
    u8 pad1[0x1d6];
    u32 m_nEFlags;       // +0x230
    u32 m_fFlags;        // +0x234
    u8 pad2[0x16c];
    s32 m_nSolidType;    // +0x3a4
    u32 m_nSolidFlags;   // +0x3a8
    u8 pad3[0x30];
    Vec3 m_vecAbsVel;    // +0x3dc
    u8 pad4[0x68];
    Vec3 m_vecAbsOrigin; // +0x450
    Vec3 m_vecAbsAngles; // +0x45c
};

struct CCollisionPropStub {
    u8 pad0[0x08];
    CCollisionOuterStub* m_pOuter; // +0x08
    Vec3 m_vecMins;                // +0x10
    Vec3 m_vecMaxs;                // +0x1c
    u32 m_nFlags;                  // +0x28
    u8 pad1[0x04];
    u8 m_bDirty;                   // +0x30
};

struct CTeamStub {
    u8 pad0[0xc64];
    s32 m_nVal0; // +0xc64
    s32 m_nVal1; // +0xc68
    s32 m_nVal2; // +0xc6c
    s32 m_nVal3; // +0xc70
};

struct CNpcDataEntry {
    u8 pad0[0x18e2];
    u8 m_bEnabled;
    u8 pad1[0x1e10 - 0x18e3];
};
static_assert(sizeof(CNpcDataEntry) == 0x1e10, "CNpcDataEntry");

struct CSaveRestoreNode {
    void* m_pObj;
    u8 pad0[0x10];
    CSaveRestoreNode* m_pNext;
};

struct CPhysUnlinkElem {
    u8 pad0[0x28];
    CPhysUnlinkElem* m_pPrev;
    CPhysUnlinkElem* m_pNext;
};
static_assert(sizeof(CPhysUnlinkElem) == 0x38, "CPhysUnlinkElem");

struct CHashNode {
    u8 pad0[0x08];
    struct CHashKey* m_pKey; // +0x08
    u8 pad1[0x60];
    CHashNode* m_pNext;      // +0x70
};

struct CHashKey {
    u8 pad0[0x08];
    s32 a;
    s32 b;
    s32 c;
};

struct CPhysJobEntry {
    u8 pad0[0x08];
    void* m_pObj;            // +0x08
    s32 m_nResult;           // +0x10
    u8 pad1[0x04];
    u8 m_Data[0x238];        // +0x18
};
static_assert(sizeof(CPhysJobEntry) == 0x250, "CPhysJobEntry");

struct CStudioHdrStub {
    u8 pad0[0x08];
    u8* m_pStudio;           // +0x08
    u8* m_pVirtual;          // +0x10
};

extern "C" {
    extern CGlobalVarsStub* g_pGlobals;
    extern IEngineStub* g_pEngine;
    extern IEngineTimescaleStub* g_pEngineTS;
    extern IModelInfoStub* g_pModelInfo;
    extern IDebugOverlayStub* g_pDebugOverlay;
    extern IServerFlagStub* g_pServerFlag;
    extern u32 g_nSettingsOffA;
    extern u32 g_nSettingsOffB;
    extern u32 g_nSettingsOffC;
    extern u32 g_nSettingsOffD;
    extern u32 g_nSettingsOffE;
    extern u32 g_nSettingsOffF;
    extern void* g_Vtable1;
    extern void* g_Vtable2;
    extern const char* g_ActNames[];
    extern CNpcDataEntry* g_pNpcData;
    extern CTeamStub** g_ppTeams;
    extern s32 g_nTeamCount;
    extern u8 g_bUseFrameTime;
    extern void* g_pParticleMgr;
    extern CVarIntStub* g_pCvar1;
    extern CVarIntStub* g_pCvar2;
    extern f32 g_RandomFloats[4096];
    extern u16 g_SaveVersion;
    extern u8 g_PhysSaveMap;
    extern void* g_pPhysWorld;
    extern u8 g_bPhysFlag1;
    extern u8 g_bPhysFlag2;
    extern u8 g_PhysDeferredList;
    extern void* g_pJobWaitTarget;
    extern void* g_pJobHelpPred;
    extern s32 g_SpatialDirtyIdx[0x4100];
    extern u16 g_SpatialDirtyFlags[0x4100];
    extern u16 g_SpatialDirtyHead;
    extern u64 g_SpatialDirtyState;
    extern u32 g_SpatialDirtyCount;
    extern u8 g_EntityEventTable[0x200];
    extern u8 g_SQNullObj;
    extern CSaveRestoreNode* g_pPhysRestoreList;
    extern f32 g_flPhysTimeA;
    extern f32 g_flPhysTimeB;
    extern f32 g_flPhysTimeC;
    extern u8 g_NameLookupTable;
    extern s32* g_pNameLookupEntries;
    extern s32 g_nHistoryHead;
    extern s32 g_HistoryGrid[100 * 0xa1];
    extern f32 g_DefaultVec3[3];
    extern u16 g_SharedWordTable[256];

    __declspec(noreturn) void XlengthError(const char* pszMsg);
    s32 SQ_HelperCall0(void* v);
    s32 SQ_HelperCall1(void* v);
    s32 SQ_HelperCall2(void* v);
    s32 SQ_HelperCall3(void* v);
    s32 SQ_HelperCall4(void* v, s32 n);
    s32 SQ_HelperCall5(void* v, s32 n);
    s32 SQ_CallVM(void* v, s32 nArgs, s32 bRetVal, s32 bRaiseError);
    void ErrorMsg0(const char* pszFmt);
    void ErrorMsg1(const char* pszFmt, const void* a);
    void ErrorMsg1Int(const char* pszFmt, s32 a);
    void ErrorMsg2(const char* pszFmt, const void* a, const void* b);
    void ErrorMsg2Int(const char* pszFmt, s32 a, s32 b);
    void ErrorMsg3StrIntStr(const char* pszFmt, const char* a, s32 b, const char* c);
    void ErrorMsg3StrIntInt(const char* pszFmt, const char* a, s32 b, s32 c);
    s32 BaseGrenadeVfunc63(void* p, void* pInfo, void* a, void* b);
    void BaseSharedB60980(void* p, void* a, s32 b, s32 c);
    void* GetEntB54880(void* p);
    void CollisionVfunc29(void* p);
    bool BaseGrenadeCanDo(void* p);
    void BaseGrenadeDoAction(void* p, s32 nAct, s32 nArg);
    void BaseGrenadeFinish(void* p);
    void EntityCalcAbsTransform(void* p);
    void EntityCalcAbsVelocity(void* p);
    void* EntityGetOwner(void* p);
    s32 CollisionVfunc17(void* p, void* pArg);
    s32 NameTableLookup(void* pTable, const char* pszKey);
    f32 PlayerGetJumpTime(void* p);
    f32 PlayerGetJumpHeight(void* p);
    void ParticleGetCPPos(void* pSys, s32 nCP, f32 flTime, void* pOut);
    bool SQArraySet(void* pArr, s32 idx, void* pVal);
    s32 SQThrowError(void* v, const char* pszMsg);
    void CBaseAnimating_LockStudioHdr(void* p);
    void PhysWakeObject(void* p);
    bool JT_HelpWithJobTypes(void* fn, void* a, s64 b, void* c);
    void JT_HelpWithJobTypesOrSleep(void* fn, void* a, s64 b, void* c, void* d, u8 e);
    void PhysProcessImmediate(void* p);
    void PhysEnqueueDeferred(void* pList, void** ppObj);
    void AngleMatrixHelper(Vec3* pIn, void* pOut);
    void SQCheckErrorCallback(void* pCtx, void* v);
    void PlayerAdjustVelocity(void* p, Vec3* pVel, u8 bFlag);
    void EntitySetAbsVelocity(void* p, Vec3* pVel);
    void* SQRealloc(void* p, u32 oldBytes, u32 newBytes, s32 tag);
    void* SQGetArgChecked(void* v, s32 type, s32 idx);
    void SQPushBool(void* v, u8 bVal);
    void SQPushFloat(void* v, f32 flVal);
    void SQPushVec(void* v, const void* pVec);
    void SQPushString(void* v, const char* psz, s32 len);
    void SQPushAsset(void* v, const char* psz, s32 len);
    bool SQGetEntity(void* v, void** ppEnt);
    bool PlaylistCheckFunc(const char* psz, u8 bFlag);
    s32 PhysJobEval(void* pObj, void* pData);
    f32 ParseFloatStr(const char* psz);
    bool TraceFilterCheck(void* pEnt, void* a, void* b, u32 c, s32 d);
    void PhysGetTransform(void* pObj, f32 flTime, void* pPos, void* pQuat);
    void QuatToAngles(void* pQuat, void* pAng);
    void AnglesCopyOut(void* pAng, void* pOut);
    void SQArrayResize(void* pArr, s32 nNewSize, void* pFill);
    void SQArrayShrink(void* pArr);
    f32 FloorF(f32 x);
    void ParticleGetCPOrientation(void* pSys, s32 nCP, u8 bFlag, void* pOut);
    void VectorVectors(void* pFwd, void* pRight, void* pUp);
    void ParticleSetCPOrientation(void* pSys, s32 nCP, void* pFwd, void* pRight, void* pUp);
    void BaseDecoySpawn(void* p);
    void SetCollisionBounds(void* pCol, const Vec3* pMins, const Vec3* pMaxs);
    bool StudioIsValid(void* pHdr);
    u8* StudioGetSeqDesc(void* pHdr, s32 nSeq);
    void PhysSaveObjEntry(s32 nCount, void* pObj, void* pSave, void* pField, s32 nExtra);
}

// @decomp va=0x140b2a600 symbol=Particle_ThrowVectorTooLong status=cleaned name=Particle_ThrowVectorTooLong subsys=particles
extern "C" __declspec(noinline) void Particle_ThrowVectorTooLong() {
    XlengthError("vector<T> too long");
}

// @decomp va=0x140ae9300 symbol=CParticleOperatorDefinition_vfunc_2_140AE9300 status=cleaned name=CParticleOperatorDefinition_vfunc_2 subsys=particles
extern "C" __declspec(noinline) void CParticleOperatorDefinition_vfunc_2_140AE9300(void* pSelf, u8* pDst, const Vec4x2* pSrc) {
    (void)pSelf;
    *(Vec4x2*)(pDst + 0x70) = *pSrc;
}

// @decomp va=0x140b14300 symbol=ParticleCollection_GetOpCtx status=cleaned name=ParticleCollection_GetOpCtx subsys=particles
extern "C" __declspec(noinline) u8* ParticleCollection_GetOpCtx(u8* pSelf, s32 nOp) {
    u8* pDef = *(u8**)(pSelf + 0x98);
    if (pDef) {
        u64* pOffsets = *(u64**)(pDef + 0x328);
        return *(u8**)(pSelf + 0x160) + pOffsets[nOp];
    }
    return nullptr;
}

// @decomp va=0x140bf2960 symbol=CPlayer_vfunc_96 status=cleaned name=CPlayer_vfunc_96 subsys=particles
extern "C" __declspec(noinline) bool CPlayer_vfunc_96(CPlayerSettingsStub* pSelf) {
    u32 val = *(u32*)(pSelf->m_pSettings + g_nSettingsOffA);
    return ((val & 0xfffffff9u) == 0) && (val != 6u);
}

// @decomp va=0x140b58b10 symbol=Entity_GetTargetNameOpt status=cleaned name=Entity_GetTargetNameOpt subsys=particles
extern "C" __declspec(noinline) const char* Entity_GetTargetNameOpt(void* pSelf) {
    u8* pEnt = (u8*)GetEntB54880(pSelf);
    if (pEnt) {
        const char* psz = *(const char**)(pEnt + 0x27a8);
        return (*psz != '\0') ? psz : nullptr;
    }
    return nullptr;
}

// @decomp va=0x140b44700 symbol=Entity_SetBit25Sub status=cleaned name=Entity_SetBit25Sub subsys=particles
extern "C" __declspec(noinline) void Entity_SetBit25Sub(u8* pSelf, u8 bClear) {
    pSelf[0xf0] = 1;
    u32* pFlags = (u32*)(pSelf - 0xfc0);
    if (bClear) {
        *pFlags &= ~(1u << 25);
    } else {
        *pFlags |= (1u << 25);
    }
}

// @decomp va=0x140bbedc0 symbol=CGameTimescale_vfunc_3 status=cleaned name=CGameTimescale_vfunc_3 subsys=particles
extern "C" __declspec(noinline) void CGameTimescale_vfunc_3(u8* pSelf) {
    *(u32*)(pSelf + 0x24) = 0;
    *(u64*)(pSelf + 0x2c) = 0;
    *(f32*)(pSelf + 0x18) = 1.0f;
    *(u64*)(pSelf + 0x1c) = 0x3f800000ULL;
    g_pEngineTS->SetTimescale(1.0f);
}

// @decomp va=0x140f514c0 symbol=CNPC_Bullseye_vfunc_460 status=cleaned name=CNPC_Bullseye_vfunc_460 subsys=particles
extern "C" __declspec(noinline) u8 CNPC_Bullseye_vfunc_460(u8* pSelf, u8 bFlag) {
    if (*(u32*)(pSelf + 0x5b4) & 0x400000u) return 1;
    if (!bFlag) {
        s32* pSub = *(s32**)(pSelf + 0x5980);
        if (pSub && *pSub == 0x41) return 0;
    }
    return g_pNpcData[*(s32*)(pSelf + 0x5b40)].m_bEnabled;
}

// @decomp va=0x140bb6080 symbol=Playlist_GetGamemodeVar status=cleaned name=Playlist_GetGamemodeVar subsys=particles
extern "C" __declspec(noinline) const char* Playlist_GetGamemodeVar(const char* pszName, s32 nMode, const char* pszKey) {
    const char* psz = g_pEngine->GetPlaylistGamemodeVar(pszName, (u8)nMode, pszKey);
    if (!psz) {
        ErrorMsg3StrIntStr("Can't find playlist '%s' gamemodes[%d] var '%s'\n", pszName, nMode, pszKey);
        return "";
    }
    return psz;
}

// @decomp va=0x140bb60f0 symbol=Playlist_GetCurrentGamemodeVarByIdx status=cleaned name=Playlist_GetCurrentGamemodeVarByIdx subsys=particles
extern "C" __declspec(noinline) const char* Playlist_GetCurrentGamemodeVarByIdx(s32 nA, s32 nB) {
    const char* psz = g_pEngine->GetCurrentPlaylistGamemodeVarByIdx((u8)nA, (u8)nB);
    if (!psz) {
        const char* pszCur = g_pEngine->GetCurrentPlaylistName();
        ErrorMsg3StrIntInt("Can't find playlist '%s' gamemodes[%d] maps[%d]", pszCur, nA, nB);
        return "";
    }
    return psz;
}

// @decomp va=0x140bb6160 symbol=Playlist_GetGamemodeVarByIdx status=cleaned name=Playlist_GetGamemodeVarByIdx subsys=particles
extern "C" __declspec(noinline) const char* Playlist_GetGamemodeVarByIdx(const char* pszName, s32 nA, s32 nB) {
    const char* psz = g_pEngine->GetPlaylistGamemodeVarByIdx(pszName, (u8)nA, (u8)nB);
    if (!psz) {
        ErrorMsg3StrIntInt("Can't find playlist '%s' gamemodes[%d] maps[%d]", pszName, nA, nB);
        return "";
    }
    return psz;
}

