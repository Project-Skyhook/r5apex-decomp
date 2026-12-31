// Miles Audio Event Dispatch, SmartAmmo & Squirrel VM/Compiler Helpers
// Source Engine codecs/miles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "vscript/script_cast.h"
#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

struct CBaseEntityMiles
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
    virtual void _v72() = 0; virtual void _v73() = 0;
    virtual void* GetWeaponPtr() = 0; // slot 74 = +0x250
    virtual void _v75() = 0; virtual void _v76() = 0; virtual void _v77() = 0; virtual void _v78() = 0;
    virtual void _v79() = 0; virtual void _v80() = 0; virtual void _v81() = 0; virtual void _v82() = 0;
    virtual void _v83() = 0; virtual void _v84() = 0; virtual void _v85() = 0; virtual void _v86() = 0;
    virtual void _v87() = 0; virtual void _v88() = 0; virtual void _v89() = 0; virtual void _v90() = 0;
    virtual void _v91() = 0; virtual void _v92() = 0;
    virtual bool IsPlayer() = 0; // slot 93 = +0x2e8
};

struct SQTypeTag
{
    u8 _pad00[0x18];
    SQTypeTag* m_pBase;          // +0x18
};

struct SQClassEx
{
    u8 _pad00[0xa8];
    SQTypeTag* m_pTypeTag;       // +0xa8
};

struct SQInstanceEx
{
    u8 _pad00[0x48];
    SQClassEx* m_pClass;         // +0x48
    void* m_pUserPointer;        // +0x50
};

struct SQStringMiles
{
    u8 _pad00[0x40];
    char m_szVal[1];             // +0x40
};

struct SQObjectEx
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQStringMiles* pString;
        SQInstanceEx* pInstance;
    } m_Val;                     // +0x08
};

struct SQStructInst
{
    u8 _pad00[0x08];
    s32 m_nRefCount;             // +0x08
    u8 _pad0c[0x3c];
    u8 m_Fields[1];              // +0x48
};

struct SQTypeDescNode
{
    s32 m_nKind;                 // +0x00
    u32 _pad04;                  // +0x04
    u64 m_nSubType;              // +0x08
};

struct SQTypeStrideNode
{
    s32 m_nKind;                 // +0x00
    u8 _pad04[0x08];
    s32 m_nStride;               // +0x0c
};
static_assert(sizeof(SQTypeStrideNode) == 0x10, "SQTypeStrideNode size mismatch");

struct SQSharedStateMiles
{
    u8 _pad00[0x4008];
    void* m_pDefaultType;        // +0x4008
    u8 _pad4010[0x40];
    u8 m_RefTable[0x1e8];        // +0x4050
    void* m_pCompiler;           // +0x4238
    u8 _pad4240[0x18];
    void* m_pDebugger;           // +0x4258
    u8 _pad4260[0x1d0];
    s32 m_nAllocType;            // +0x4430
    u32 _pad4434;                // +0x4434
    s32 m_bHasError;             // +0x4438
};

struct SQVMMiles
{
    u8 _pad00[0x58];
    SQObjectEx* m_pStackBase;    // +0x58
    SQSharedStateMiles* m_pShared; // +0x60
};

struct SQRefEntry
{
    u8 _pad00[0x10];
    s32 m_nRefs;                 // +0x10
};

struct SQThreadNode
{
    u8 _pad00[0x18];
    void* m_pState;              // +0x18
    u8 _pad20[0x30];
    SQThreadNode* m_pPrev;       // +0x50
    SQThreadNode* m_pNext;       // +0x58
};

struct SQThreadPoolHead
{
    u8 _pad00[0x08];
    u8 m_Anchor[0x50];           // +0x08
    SQThreadNode* m_pTail;       // +0x58
};

struct SQThreadMgr
{
    u8 _pad00[0x260];
    SQThreadPoolHead* m_pPool;   // +0x260
    u8 _pad268[0x150];
    u8 m_WaitList[0x10];         // +0x3b8
};

