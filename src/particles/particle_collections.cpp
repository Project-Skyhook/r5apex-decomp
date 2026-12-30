// Particle Collections, Client Entity Helpers & Script Damage Bindings
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_cast.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct CParticleSystemDef
{
    u8 _pad00[0x1d9];
    u8 m_bUseScriptSystem;       // +0x1d9
    u8 _pad1da[0x4e];
    void** m_ppControlPoints;    // +0x228
};

struct CParticleCollectionEx
{
    u8 _pad00[0x50];
    f32 m_flCurTime;             // +0x50
    u8 _pad54[0x08];
    s32 m_nActiveParticles;      // +0x5c
    f32 m_flDt;                  // +0x60
    u8 _pad64[0x34];
    CParticleSystemDef* m_pDef;  // +0x98
    u8 _padA0[0x0d];
    u8 m_nFlagsAD;               // +0xad
    u8 _padAE[0x03];
    u8 m_bFieldB1;               // +0xb1
    u8 _padB2[0xb6];
    CParticleCollectionEx* m_pNextSibling; // +0x168
    u8 _pad170[0x30];
    CParticleCollectionEx* m_pFirstChild;  // +0x1a0
    void* m_pRenderContext;                // +0x1a8
    u16 m_nScriptHandle;                   // +0x1b0
};

struct CParticleScriptMgr
{
    u8 _pad00[0x88];
    u64* m_pEntries;             // +0x88
};

struct CEntityHandleRef
{
    u8 _pad00[0x08];
    u32 m_nHandle;               // +0x08
};

struct IModelInfo
{
    virtual void V0() = 0;
    virtual void* GetModel(s32 nModelIndex) = 0; // +0x08
};

struct CCollisionOuter
{
    u8 _pad00[0xde];
    s16 m_nModelIndex;           // +0xde
};

struct CCollisionProp
{
    u8 _pad00[0x08];
    CCollisionOuter* m_pOuter;   // +0x08
    u8 _pad10[0x18];
    u32 m_nSolidFlags;           // +0x28
};

struct CGlobalState
{
    u8 _pad00[0x28];
    f32 m_flCurTime;             // +0x28
};

struct CWeaponData
{
    u8 _pad00[0x264];
    s32 m_nClassType;            // +0x264
};

struct CWeaponDefEntry
{
    u8 _pad00[0x10];
    CWeaponData* m_pData;        // +0x10
};
static_assert(sizeof(CWeaponDefEntry) == 0x18, "CWeaponDefEntry size mismatch");