struct SQInstruction
{
    u32 m_nOp;                   // +0x00
    s32 m_nArg1;                 // +0x04
    s32 m_nArg2;                 // +0x08
    s16 m_nArg3;                 // +0x0c
    s16 m_nArg4;                 // +0x0e
};
static_assert(sizeof(SQInstruction) == 0x10, "SQInstruction size mismatch");

struct SQFuncStateEx
{
    u8 _pad00[0x4400];
    SQInstruction* m_pInstructions; // +0x4400
    s32 m_nInstrCount;           // +0x4408
    u8 _pad440c[0x1c];
    s32 m_nLastTarget;           // +0x4428
};

struct SQExpNodeStmt
{
    u32 m_nOp;                   // +0x00
    u32 m_nLineFlags;            // +0x04
};

struct SQCompilerEx
{
    u8 _pad00[0x08];
    SQFuncStateEx* m_pFuncState; // +0x08
    u8 _pad10[0x380];
    SQVMMiles* m_pVM;            // +0x390
};

struct CSquirrelVMEx
{
    u8 _pad00[0x08];
    SQVMMiles* m_pVM;            // +0x08
    void* m_pDbgServer;          // +0x10
    SQObjectEx m_PendingError;   // +0x18
    u8 _pad28[0x80];
    u8 m_bFieldA8;               // +0xa8
    u8 _padA9[0x07];
    u64 m_nFieldB0;              // +0xb0
    u64 m_nFieldB8;              // +0xb8
    u8 m_bFieldC0;               // +0xc0
    u8 _padC1[0x07];
    u64 m_nFieldC8;              // +0xc8
    u64 m_nFieldD0;              // +0xd0
};

struct SQLexerReader
{
    u8 _pad00[0x10];
    const char* m_pCur;          // +0x10
};

struct SAudioCooldownEntry
{
    u32 m_hEntA;                 // +0x00
    u32 m_hEntB;                 // +0x04
    f32 m_flStartTime;           // +0x08
    f32 m_flEndTime;             // +0x0c
};
static_assert(sizeof(SAudioCooldownEntry) == 0x10, "SAudioCooldownEntry size mismatch");

struct CGlobalVarsMiles
{
    u8 _pad00[0x10];
    f32 m_flCurTime;             // +0x10
};

struct SQNodeOpFlags
{
    u8 m_bPushesValue;
    u8 m_bHasSideEffect;
};
static_assert(sizeof(SQNodeOpFlags) == 2, "SQNodeOpFlags size mismatch");

extern "C" {
extern s32 g_NullUserDataWarnCount_169924FF8;
extern SQObjectEx g_SQNullObjMiles;
extern const SQNodeOpFlags g_SQNodeOpTableMiles[];
extern SAudioCooldownEntry g_SmartAmmoFractions[];
extern CGlobalVarsMiles* g_pGlobalsMiles;
extern const char g_szSmartAmmoNullWeapon[];
extern const char g_szSmartAmmoNotWeapon[];
extern const char g_szSmartAmmoNullTarget[];
extern const char g_szSmartAmmoGetNullWeapon[];
extern const char g_szSmartAmmoGetNotWeapon[];
extern const char g_szSmartAmmoGetNotFound[];

void sq_pushfloat(SQVMMiles* pVM, f32 flVal);
s32 sq_throwerror(SQVMMiles* pVM, const char* pszErr);
s32 SQFuncState_PopTarget(SQFuncStateEx* pFS);
s32 SQFuncState_PushTarget(SQFuncStateEx* pFS, s32 nTarget);
void SQFuncState_AddInstruction(SQFuncStateEx* pFS, SQInstruction* pInstr);
void SQFuncState_AddLineInfo(SQFuncStateEx* pFS, u32 nLine, s32 nFlag);
SQTypeDescNode* SQCompiler_ParseType_r(SQCompilerEx* pComp, void** ppBuf, s32* pCap, u8 bFlag, u8 bA, u8 bB, u8 bC);
void* SQTypeTable_Intern(SQSharedStateMiles* pShared, void* pType);
void SQCompiler_CheckStmtEffect(SQCompilerEx* pComp, SQExpNodeStmt* pNode);
void SQCompiler_CompileExpNode(SQCompilerEx* pComp, SQExpNodeStmt* pNode, s32 nTarget);
s32 SQType_GetStructFieldCount(const SQTypeStrideNode* pType);
SQStructInst* SQStructInst_Create(SQSharedStateMiles* pShared, s32 nFieldCount);
void SQCompiler_InitStructDefaults(SQCompilerEx* pComp, const SQTypeStrideNode* pType, void* pFields, u8 bFlagA, u8 bFlagB);
void SQThread_RemoveFromWaitList(void* a1, SQThreadMgr* pMgr, void* pState, void* pWaitList);
void SQRefTable_Release(void* pRefTable, SQObjectEx* pObj);
SQRefEntry* SQRefTable_AddRef(void* pRefTable, SQObjectEx* pObj, void* pOutA, void* pOutB, u8 bFlag);
SQObjectEx* CSquirrelVM_FindFunction(CSquirrelVMEx* pVM, const char* pszName, const char* pszSig, s32 nFlags);
void CSquirrelVM_CallFunc(CSquirrelVMEx* pVM, SQObjectEx* pFunc, void* a3, void* a4, void* a5, void* a6);
f32 Miles_EmitSoundExceptPlayer(CBaseEntityMiles* pEnt, CBaseEntityMiles* pPlayer, const char* pszSound);
f32 Miles_EmitSoundExceptPlayerUnpred(CBaseEntityMiles* pEnt, CBaseEntityMiles* pPlayer, f32 flZero, const char* pszSound);
s32 C_isdigit(s32 ch);
__declspec(noreturn) void SQLexer_ThrowError(SQLexerReader* pLex, const char* pszMsg);
void SQDbgServer_Dtor(void* pDbg);
int __declspec(dllimport) WSACleanup();
void SmartAmmo_SetFractionEntry(void* pWeapon, void* pTarget, f32 flLockTime);
s32 SmartAmmo_FindFractionEntry(void* pWeapon, void* pTarget);
f32 Math_RemapValClamped(f32 flVal, f32 flA, f32 flB, f32 flC, f32 flD);
void SQPool_ClearBucketA(void* pBucket);
void SQPool_ClearBucketB(void* pBucket);
}

// @decomp va=0x14106d940 symbol=SQCompiler_ParseAndInternType status=cleaned name=sub_14106d940 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQCompiler_ParseAndInternType(
    SQCompilerEx* self, u8 bA, u8 bB, u8 bC)
{
    u8 aBuf[0x400];
    void* pBuf = aBuf;
    s32 nCap = 0x40;
    void* pType = SQCompiler_ParseType_r(self, &pBuf, &nCap, 0, bA, bB, bC);
    if (!pType)
        return nullptr;
    return SQTypeTable_Intern(self->m_pVM->m_pShared, pType);
}

// @decomp va=0x14106d9b0 symbol=SQCompiler_ParseAndInternTypeOrDefault status=cleaned name=sub_14106d9b0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQCompiler_ParseAndInternTypeOrDefault(
    SQCompilerEx* self, u8 bA, u8 bB, u8 bC)
{
    u8 aBuf[0x400];
    void* pBuf = aBuf;
    s32 nCap = 0x40;
    SQTypeDescNode* pType = SQCompiler_ParseType_r(self, &pBuf, &nCap, 1, bA, bB, bC);
    if (bC && pType->m_nKind == 2 && pType->m_nSubType == 0)
        return self->m_pVM->m_pShared->m_pDefaultType;
    return SQTypeTable_Intern(self->m_pVM->m_pShared, pType);
}