struct CBaseEntityVtblBase
{
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0; virtual void _v14() = 0; virtual void _v15() = 0;
    virtual void _v16() = 0; virtual void _v17() = 0; virtual void _v18() = 0; virtual void _v19() = 0;
    virtual void _v20() = 0; virtual void _v21() = 0; virtual void _v22() = 0; virtual void _v23() = 0;
    virtual void _v24() = 0; virtual void _v25() = 0; virtual void _v26() = 0; virtual void _v27() = 0;
    virtual void _v28() = 0; virtual void _v29() = 0; virtual void _v30() = 0; virtual void _v31() = 0;
    virtual void _v32() = 0; virtual void _v33() = 0; virtual void _v34() = 0; virtual void _v35() = 0;
    virtual void _v36() = 0; virtual void _v37() = 0; virtual void _v38() = 0; virtual void _v39() = 0;
    virtual void _v40() = 0; virtual void _v41() = 0; virtual void _v42() = 0; virtual void _v43() = 0;
    virtual void _v44() = 0; virtual void _v45() = 0; virtual void _v46() = 0; virtual void _v47() = 0;
    virtual void _v48() = 0; virtual void _v49() = 0; virtual void _v50() = 0; virtual void _v51() = 0;
    virtual void _v52() = 0; virtual void _v53() = 0; virtual void _v54() = 0; virtual void _v55() = 0;
    virtual void _v56() = 0; virtual void _v57() = 0; virtual void _v58() = 0; virtual void _v59() = 0;
    virtual void _v60() = 0; virtual void _v61() = 0; virtual void _v62() = 0; virtual void _v63() = 0;
    virtual void _v64() = 0; virtual void _v65() = 0; virtual void _v66() = 0; virtual void _v67() = 0;
    virtual void _v68() = 0; virtual void _v69() = 0; virtual void _v70() = 0; virtual void _v71() = 0;
    virtual void _v72() = 0; virtual void _v73() = 0; virtual void _v74() = 0; virtual void _v75() = 0;
    virtual void _v76() = 0; virtual void _v77() = 0; virtual void _v78() = 0; virtual void _v79() = 0;
    virtual void _v80() = 0; virtual void _v81() = 0; virtual void _v82() = 0; virtual void _v83() = 0;
    virtual void _v84() = 0; virtual void _v85() = 0; virtual void _v86() = 0; virtual void _v87() = 0;
    virtual void _v88() = 0; virtual void _v89() = 0; virtual void _v90() = 0; virtual void _v91() = 0;
    virtual void _v92() = 0;
    virtual bool IsPlayer() = 0; // +0x2e8
    virtual void _v94() = 0; virtual void _v95() = 0; virtual void _v96() = 0; virtual void _v97() = 0;
    virtual void _v98() = 0; virtual void _v99() = 0; virtual void _v100() = 0; virtual void _v101() = 0;
    virtual void _v102() = 0; virtual void _v103() = 0; virtual void _v104() = 0; virtual void _v105() = 0;
    virtual void _v106() = 0; virtual void _v107() = 0; virtual void _v108() = 0; virtual void _v109() = 0;
    virtual void _v110() = 0; virtual void _v111() = 0; virtual void _v112() = 0; virtual void _v113() = 0;
    virtual void _v114() = 0; virtual void _v115() = 0; virtual void _v116() = 0; virtual void _v117() = 0;
    virtual void _v118() = 0; virtual void _v119() = 0; virtual void _v120() = 0; virtual void _v121() = 0;
    virtual void _v122() = 0; virtual void _v123() = 0; virtual void _v124() = 0; virtual void _v125() = 0;
    virtual void _v126() = 0; virtual void _v127() = 0; virtual void _v128() = 0; virtual void _v129() = 0;
    virtual void _v130() = 0; virtual void _v131() = 0; virtual void _v132() = 0; virtual void _v133() = 0;
    virtual void _v134() = 0; virtual void _v135() = 0; virtual void _v136() = 0; virtual void _v137() = 0;
    virtual void _v138() = 0; virtual void _v139() = 0; virtual void _v140() = 0; virtual void _v141() = 0;
    virtual void _v142() = 0; virtual void _v143() = 0;
    virtual struct CBaseEntityEx* GetProxyEntity() = 0; // +0x480
};

struct CBaseEntityEx : CBaseEntityVtblBase
{
    u8 _pad08[0x50];
    u16 m_nEdictIdx;             // +0x58
    u8 _pad5a[0x186];
    u32 m_nPackedSlots[8];       // +0x1e0
    u8 _pad200[0x30];
    u32 m_nEFlags;               // +0x230
    u8 m_nFlags234;              // +0x234
    u8 _pad235[0x1a7];
    Vector m_vecField3DC;        // +0x3dc
    u8 _pad3e8[0x5c];
    Vector m_vecOrigin444;       // +0x444
    Vector m_vecAbsOrigin;       // +0x450
    Vector m_angAbsRotation;     // +0x45c
    u8 _pad468[0x24];
    s32 m_nHealth48C;            // +0x48c
    u8 _pad490[0x09];
    u8 m_bDormant;               // +0x499
    u8 _pad49a[0xd2];
    Vector m_vecOffset56C;       // +0x56c
    u8 _pad578[0x58];
    s32 m_nEffect5D0;            // +0x5d0
    u8 m_bEffectActive5D4;       // +0x5d4
    u8 _pad5d5[0x4e3];
    s32 m_nFieldAB8;             // +0xab8
    s32 m_nFieldABC;             // +0xabc
    u8 _padac0[0x28];
    u64 m_nRealmMask;            // +0xae8
    u8 _padAf0[0x1f8];
    void* m_pPhysObjCE8;         // +0xce8
    u8 _padCF0[0x674];
    f32 m_flActiveTime;          // +0x1364
    u8 _pad1368[0x24c];
    f32 m_flWindowStart;         // +0x15b4
    f32 m_flWindowEnd;           // +0x15b8
    u8 _pad15bc[0x11c];
    u8 m_nWeaponSlot16D8[4];     // +0x16d8
    u8 _pad16dc[0x2ac];
    f32 m_flField1988;           // +0x1988
    f32 m_flField198C;           // +0x198c
    u8 _pad1990[0xa71];
    u8 m_bGrenadeFlag2401;       // +0x2401
    u8 _pad2402[0xce];
    Vector m_vecSavedPos24D0;    // +0x24d0
    u8 _pad24dc[0x280];
    s32 m_nState275C;            // +0x275c
    u8 _pad2760[0x1e8];
    u16 m_nWeaponDefIdx;         // +0x2948
    u8 _pad294a[0x31f6];
    s32 m_nAISettingsIdx;        // +0x5b40
    u8 _pad5b44[0x3c4];
    u8* m_pStateData;            // +0x5f08
    void** m_ppStateTable;       // +0x5f10
    u8 _pad5f18[0x36c];
    s32 m_nState6284;            // +0x6284
    u8 _pad6288[0x21];
    u8 m_bFlag62A9;              // +0x62a9
    u8 _pad62aa[0xa6a];
    u8 m_bFlag6D14;              // +0x6d14
    u8 _pad6d15[0x0f];
    u8 m_bFlag6D24;              // +0x6d24
};