// @decomp va=0x14105d1c0 symbol=SQMath_SelectFloat status=cleaned name=sub_14105d1c0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQMath_SelectFloat(SQVMMiles* pVM)
{
    SQObjectEx* pBase = pVM->m_pStackBase;
    f32 cond = (pBase[1].m_nType == 0x5000004U) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    f32 a = (pBase[2].m_nType == 0x5000004U) ? pBase[2].m_Val.flFloat : (f32)pBase[2].m_Val.nInt;
    f32 b = (pBase[3].m_nType == 0x5000004U) ? pBase[3].m_Val.flFloat : (f32)pBase[3].m_Val.nInt;
    sq_pushfloat(pVM, (cond >= 0.0f) ? a : b);
    return 1;
}

// @decomp va=0x1410707b0 symbol=SQCompiler_EmitTripleOp status=cleaned name=sub_1410707b0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_EmitTripleOp(SQCompilerEx* self, u32 nOp)
{
    s32 nArg4 = SQFuncState_PopTarget(self->m_pFuncState);
    s32 nArg3 = SQFuncState_PopTarget(self->m_pFuncState);
    SQInstruction instr;
    instr.m_nOp = nOp;
    instr.m_nArg2 = 0;
    instr.m_nArg1 = SQFuncState_PopTarget(self->m_pFuncState);
    instr.m_nArg3 = (s16)nArg3;
    instr.m_nArg4 = (s16)nArg4;
    SQFuncState_AddInstruction(self->m_pFuncState, &instr);
}

// @decomp va=0x141070830 symbol=SQCompiler_EmitQuadOp status=cleaned name=sub_141070830 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_EmitQuadOp(
    SQCompilerEx* self, u32 nOp, s32 nArg2, s32 nArg4)
{
    s32 nArg3 = SQFuncState_PopTarget(self->m_pFuncState);
    s32 nArg1 = SQFuncState_PopTarget(self->m_pFuncState);
    if (nArg2 < 0)
        nArg2 = SQFuncState_PushTarget(self->m_pFuncState, -1);
    SQInstruction instr;
    instr.m_nOp = nOp;
    instr.m_nArg2 = nArg2;
    instr.m_nArg1 = nArg1;
    instr.m_nArg3 = (s16)nArg3;
    instr.m_nArg4 = (s16)nArg4;
    SQFuncState_AddInstruction(self->m_pFuncState, &instr);
}

// @decomp va=0x14104a530 symbol=SQThread_MoveToPool status=cleaned name=sub_14104a530 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQThread_MoveToPool(void* pUnused, SQThreadMgr* pMgr, SQThreadNode* pNode)
{
    if (pNode->m_pState)
    {
        SQThread_RemoveFromWaitList(pUnused, pMgr, pNode->m_pState, pMgr->m_WaitList);
        pNode->m_pState = nullptr;
        SQThreadNode* pNext = pNode->m_pNext;
        if (pNext)
        {
            pNext->m_pPrev = pNode->m_pPrev;
            pNode->m_pPrev->m_pNext = pNode->m_pNext;
            pNode->m_pPrev = nullptr;
            pNode->m_pNext = nullptr;
        }
    }
    SQThreadPoolHead* pPool = pMgr->m_pPool;
    pNode->m_pNext = (SQThreadNode*)pPool->m_Anchor;
    pNode->m_pPrev = pPool->m_pTail;
    pPool->m_pTail = pNode;
    pNode->m_pPrev->m_pNext = pNode;
}