struct CAISettingsRec
{
    u8 _pad00[0x10e4];
    s32 m_nField10E4;            // +0x10e4
    u8 _pad10e8[0xd28];
};
static_assert(sizeof(CAISettingsRec) == 0x1e10, "CAISettingsRec size mismatch");

struct CUtlFixedIntVec
{
    s32* m_pData;                // +0x00
    s32 m_nCount;                // +0x08
    s32 m_nCapacity;             // +0x0c
};

struct SQObjVal
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    void* m_pVal;                // +0x08
};

struct SQArrayObj
{
    u8 _pad00[0x48];
    SQObjVal* m_pData;           // +0x48
    s32 m_nSize;                 // +0x50
};

struct SQSharedStateEx
{
    u8 _pad00[0x4428];
    void* m_pErrorHandler;       // +0x4428
    u8 _pad4430[0x04];
    u8 m_bDebugFlag;             // +0x4434
    u8 _pad4435[0x03];
    s32 m_bHasError;             // +0x4438
};

struct SQVMEx
{
    u8 _pad00[0x58];
    SQObjVal* m_pStackBase;      // +0x58
    SQSharedStateEx* m_pShared;  // +0x60
    u8 _pad68[0xc8];
    s32 m_nNativeCalls;          // +0x130
    s32 m_nSuspended;            // +0x134
};

struct CTakeDamageInfo
{
    u8 _pad00[0x36];
    u8 m_bFlag36;                // +0x36
    u8 _pad37[0x15];
    u32 m_nField4C;              // +0x4c
    u8 _pad50[0x04];
    s32 m_nField54;              // +0x54
    s32 m_nField58;              // +0x58
    u32 m_nDamageType;           // +0x5c
    s32 m_nCustomDamage;         // +0x60
    s32 m_nDamageSourceId;       // +0x64
    u8 _pad68[0x0c];
    u32 m_nFlags74;              // +0x74
};

struct CScriptDamageInfo
{
    CTakeDamageInfo* m_pMutable; // +0x00
    const CTakeDamageInfo* m_pConst; // +0x08
};