// @decomp va=0x141056980 symbol=SQUserData_CastType status=cleaned name=sub_141056980 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQUserData_CastType(void* pUnused, const SQObjectEx* pObj, const SQTypeTag* pTargetType)
{
    if (!pObj)
    {
        if (g_NullUserDataWarnCount_169924FF8 < 1)
            g_NullUserDataWarnCount_169924FF8++;
        return nullptr;
    }
    if ((pObj->m_nType & 0x00408000U) == 0)
        return nullptr;
    SQInstanceEx* pInst = pObj->m_Val.pInstance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (pTargetType)
    {
        SQTypeTag* pTag = pInst->m_pClass->m_pTypeTag;
        if (pTag == pTargetType)
            goto success;
        if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
            return nullptr;
        for (SQTypeTag* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
        {
            if (pBase == pTargetType)
                goto success;
        }
        return nullptr;
    }
success:
    return pUserPtr;
}

// @decomp va=0x1410559f0 symbol=CSquirrelVM_CallVoidFunction status=cleaned name=sub_1410559f0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool CSquirrelVM_CallVoidFunction(CSquirrelVMEx* self, const char* pszName)
{
    SQObjectEx* pFunc = CSquirrelVM_FindFunction(self, pszName, "void functionref()", 0);
    if (!pFunc)
        return false;
    CSquirrelVM_CallFunc(self, pFunc, nullptr, nullptr, nullptr, nullptr);
    if (pFunc->m_nType & 0x08000000U)
    {
        SQRefTable_Release(self->m_pVM->m_pShared->m_RefTable, pFunc);
    }
    operator_delete_sized(pFunc, 0x10);
    return true;
}

// @decomp va=0x141040070 symbol=Miles_ScriptEmitSoundExceptPlayer status=cleaned name=sub_141040070 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE f32 Miles_ScriptEmitSoundExceptPlayer(
    CBaseEntityMiles* pEnt, CBaseEntityMiles* pPlayer, const char* pszSound)
{
    if (!pPlayer || !pPlayer->IsPlayer())
        pPlayer = nullptr;
    if (!pEnt)
    {
        DevWarning_8ddb70("EmitSoundOnEntityExceptToPlayer - null entity");
        return 0.0f;
    }
    if (!pPlayer)
    {
        DevWarning_8ddb70("EmitSoundOnEntityExceptToPlayer - null player");
        return 0.0f;
    }
    return Miles_EmitSoundExceptPlayer(pEnt, pPlayer, pszSound);
}

// @decomp va=0x141040110 symbol=Miles_ScriptEmitSoundExceptPlayerUnpred status=cleaned name=sub_141040110 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE f32 Miles_ScriptEmitSoundExceptPlayerUnpred(
    CBaseEntityMiles* pEnt, CBaseEntityMiles* pPlayer, const char* pszSound)
{
    if (!pPlayer || !pPlayer->IsPlayer())
        pPlayer = nullptr;
    if (!pEnt)
    {
        DevWarning_8ddb70("EmitSoundOnEntityExceptToPlayerNotPredicted - null entity");
        return 0.0f;
    }
    if (!pPlayer)
    {
        DevWarning_8ddb70("EmitSoundOnEntityExceptToPlayerNotPredicted - null player");
        return 0.0f;
    }
    return Miles_EmitSoundExceptPlayerUnpred(pEnt, pPlayer, 0.0f, pszSound);
}

// @decomp va=0x14105e5b0 symbol=SQLexer_ReadDecimal status=cleaned name=sub_14105e5b0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQLexer_ReadDecimal(SQLexerReader* self)
{
    s32 nScale = 10;
    s32 nVal = (*self->m_pCur++) - '0';
    while (C_isdigit(*self->m_pCur))
    {
        nVal = nVal * 10 + ((*self->m_pCur++) - '0');
        if (nScale == 1000000000)
            SQLexer_ThrowError(self, "overflow in numeric constant");
        nScale *= 10;
    }
    return nVal;
}

// @decomp va=0x1410488b0 symbol=SQThreadHandle_Assign status=cleaned name=sub_1410488b0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQThreadHandle_Assign(SQVMMiles** pSlot, SQVMMiles* pNewVM)
{
    SQVMMiles* pOld = *pSlot;
    if (pOld)
    {
        SQObjectEx obj;
        *(u64*)&obj.m_nType = 0x08001000ULL;
        obj.m_Val.pPtr = pOld;
        SQRefTable_Release(pOld->m_pShared->m_RefTable, &obj);
    }
    *pSlot = pNewVM;
    if (pNewVM)
    {
        SQObjectEx obj;
        *(u64*)&obj.m_nType = 0x08001000ULL;
        obj.m_Val.pPtr = pNewVM;
        u64 dummyA, dummyB;
        SQRefEntry* pRef = SQRefTable_AddRef(pNewVM->m_pShared->m_RefTable, &obj, &dummyB, &dummyA, 1);
        pRef->m_nRefs++;
    }
}