extern "C" {
extern IModelInfo* g_pModelInfo;
extern CGlobalState* g_pServerGlobals_14D4EC368;
extern CAISettingsRec* g_pAISettings;
extern CWeaponDefEntry* g_pWeaponDefs;
extern CParticleScriptMgr* g_pParticleScriptMgr;
extern u32 g_nStateOffset;
extern u8 g_LookupTable[];
extern void** g_pLookupPtrs;
extern u8 g_ScriptDamageInfoType;
extern const char* g_pszDamageSourceNames[];
extern const char g_szEmptyString[];
extern const char g_szSlotRangeError[];
extern u8 g_bScriptFlag;
extern u8 g_StringPoolTable[];
extern u8 g_AttachMatrixBuf[];
extern u8 g_AttachOriginBuf[];

void CBaseEntity_OnRemoveBase(void* self);
void CBaseEntity_OnRemoveCleanup(void* self);
void CPlayer_StateHelper(void* pStateData, void* pTable, void* pArg);
void CPlayer_StateGet(void* pOut, void* pStateData, void* pTable, void* pArg);
void CBaseEntity_StopEffect5D0(void* self, s32 nEffect);
void CPhysBlock_Clear70(void* pField);
void CPhysBlock_ClearA0(void* pField);
void CPhysBlock_ClearD0(void* pField);
void SQObject_Assign(SQObjVal* pDst, const SQObjVal* pSrc);
s32 sq_throwerror(SQVMEx* pVM, const char* pszMsg);
s32 LookupTable_Find(void* pTable, void* pKey);
void* Script_RaiseError(const char* pszMsg, ...);
void CBaseEntity_CalcAbsolutePosition(CBaseEntityEx* self);
void CBaseEntity_CalcAbsoluteVelocity(CBaseEntityEx* self);
void CPhysObj_Destroy(void* pObj);
void Mem_FreeSized(void* pPtr, size_t nSize);
void SQScript_RunHook(SQVMEx* pVM);
bool SQScript_CheckFlag(SQVMEx* pVM);
u8* CBaseEntity_GetMoveParent(void* pOuter);
void* CCollisionProp_ComputeBounds(u8* pColProp, void* pArg);
u16 StringPool_Head(void* pPool);
u16 StringPool_Next(void* pPool, u16 nCur);
void CPlayer_PreState(void* self, void* pA, void* pB);
void CPlayer_PostStateA(void* self, void* pA, void* pB);
void CPlayer_PostStateB(void* self, void* pA, void* pB);
void CBaseEntity_SetDamageTarget(CTakeDamageInfo* pInfo, void* pEnt);
bool CPlayer_IsValidState(CBaseEntityEx* self);
void CPlayer_OnStateEnter(CBaseEntityEx* self, CBaseEntityEx* pOther, bool bFlag);
void CPlayer_ClearActionA(CBaseEntityEx* self, s32 nArg);
void CPlayer_ClearActionB(CBaseEntityEx* self, s32 nArg);
bool CBaseEntity_IsFlagActive(CBaseEntityEx* self);
f32 CPlayer_GetParamA(CBaseEntityEx* self);
f32 CPlayer_GetParamB(CBaseEntityEx* self);
void CPlayer_SetStanceA(CBaseEntityEx* self, s32 nStance);
void CPlayer_SetStanceB(CBaseEntityEx* self, s32 nStance);
bool CBaseEntity_GetAttachmentMatrix(void* self, s32 nAttach, void* pOutMat);
void Matrix_GetOrigin(void* pMat, void* pOutOrigin);
}

// @decomp va=0x140b19970 symbol=CDefaultParticleQuery_GetLighting status=cleaned name=C_DefaultParticleSystemQuery::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE void CDefaultParticleQuery_GetLighting(
    void* self, const Vector* pPos, Vector* pOutColor)
{
    pOutColor->x = 1.0f;
    pOutColor->y = 1.0f;
    pOutColor->z = 1.0f;
}

// @decomp va=0x140b7e360 symbol=CBaseEntity_HasActiveTime status=cleaned name=sub_140b7e360 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_HasActiveTime(const CBaseEntityEx* self)
{
    return self->m_flActiveTime != 0.0f;
}

// @decomp va=0x140bc23e0 symbol=CEntityHandle_CopyFromRef status=cleaned name=sub_140bc23e0 subsys=particles
extern "C" DECOMP_NOINLINE u32* CEntityHandle_CopyFromRef(u32* pOut, const CEntityHandleRef* pRef)
{
    if (pRef)
    {
        *pOut = pRef->m_nHandle;
        return pOut;
    }
    *pOut = 0xFFFFFFFFU;
    return pOut;
}

// @decomp va=0x140b73830 symbol=CCollisionProperty_GetModel status=cleaned name=CCollisionProperty::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void* CCollisionProperty_GetModel(const CCollisionProp* self)
{
    CCollisionOuter* pOuter = self->m_pOuter;
    const int modelIndex = pOuter->m_nModelIndex;
    return g_pModelInfo->GetModel(modelIndex);
}

// @decomp va=0x140bf26a0 symbol=CPlayer_CallStateHelper status=cleaned name=sub_140bf26a0 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_CallStateHelper(CBaseEntityEx* self, void* pArg)
{
    CPlayer_StateHelper(self->m_pStateData, *self->m_ppStateTable, pArg);
}

// @decomp va=0x140b1df80 symbol=SQVM_SetDebugFlag status=cleaned name=sub_140b1df80 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQVM_SetDebugFlag(SQVMEx* pVM)
{
    bool bNotNull = (pVM->m_pStackBase[1].m_nType != 0x1000001U);
    pVM->m_pShared->m_bDebugFlag = bNotNull ? 1 : 0;
    return 0;
}

// @decomp va=0x140b68af0 symbol=CBaseGrenade_UpdateOnRemove status=cleaned name=CBaseGrenade::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE void CBaseGrenade_UpdateOnRemove(void* self)
{
    CBaseEntity_OnRemoveBase(self);
    CBaseEntity_OnRemoveCleanup(self);
}

// @decomp va=0x140b142e0 symbol=CParticleCollection_GetControlPointDef status=cleaned name=sub_140b142e0 subsys=particles
extern "C" DECOMP_NOINLINE void* CParticleCollection_GetControlPointDef(
    const CParticleCollectionEx* self, s32 nIndex)
{
    CParticleSystemDef* pDef = self->m_pDef;
    if (pDef)
        return pDef->m_ppControlPoints[nIndex];
    return nullptr;
}

// @decomp va=0x140b14670 symbol=CParticleCollection_SetRenderContextRecursive status=cleaned name=sub_140b14670 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleCollection_SetRenderContextRecursive(
    CParticleCollectionEx* self, void* pCtx)
{
    self->m_pRenderContext = pCtx;
    for (CParticleCollectionEx* pChild = self->m_pFirstChild; pChild; pChild = pChild->m_pNextSibling)
    {
        CParticleCollection_SetRenderContextRecursive(pChild, pCtx);
    }
}

// @decomp va=0x140b1c760 symbol=CParticleCollection_ClearFlagsRecursive status=cleaned name=sub_140b1c760 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleCollection_ClearFlagsRecursive(CParticleCollectionEx* self)
{
    self->m_nFlagsAD &= 0xFD;
    self->m_bFieldB1 = 0;
    for (CParticleCollectionEx* pChild = self->m_pFirstChild; pChild; pChild = pChild->m_pNextSibling)
    {
        CParticleCollection_ClearFlagsRecursive(pChild);
    }
}

// @decomp va=0x140b3d940 symbol=CNPC_GetSettingsField10E4 status=cleaned name=shared_vfunc_b3d940 subsys=particles
extern "C" DECOMP_NOINLINE s32 CNPC_GetSettingsField10E4(const CBaseEntityEx* self)
{
    return g_pAISettings[self->m_nAISettingsIdx].m_nField10E4;
}

// @decomp va=0x140f48670 symbol=CUtlFixedIntVec_Push status=cleaned name=sub_140f48670 subsys=particles
extern "C" DECOMP_NOINLINE bool CUtlFixedIntVec_Push(
    s32 nVal, void* pUnused1, void* pUnused2, CUtlFixedIntVec* pVec)
{
    s32 nCount = pVec->m_nCount;
    if (nCount < pVec->m_nCapacity)
    {
        pVec->m_pData[nCount] = nVal;
        pVec->m_nCount++;
        return true;
    }
    return false;
}

// @decomp va=0x140bf2670 symbol=CPlayer_GetStateValue status=cleaned name=sub_140bf2670 subsys=particles
extern "C" DECOMP_NOINLINE void* CPlayer_GetStateValue(
    const CBaseEntityEx* self, void* pOut, void* pArg)
{
    CPlayer_StateGet(pOut, self->m_pStateData, *self->m_ppStateTable, pArg);
    return pOut;
}

// @decomp va=0x140b5dfa0 symbol=CBaseEntity_ClearEffect5D0 status=cleaned name=sub_140b5dfa0 subsys=particles
extern "C" DECOMP_NOINLINE void CBaseEntity_ClearEffect5D0(CBaseEntityEx* self)
{
    s32 nEffect = self->m_nEffect5D0;
    self->m_bEffectActive5D4 = 0;
    if (nEffect != 0)
    {
        CBaseEntity_StopEffect5D0(self, nEffect);
        self->m_nEffect5D0 = 0;
    }
}

// @decomp va=0x140b609b0 symbol=CBaseEntity_GetFieldAB8 status=cleaned name=sub_140b609b0 subsys=particles
extern "C" DECOMP_NOINLINE s32 CBaseEntity_GetFieldAB8(CBaseEntityEx* self)
{
    CBaseEntityEx* pProxy = self->GetProxyEntity();
    if (!pProxy)
        return self->m_nFieldAB8;
    return pProxy->m_nFieldAB8;
}