// @decomp va=0x1410555a0 symbol=CSquirrelVM_DestroyDebugger status=cleaned name=sub_1410555a0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CSquirrelVM_DestroyDebugger(CSquirrelVMEx* self)
{
    void* pDbg = self->m_pDbgServer;
    if (pDbg)
    {
        self->m_nFieldB0 = 0;
        self->m_nFieldB8 = 0;
        self->m_bFieldA8 = 0;
        self->m_nFieldC8 = 0;
        self->m_nFieldD0 = 0;
        self->m_bFieldC0 = 0;
        SQDbgServer_Dtor(pDbg);
        operator_delete_sized(pDbg, 0x1318);
        WSACleanup();
        self->m_pDbgServer = nullptr;
        self->m_pVM->m_pShared->m_pDebugger = nullptr;
    }
}

// @decomp va=0x141055b50 symbol=CSquirrelVM_PopPendingError status=cleaned name=sub_141055b50 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool CSquirrelVM_PopPendingError(CSquirrelVMEx* self, SQVMMiles* pVM)
{
    u32 nType = self->m_PendingError.m_nType;
    if (nType != 0x1000001U)
    {
        const char* pszErr = (nType == 0x8000010U) ? self->m_PendingError.m_Val.pString->m_szVal : "Internal error";
        sq_throwerror(pVM, pszErr);
        if (self->m_PendingError.m_nType & 0x08000000U)
        {
            SQRefTable_Release(self->m_pVM->m_pShared->m_RefTable, &self->m_PendingError);
        }
        self->m_PendingError = g_SQNullObjMiles;
        pVM->m_pShared->m_bHasError = 0;
        return true;
    }
    return false;
}

// @decomp va=0x141045860 symbol=SmartAmmo_SetCustomFractionSource status=cleaned name=sub_141045860 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SmartAmmo_SetCustomFractionSource(
    CBaseEntityMiles* pWeaponEnt, void* pTarget, f32 flLockTime)
{
    if (!pWeaponEnt)
    {
        DevWarning_8ddb70(g_szSmartAmmoNullWeapon);
        return;
    }
    void* pWeapon = pWeaponEnt->GetWeaponPtr();
    if (!pWeapon)
    {
        DevWarning_8ddb70(g_szSmartAmmoNotWeapon);
        return;
    }
    if (!pTarget)
    {
        DevWarning_8ddb70(g_szSmartAmmoNullTarget);
        return;
    }
    if (flLockTime < 0.0f)
    {
        DevWarning_8ddb70("SmartAMmo_SetCustomFractionSource: Lock time was negative");
        return;
    }
    SmartAmmo_SetFractionEntry(pWeapon, pTarget, flLockTime);
}

// @decomp va=0x141045a20 symbol=SmartAmmo_GetCustomFraction status=cleaned name=sub_141045a20 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE f32 SmartAmmo_GetCustomFraction(
    CBaseEntityMiles* pWeaponEnt, void* pTarget)
{
    if (!pWeaponEnt)
    {
        DevWarning_8ddb70(g_szSmartAmmoGetNullWeapon);
        return 0.0f;
    }
    void* pWeapon = pWeaponEnt->GetWeaponPtr();
    if (!pWeapon)
    {
        DevWarning_8ddb70(g_szSmartAmmoGetNotWeapon);
        return 0.0f;
    }
    s32 nIdx = SmartAmmo_FindFractionEntry(pWeapon, pTarget);
    if (nIdx < 0)
    {
        DevWarning_8ddb70(g_szSmartAmmoGetNotFound);
        return 0.0f;
    }
    return Math_RemapValClamped(
        g_pGlobalsMiles->m_flCurTime,
        g_SmartAmmoFractions[nIdx].m_flStartTime,
        g_SmartAmmoFractions[nIdx].m_flEndTime,
        0.0f,
        1.0f);
}