// @decomp va=0x140b609e0 symbol=CBaseEntity_GetFieldABC status=cleaned name=sub_140b609e0 subsys=particles
extern "C" DECOMP_NOINLINE s32 CBaseEntity_GetFieldABC(CBaseEntityEx* self)
{
    CBaseEntityEx* pProxy = self->GetProxyEntity();
    if (!pProxy)
        return self->m_nFieldABC;
    return pProxy->m_nFieldABC;
}

// @decomp va=0x140bd55b0 symbol=CPhysSaveRestoreBlockHandler_Clear status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysSaveRestoreBlockHandler_Clear(u8* self)
{
    CPhysBlock_Clear70(self + 0x70);
    CPhysBlock_ClearA0(self + 0xa0);
    CPhysBlock_ClearD0(self + 0xd0);
}

// @decomp va=0x140b1d710 symbol=SQArray_Set status=cleaned name=sub_140b1d710 subsys=particles
extern "C" DECOMP_NOINLINE bool SQArray_Set(SQArrayObj* self, s32 nIdx, const SQObjVal* pVal)
{
    if (nIdx < 0 || nIdx >= self->m_nSize)
        return false;
    SQObject_Assign(&self->m_pData[(u32)nIdx], pVal);
    return true;
}

// @decomp va=0x140b1eae0 symbol=SQVM_CheckSuspend status=cleaned name=sub_140b1eae0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQVM_CheckSuspend(SQVMEx* pVM)
{
    if (pVM->m_nSuspended != 0)
        return sq_throwerror(pVM, "cannot suspend an already suspended vm");
    if (pVM->m_nNativeCalls != 2)
        return sq_throwerror(pVM, "cannot suspend through native calls/metamethods");
    return -666;
}

// @decomp va=0x140b38e20 symbol=CEntity_LookupTableEntry status=cleaned name=sub_140b38e20 subsys=particles
extern "C" DECOMP_NOINLINE void** CEntity_LookupTableEntry(void* pKey)
{
    s32 idx = LookupTable_Find(g_LookupTable, pKey);
    if (idx < 0)
        return nullptr;
    return &g_pLookupPtrs[idx];
}

// @decomp va=0x140b55bb0 symbol=CBaseEntity_IsInTimeWindow status=cleaned name=shared_vfunc_b55bb0 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_IsInTimeWindow(const CBaseEntityEx* self)
{
    if (self->m_bDormant != 0)
        return false;
    f32 flTime = g_pServerGlobals_14D4EC368->m_flCurTime;
    return flTime >= self->m_flWindowStart && flTime <= self->m_flWindowEnd;
}

// @decomp va=0x140b59290 symbol=CBaseEntity_CheckState275C status=cleaned name=sub_140b59290 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_CheckState275C(const CBaseEntityEx* self)
{
    s32 nState = self->m_nState275C;
    if (nState != 0)
        return nState == 2;
    return g_pWeaponDefs[self->m_nWeaponDefIdx].m_pData->m_nClassType == 1;
}

// @decomp va=0x140be20a0 symbol=CPlayer_GetStateInt status=cleaned name=sub_140be20a0 subsys=particles
extern "C" DECOMP_NOINLINE s32 CPlayer_GetStateInt(CBaseEntityEx* self)
{
    CBaseEntityEx* pPlayer = self;
    if (!self || !self->IsPlayer())
        pPlayer = nullptr;
    return *(const s32*)(pPlayer->m_pStateData + g_nStateOffset);
}

// @decomp va=0x140b5a3d0 symbol=CBaseEntity_GetPackedSlotByte0 status=cleaned name=sub_140b5a3d0 subsys=particles
extern "C" DECOMP_NOINLINE u32 CBaseEntity_GetPackedSlotByte0(const CBaseEntityEx* self, s32 nSlot)
{
    if ((u32)nSlot <= 7U)
        return (u8)self->m_nPackedSlots[nSlot];
    Script_RaiseError(g_szSlotRangeError, 8, nSlot);
    return 0;
}

// @decomp va=0x140b5a410 symbol=CBaseEntity_GetPackedSlotByte1 status=cleaned name=sub_140b5a410 subsys=particles
extern "C" DECOMP_NOINLINE u32 CBaseEntity_GetPackedSlotByte1(const CBaseEntityEx* self, s32 nSlot)
{
    if ((u32)nSlot <= 7U)
        return (u8)(self->m_nPackedSlots[nSlot] >> 8);
    Script_RaiseError(g_szSlotRangeError, 8, nSlot);
    return 0;
}

// @decomp va=0x140b5a510 symbol=CBaseEntity_GetPackedSlotBit30 status=cleaned name=sub_140b5a510 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_GetPackedSlotBit30(const CBaseEntityEx* self, s32 nSlot)
{
    if ((u32)nSlot <= 7U)
        return (self->m_nPackedSlots[nSlot] >> 30) & 1U;
    Script_RaiseError(g_szSlotRangeError, 8, nSlot);
    return false;
}

// @decomp va=0x140b5a550 symbol=CBaseEntity_GetPackedSlotBit31 status=cleaned name=sub_140b5a550 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_GetPackedSlotBit31(const CBaseEntityEx* self, s32 nSlot)
{
    if ((u32)nSlot <= 7U)
        return (self->m_nPackedSlots[nSlot] >> 31) != 0;
    Script_RaiseError(g_szSlotRangeError, 8, nSlot);
    return false;
}

// @decomp va=0x140bb2e60 symbol=ScriptDamageInfo_GetField54 status=cleaned name=sub_140bb2e60 subsys=particles
extern "C" DECOMP_NOINLINE s32 ScriptDamageInfo_GetField54(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return pInfo->m_pConst->m_nField54;
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb2ea0 symbol=ScriptDamageInfo_GetField58 status=cleaned name=sub_140bb2ea0 subsys=particles
extern "C" DECOMP_NOINLINE s32 ScriptDamageInfo_GetField58(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return pInfo->m_pConst->m_nField58;
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb2ee0 symbol=ScriptDamageInfo_GetField4C status=cleaned name=sub_140bb2ee0 subsys=particles
extern "C" DECOMP_NOINLINE u32 ScriptDamageInfo_GetField4C(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return pInfo->m_pConst->m_nField4C;
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb2f20 symbol=ScriptDamageInfo_GetDamageType status=cleaned name=sub_140bb2f20 subsys=particles
extern "C" DECOMP_NOINLINE u32 ScriptDamageInfo_GetDamageType(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return pInfo->m_pConst->m_nDamageType;
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb2f60 symbol=ScriptDamageInfo_GetCustomDamage status=cleaned name=sub_140bb2f60 subsys=particles
extern "C" DECOMP_NOINLINE s32 ScriptDamageInfo_GetCustomDamage(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return pInfo->m_pConst->m_nCustomDamage;
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb3360 symbol=ScriptDamageInfo_Validate status=cleaned name=sub_140bb3360 subsys=particles
extern "C" DECOMP_NOINLINE void* ScriptDamageInfo_Validate(void* pObj)
{
    if (pObj)
    {
        void* pRes = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pRes)
            return pRes;
    }
    return Script_RaiseError("first parameter is not a ScriptDamageInfo object");
}

// @decomp va=0x140bb3a90 symbol=ScriptDamageInfo_GetSourceName status=cleaned name=sub_140bb3a90 subsys=particles
extern "C" DECOMP_NOINLINE const char* ScriptDamageInfo_GetSourceName(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return g_pszDamageSourceNames[pInfo->m_pConst->m_nDamageSourceId];
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return g_szEmptyString;
}

// @decomp va=0x140bb3b40 symbol=ScriptDamageInfo_IsNotBit21 status=cleaned name=sub_140bb3b40 subsys=particles
extern "C" DECOMP_NOINLINE bool ScriptDamageInfo_IsNotBit21(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfo* pInfo = ScriptNative::Cast<CScriptDamageInfo>(pObj, pObj, &g_ScriptDamageInfoType);
        if (pInfo)
            return ((pInfo->m_pConst->m_nField4C >> 21) & 1U) == 0;
    }
    Script_RaiseError("first parameter is not a ScriptDamageInfo object");
    return false;
}

// @decomp va=0x140b62500 symbol=CBaseEntity_CheckRealmBit status=cleaned name=sub_140b62500 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_CheckRealmBit(const CBaseEntityEx* self, s32 nRealm)
{
    if ((u32)nRealm > 0x3FU)
        Script_RaiseError("Invalid realm index %i for realm check. Should be from 0 to %d.", nRealm, 0x3F);
    return (self->m_nRealmMask & (1ULL << nRealm)) != 0;
}

// @decomp va=0x140bc6700 symbol=SQScript_SetFlagAndCheckError status=cleaned name=sub_140bc6700 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQScript_SetFlagAndCheckError(SQVMEx* pVM)
{
    g_bScriptFlag = 1;
    SQSharedStateEx* pShared = pVM->m_pShared;
    if (pShared->m_bHasError == 0)
        return 0;
    ScriptNative::PopPendingError(pShared->m_pErrorHandler, pVM);
    return -1;
}

// @decomp va=0x140bc8110 symbol=SQScript_PushFlagAndCheckError status=cleaned name=sub_140bc8110 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQScript_PushFlagAndCheckError(SQVMEx* pVM)
{
    bool bRes = SQScript_CheckFlag(pVM);
    ScriptNative::PushBool(pVM, bRes);
    SQSharedStateEx* pShared = pVM->m_pShared;
    if (pShared->m_bHasError == 0)
        return 1;
    ScriptNative::PopPendingError(pShared->m_pErrorHandler, pVM);
    return -1;
}

// @decomp va=0x140bbecf0 symbol=CGameStringPool_WalkAll status=cleaned name=sub_140bbecf0 subsys=particles
extern "C" DECOMP_NOINLINE void CGameStringPool_WalkAll()
{
    for (u16 idx = StringPool_Head(g_StringPoolTable); idx != 0xFFFFU; idx = StringPool_Next(g_StringPoolTable, idx))
    {
    }
}

// @decomp va=0x140bed010 symbol=CPlayer_TransitionStateA status=cleaned name=sub_140bed010 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_TransitionStateA(void* self, void* pA, void* pB)
{
    CPlayer_PreState(self, pA, pB);
    CPlayer_PostStateA(self, pA, pB);
}

// @decomp va=0x140bed050 symbol=CPlayer_TransitionStateB status=cleaned name=sub_140bed050 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_TransitionStateB(void* self, void* pA, void* pB)
{
    CPlayer_PreState(self, pA, pB);
    CPlayer_PostStateB(self, pA, pB);
}

// @decomp va=0x140be82b0 symbol=CPlayer_ResetState6284 status=cleaned name=sub_140be82b0 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_ResetState6284(CBaseEntityEx* self)
{
    if (CPlayer_IsValidState(self))
    {
        CPlayer_OnStateEnter(self, self, true);
    }
    CPlayer_ClearActionA(self, 0);
    CPlayer_ClearActionB(self, 0);
    self->m_nState6284 = 7;
    self->m_bFlag62A9 = 1;
}

// @decomp va=0x140bf51b0 symbol=CPlayer_GetEffectiveParam status=cleaned name=sub_140bf51b0 subsys=particles
extern "C" DECOMP_NOINLINE f32 CPlayer_GetEffectiveParam(CBaseEntityEx* self)
{
    f32 flVal = self->m_flField198C;
    if (flVal >= 0.0f && !CBaseEntity_IsFlagActive(self))
        return flVal;
    return self->m_flField1988;
}

// @decomp va=0x140bf5300 symbol=CPlayer_UpdateStance status=cleaned name=sub_140bf5300 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_UpdateStance(CBaseEntityEx* self)
{
    s32 nHealth = self->m_nHealth48C;
    if (self->m_bFlag6D24 != 0)
    {
        if (nHealth <= 0)
            CPlayer_SetStanceA(self, 2);
        else
            CPlayer_SetStanceA(self, ((u32)self->m_nFlags234 >> 1) & 1U);
    }
    else
    {
        if (nHealth <= 0)
            CPlayer_SetStanceB(self, 2);
        else
            CPlayer_SetStanceB(self, ((u32)self->m_nFlags234 >> 1) & 1U);
    }
}

// @decomp va=0x140b48640 symbol=CBaseEntity_GetAttachmentOriginBuf status=cleaned name=sub_140b48640 subsys=particles
extern "C" DECOMP_NOINLINE void* CBaseEntity_GetAttachmentOriginBuf(void* self, s32 nAttach)
{
    if (!CBaseEntity_GetAttachmentMatrix(self, nAttach, g_AttachMatrixBuf))
    {
        Script_RaiseError("Invalid attachment index %d", nAttach);
    }
    Matrix_GetOrigin(g_AttachMatrixBuf, g_AttachOriginBuf);
    return g_AttachOriginBuf;
}
