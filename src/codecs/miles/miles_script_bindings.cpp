// Miles Audio & Script VM Bridge Routines
// Source Engine codecs/miles & script dispatch layer

#include "tier0/platform.h"
#include <stdarg.h>
#include <string.h>
#include <xmmintrin.h>
#include <intrin.h>
#pragma intrinsic(strlen)

struct SQRefObj_M
{
    virtual void V0() = 0;
    virtual void Release() = 0;   // +0x08

    s32 m_nRefCount;              // +0x08
    u32 m_nPad0C;
    u8 m_Pad10[0x18];
    void* m_pShared28;            // +0x28
    u8 m_Pad30[0x20];
    void* m_pUserData50;          // +0x50
};

struct SQObj_M
{
    union
    {
        struct
        {
            u32 m_nType;          // +0x00
            u32 m_nPad04;         // +0x04
        };
        u64 m_nType64;            // +0x00
    };
    union
    {
        SQRefObj_M* m_pRef;
        void* m_pPtr;
        s32 m_nInt;
        f32 m_flFloat;
        u64 m_nRaw;
    };                            // +0x08
};
static_assert(sizeof(SQObj_M) == 0x10, "SQObj_M size");

struct SQStringObj_M
{
    u8 m_Pad00[0x40];
    char m_szVal[1];              // +0x40
};

struct SQSharedState_M
{
    u8 m_Pad0000[0x4048];
    void* m_pStringTable4048;     // +0x4048
    u8 m_RefTable4050[0x1E8];     // +0x4050
    void* m_pCompiler4238;        // +0x4238
    u8 m_Pad4240[0x1E8];
    void* m_pErrHandler4428;      // +0x4428
    s32 m_nContextIdx4430;        // +0x4430
    u32 m_nPad4434;
    s32 m_bHasError4438;          // +0x4438
    u32 m_nPad443C;
    char* m_pScratchBuf4440;      // +0x4440
    s32 m_nScratchCap4448;        // +0x4448
};

struct SQVM_M
{
    u8 m_Pad00[0x50];
    s32 m_nCallStackSize50;       // +0x50
    u32 m_nPad54;
    SQObj_M* m_pStackBase58;      // +0x58
    SQSharedState_M* m_pShared60; // +0x60
    u8 m_Pad68[0x10];
    u32 m_nTop78;                 // +0x78
    u32 m_nPad7C;
    u8 m_Pad80[0x08];
    SQObj_M* m_pStack88;          // +0x88
};

struct SQCompileSpan_M
{
    const char* m_pCur;           // +0x00
    const char* m_pEnd;           // +0x08
    const char* m_pStart;         // +0x10
};

struct SQInstr16_M
{
    u32 m_nOp;                    // +0x00
    s32 m_nArg1;                  // +0x04
    u32 m_nArg2;                  // +0x08
    u16 m_wArg3;                  // +0x0C
    u16 m_wArg4;                  // +0x0E
};
static_assert(sizeof(SQInstr16_M) == 0x10, "SQInstr16_M size");

struct SQFuncState_M
{
    u8 m_Pad0000[0x4378];
    u32* m_pBreakList4378;        // +0x4378
    u32 m_nBreakCount4380;        // +0x4380
    u8 m_Pad4384[0x0C];
    u32* m_pContList4390;         // +0x4390
    u32 m_nContCount4398;         // +0x4398
    u8 m_Pad439C[0x64];
    SQInstr16_M* m_pInstrs4400;   // +0x4400
    u32 m_nInstrCount4408;        // +0x4408
    u8 m_Pad440C[0x1C];
    u32 m_nLastTarget4428;        // +0x4428
    u8 m_Pad442C[0xDC];
    u8 m_bCanOptimize4508;        // +0x4508
};

struct SQCompiler_M
{
    u8 m_bConstFlag00;            // +0x00
    u8 m_Pad01[0x07];
    SQFuncState_M* m_pFuncState08;// +0x08
    u8 m_Pad10[0x240];
    s32 m_nVecTag250;             // +0x250
    u32 m_nPad254;
    s32* m_pScopeVec258;          // +0x258
    u32 m_nScopeCount260;         // +0x260
    u32 m_nScopeCap264;           // +0x264
};

struct SQJumpPatchList_M
{
    s32 m_nCount;                 // +0x00
    u32 m_nOffsets[1];            // +0x04
};

struct SQHashNode_M
{
    SQHashNode_M* m_pNext;        // +0x00
    SQHashNode_M* m_pPrev;        // +0x08
    u64 m_nKey10;                 // +0x10
    u64 m_nVal18;                 // +0x18
};

struct SQHashBucket_M
{
    SQHashNode_M* m_pFirst;       // +0x00
    SQHashNode_M* m_pLast;        // +0x08
};

struct SQHashTable_M
{
    u64 m_nPad00;
    SQHashNode_M* m_pHead08;      // +0x08
    u64 m_nSize10;                // +0x10
    SQHashBucket_M* m_pBuckets18; // +0x18
    u8 m_Pad20[0x10];
    u64 m_nMask30;                // +0x30
};

struct SQListNode_M
{
    u8 m_Pad00[0x10];
    void* m_pLink10;              // +0x10
    void* m_pSubObj18;            // +0x18
    u8 m_Pad20[0x30];
    SQListNode_M* m_pNext50;      // +0x50
    SQListNode_M* m_pPrev58;      // +0x58
};

struct SQListOwner_M
{
    u8 m_Pad000[0x268];
    u8* m_pPool268;               // +0x268
    u8 m_Pad270[0x148];
    u8 m_SubOwner3B8[8];          // +0x3B8
};

struct SQScriptContext_M
{
    u8 m_Pad00[0x08];
    SQVM_M* m_pVM08;              // +0x08
    u8 m_Pad10[0x08];
    SQObj_M m_ErrObj18;           // +0x18
    u8 m_Pad28[0x0C];
    s32 m_nActiveCount34;         // +0x34
    s32 m_nContextMode38;         // +0x38
};

struct SQClassDef_M
{
    u8 m_Pad00[0x40];
    void* m_pMemberMap40;         // +0x40
    u8 m_Pad48[0x10];
    u8* m_pMethods58;             // +0x58
    u8 m_Pad60[0x10];
    u8* m_pDefaults70;            // +0x70
};

struct SQInstanceObj_M
{
    u8 m_Pad00[0x48];
    SQClassDef_M* m_pClass48;     // +0x48
    u8 m_Pad50[0x18];
    SQObj_M m_Fields68[1];        // +0x68
};

struct SQClassSlot_M
{
    u64 m_nPad00;
    u32 m_nFlags08;               // +0x08
};

struct SQTokenBuffer_M
{
    u8 m_Pad00[0x20];
    SQInstr16_M* m_pData20;       // +0x20
    s32 m_nCap28;                 // +0x28
    s32 m_nCount2C;               // +0x2C
    s32 m_nSeqId30;               // +0x30
};

struct SQAstNode_M
{
    s32 m_nKind00;                // +0x00
    s32 m_nLine04;                // +0x04
    s32 m_nChildCount08;          // +0x08
    u8 m_Pad0C[0x0C];
    SQObj_M m_ConstVal18;         // +0x18
    u8 m_Pad28[0x08];
    SQAstNode_M* m_pChildren30[2];// +0x30
};

struct SQUserDataObj_M
{
    u8 m_Pad00[0x40];
    SQRefObj_M* m_pDelegate40;    // +0x40
};

struct SQStackInfo_M
{
    u64 m_nPad00;
    const char* m_pszSource08;    // +0x08
    s32 m_nLine10;                // +0x10
    u32 m_nPad14;
    u64 m_nPad18;
};

struct MilesAsyncHandle_M
{
    u8 m_Pad000[0x120];
    s32 m_nSlotIdx120;            // +0x120
    u8 m_bPad124;
    u8 m_bCancelled125;           // +0x125
};

struct MilesAsyncSlot64_M
{
    u8 m_Pad00[0x3F];
    u8 m_nState3F;                // +0x3F
};
static_assert(sizeof(MilesAsyncSlot64_M) == 0x40, "MilesAsyncSlot64_M size");

struct MilesTimerEntry16_M
{
    u32 m_hEntA00;                // +0x00
    u32 m_hEntB04;                // +0x04
    f32 m_flStartTime08;          // +0x08
    f32 m_flEndTime0C;            // +0x0C
};
static_assert(sizeof(MilesTimerEntry16_M) == 0x10, "MilesTimerEntry16_M size");

struct MilesEntHandle_M
{
    u8 m_Pad00[0x08];
    u32 m_hHandle08;              // +0x08
};

struct MilesGlobalTime_M
{
    u8 m_Pad00[0x10];
    f32 m_flCurTime10;            // +0x10
};

struct SQClassNameObj_M
{
    u8 m_Pad00[0xB0];
    u32 m_nNameTypeB0;            // +0xB0
    u32 m_nPadB4;
    SQStringObj_M* m_pNameB8;     // +0xB8
};

struct SQTypeNode_M
{
    volatile s32 m_nKind00;       // +0x00
    s32 m_nPad04;
    s32 m_nPad08;
    s32 m_nNextOff0C;             // +0x0C
};

struct SQTypeCompiler_M
{
    u8 m_Pad000[0x38B];
    u8 m_bRequireType38B;         // +0x38B
    u8 m_bParsedType38C;          // +0x38C
    u8 m_Pad38D[0x03];
    SQVM_M* m_pVM390;             // +0x390
};

struct SQTypeAllocObj_M
{
    u8 m_Pad00[0x08];
    s32 m_nRefCount08;            // +0x08
    u8 m_Pad0C[0x3C];
    u8 m_TypeData48[8];           // +0x48
};

struct SQClosureObj_M
{
    u8 m_Pad00[0x90];
    u8 m_TypeInfo90[8];           // +0x90
};

struct SQAstFlag2_M
{
    u8 m_bFlag0;
    u8 m_bFlag1;
};

struct SQTreeNode24_M
{
    u16 m_wLeft;                  // +0x00
    u16 m_wRight;                 // +0x02
    u32 m_nPad04;
    u64 m_nKey08;                 // +0x08
    u64 m_nVal10;                 // +0x10
};
static_assert(sizeof(SQTreeNode24_M) == 0x18, "SQTreeNode24_M size");

struct SQTreeMap_M
{
    bool (*m_pfnLess)(const u64* a, const u64* b); // +0x00
    SQTreeNode24_M* m_pNodes08;   // +0x08
    u8 m_Pad10[0x10];
    u16 m_wRoot20;                // +0x20
};

extern "C"
{
    __declspec(dllimport) void __stdcall Miles_EnterCritSec(void* pCs);
    __declspec(dllimport) void __stdcall Miles_LeaveCritSec(void* pCs);

    extern u8 g_SQTypeTag_Miles[8];
    extern void* g_SQLookupTables_M[8];
    extern s32 g_nSQMainThreadId;
    extern s32 g_nSQCurrentThreadId;
    extern s32 g_nSQActiveCtxCount;
    extern s32 g_nSQDeferredCtxCount;
    extern SQScriptContext_M* g_pSQCtxStacks[1024];
    extern u8 g_MilesAsyncCritSec[40];
    extern MilesAsyncSlot64_M g_MilesAsyncSlots[256];
    extern MilesTimerEntry16_M g_MilesTimers[16];
    extern u64 g_nMilesTimerCount;
    extern MilesGlobalTime_M* g_pMilesGlobals;

    extern void SQ_InitLexer_M(void* pCompiler, SQVM_M* v, SQCompileSpan_M* pSpan, const char* pszSource);
    extern u8 SQ_CompileInternal_M(void* pCompiler, void* a, void* b, s32 nCtx, void* c, s32 nNeg1);
    extern void* SQ_Realloc_M(void* pOld, u32 nOldSize, u32 nNewSize, s32 nTag);
    extern void* SQ_ParseExpr_M(SQCompiler_M* pComp);
    extern void SQ_EmitExpr_M(SQCompiler_M* pComp, void* pExpr, s32 nZero);
    extern void SQ_FreeStd_M(void* pMem, u64 nSize);
    extern const char* SQ_TypeToString_M(s32 nType);
    extern void SQ_Sprintf_M(char* pDst, const char* pszFmt, ...);
    extern s32 SQ_ThrowError_M(SQVM_M* v, const char* pszMsg);
    extern void sq_pushbool_m(SQVM_M* v, u32 bVal);
    extern void sq_pushinteger_m(SQVM_M* v, s32 nVal);
    extern void sq_pushstring_m(SQVM_M* v, const char* pszStr, s32 nLen);
    extern s32 SQ_ToStringInternal_M(SQVM_M* v, s32 nIdx, s32 nZero, s32* pOutLen, const char** ppOutStr);
    extern void SQ_SubCleanupA_M(void* pSub);
    extern void SQ_SubCleanupB_M(void* pSub);
    extern void SQ_DestroySubNode_M(void* pCtx, SQListOwner_M* pOwner, void* pSub, void* pSubOwner);
    extern bool SQ_TableGet_M(void* pMap, void* pKey, SQClassSlot_M* pOutSlot);
    extern void SQ_AssignObj_M(void* pDst, const void* pSrc);
    extern void* SQ_GetInstanceUp_M(SQVM_M* v, SQObj_M* pObj, void* pTag);
    extern void SQ_MilesSetSoundA(void* pEnt, const char* pszStr);
    extern void SQ_MilesSetSoundB(void* pEnt, const char* pszStr);
    extern void SQ_ReportError_M(void* pErrHandler, SQVM_M* v);
    extern SQRefObj_M* SQ_CreateString_M(void* pStrTable, const char* pszStr, s32 nLen);
    extern u32* SQ_AddRefTable_M(void* pRefTable, SQObj_M* pObj, u64* pA, u64* pB, u8 bOne);
    extern bool SQ_HasStringKey_M(SQVM_M* v, void* pTable, SQObj_M* pKey);
    extern s32 SQ_Vsnprintf_M(char* pBuf, u64 nCap, const char* pszFmt, va_list ap);
    extern void SQ_Utf8Sanitize_M(char* pBuf, s32 nMaxLen);
    extern void __declspec(noreturn) SQ_InvalidParam_M();
    extern bool SQ_PushSlotTarget_M(void* pCtx, void* pTarget);
    extern void SQ_NewSlot_M(SQVM_M* v, s32 nIdx);
    extern void SQ_PushScriptObj_M(void* pCtx, void* pObj);
    extern s32 Miles_AsyncWaitCancel(MilesAsyncHandle_M* pHandle, s32 nTimeout);
    extern s32 SQ_GetStackInfo_M(SQVM_M* v, s32 nLevel, SQStackInfo_M* pOut);
    extern void SQ_LogScriptError_M(void* pLogger, SQVM_M* v, s32 nLine, const char* pszSrc, const char* pszKind, const char* pszMsg);
    extern void SQ_FlushLog_M(void* pLogger);
    extern SQAstNode_M* SQ_FoldAstNode_M(void* pCtx, SQAstNode_M* pNode, SQAstNode_M* pParent);
    extern bool SQ_VMSet_M(SQVM_M* v, SQObj_M* pTarget, SQObj_M* pKey, SQObj_M* pVal, u8 bZero);
    extern void SQ_RaiseIndexError_M(SQVM_M* v, SQObj_M* pTarget, SQObj_M* pKey);
    extern s32 Miles_FindTimerSlot(MilesEntHandle_M* pA, MilesEntHandle_M* pB);
    extern s32 SQ_PopTarget_M(SQFuncState_M* pFS);
    extern void __declspec(noreturn) SQ_CompileError_M(void* pComp, SQAstNode_M* pNode, const char* pszFmt, ...);
    extern void SQ_AddInstruction_M(SQFuncState_M* pFS, SQInstr16_M* pInstr);

    extern u8 g_SQConstParentDummy[8];
    extern SQAstFlag2_M g_SQAstFlagTable[64];
    extern u8 g_bMilesBuildTagMismatch;
    extern u8 g_bMilesLogSuppressed;
    extern char g_szMilesLogBuf[1024];

    extern void SQ_ForwardDebugLog_M(void* a, void* b, void* c, s32 d, void* e, void* f, void* g, s32 h);
    extern s32 SQ_Snprintf_M(char* pDst, s64 nCap, const char* pszFmt, ...);
    extern s32 SQ_SpinOffInternal_M(SQVM_M* v, f32 flDelay, s32 nArgCount, s32 nFlags);
    extern void SQClass_Dtor_M(void* pThis);
    extern void SQInstance_Dtor_M(void* pThis);
    extern void* SQ_ParseTypeInternal_M(SQTypeCompiler_M* pComp, void** ppBuf, s32* pCap, s32 nZero, u8 bA, u8 bB, u8 bC);
    extern void* SQ_InternType_M(SQSharedState_M* pShared, void* pType);
    extern const char* SQ_GetTokenName_M(SQTypeCompiler_M* pComp, char* pBuf);
    extern void __declspec(noreturn) SQ_TypeError_M(SQTypeCompiler_M* pComp, const char* pszFmt, ...);
    extern s32 SQ_CalcTypeSize_M(SQTypeNode_M* pNode);
    extern SQTypeAllocObj_M* SQ_AllocTypeObj_M(SQSharedState_M* pShared, s32 nSize);
    extern void SQ_PopulateTypeObj_M(SQTypeCompiler_M* pComp, SQTypeNode_M* pNode, void* pOutData, u8 bOne, u8 bFlag);
    extern bool SQ_ParseTypeInto_M(void* pCompiler, void* pOutType);
    extern void SQ_FinalizeClosureType_M(SQClosureObj_M* pClosure);
    extern const char* Miles_Strstr(const char* a, const char* b);
    extern void Miles_LogAppendFmt(char* pDst, s64 nRemain, const char* pszFmt, const char* pszMsg);
    extern SQTreeNode24_M* SQ_TreeGetNode_M(SQTreeMap_M* pTree, u16 wIdx);
}

static inline void SQ_PopOne_M(SQVM_M* pVM)
{
    s32 nTop = --pVM->m_nTop78;
    SQObj_M* pSlot = &pVM->m_pStack88[nTop];
    u32 nType = pSlot->m_nType;
    pSlot->m_nType64 = 0x1000001ULL;
    if (nType & 0x8000000u)
    {
        SQRefObj_M* pObj = pSlot->m_pRef;
        pSlot->m_pRef = 0;
        if (--pObj->m_nRefCount == 0)
            pObj->Release();
    }
    else
    {
        pSlot->m_pRef = 0;
    }
}

// @decomp va=0x141058820 symbol=SQ_HasValidInstanceUserData_M status=cleaned name=SQ_HasValidInstanceUserData_M subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_HasValidInstanceUserData_M(SQVM_M* v)
{
    void* pUserData;
    s32 nErr;
    SQObj_M* pObj = &v->m_pStackBase58[0];
    if ((pObj->m_nType & 0x408000u) == 0)
    {
        nErr = SQ_ThrowError_M(v, "the object is not a class instance");
    }
    else
    {
        pUserData = pObj->m_pRef->m_pUserData50;
        nErr = 0;
    }
    void* pPtr = (nErr >= 0) ? pUserData : 0;
    sq_pushbool_m(v, pPtr != 0);
    return 1;
}

// @decomp va=0x1410576d0 symbol=SQ_PushActiveContext_M status=cleaned name=SQ_PushActiveContext_M subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_PushActiveContext_M(SQScriptContext_M* pCtx)
{
    s32 nSlot;
    s64 nBase;
    s32* pCounter;
    if (pCtx->m_nContextMode38 == 0 && g_nSQMainThreadId != -1 && g_nSQMainThreadId != g_nSQCurrentThreadId)
    {
        nBase = 0x200;
        nSlot = g_nSQDeferredCtxCount;
        pCounter = &g_nSQDeferredCtxCount;
    }
    else
    {
        nBase = 0;
        nSlot = g_nSQActiveCtxCount;
        pCounter = &g_nSQActiveCtxCount;
    }
    ++pCtx->m_nActiveCount34;
    g_pSQCtxStacks[nSlot + nBase] = pCtx;
    *pCounter = nSlot + 1;
}

// @decomp va=0x1410799d0 symbol=SQ_FoldAstRecursive_M status=cleaned name=SQ_FoldAstRecursive_M subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQAstNode_M* SQ_FoldAstRecursive_M(void* pCtx, SQAstNode_M* pNode, SQAstNode_M* pParent)
{
    if (pNode->m_nKind00 == 0x25)
    {
        pNode->m_pChildren30[0] = SQ_FoldAstRecursive_M(pCtx, pNode->m_pChildren30[0], pNode);
        SQAstNode_M* pFolded = SQ_FoldAstNode_M(pCtx, pNode, pParent);
        pNode->m_pChildren30[1] = SQ_FoldAstRecursive_M(pCtx, pNode->m_pChildren30[1], pNode);
        return pFolded;
    }
    for (s32 i = 0; i < pNode->m_nChildCount08; ++i)
    {
        pNode->m_pChildren30[i] = SQ_FoldAstRecursive_M(pCtx, pNode->m_pChildren30[i], pNode);
    }
    return SQ_FoldAstNode_M(pCtx, pNode, pParent);
}

// @decomp va=0x141070a10 symbol=SQ_EmitCompareOp_M status=cleaned name=SQ_EmitCompareOp_M subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_EmitCompareOp_M(SQCompiler_M* pComp, s32 nTok, s32 nFlags)
{
    u32 nOp;
    switch (nTok)
    {
    case 0x121: nOp = 0x54; break;
    case 0x122: nOp = 0x53; break;
    case 0x13D: nOp = 0x55; break;
    case 0x13E: nOp = 0x56; break;
    default:    nOp = 0;    break;
    }
    SQInstr16_M instr;
    s32 nArg1 = SQ_PopTarget_M(pComp->m_pFuncState08);
    instr.m_nOp = nOp;
    s32 nArg2 = SQ_PopTarget_M(pComp->m_pFuncState08);
    instr.m_nArg2 = (u32)nArg2;
    instr.m_nArg1 = nArg1;
    instr.m_wArg3 = (u16)nFlags;
    instr.m_wArg4 = 0;
    SQ_AddInstruction_M(pComp->m_pFuncState08, &instr);
}

// @decomp va=0x14106d890 symbol=SQ_ParseTypeExpr_M status=cleaned name=SQ_ParseTypeExpr_M subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQ_ParseTypeExpr_M(SQTypeCompiler_M* pComp, u8 bA, u8 bB, u8 bC)
{
    u8 buf[0x400];
    void* pBufPtr = buf;
    s32 nCap = 0x40;
    void* pParsed = SQ_ParseTypeInternal_M(pComp, &pBufPtr, &nCap, 0, bA, bB, bC);
    if (!pParsed)
    {
        if (pComp->m_bRequireType38B)
        {
            char szTok[0x80];
            SQ_TypeError_M(pComp, "expected type; found %s", SQ_GetTokenName_M(pComp, szTok));
        }
        pComp->m_bParsedType38C = 0;
        return *(void**)((u8*)pComp->m_pVM390->m_pShared60 + 0x4008);
    }
    return SQ_InternType_M(pComp->m_pVM390->m_pShared60, pParsed);
}



// ============================================================================
// Wave 4 Batch 2: Sweet-spot Miles & Squirrel compiler routines
// ============================================================================

struct SQClassObj_M2
{
    u8 m_Pad00[0xB0];
    u32 m_nNameTypeB0;            // +0xB0
    u32 m_nPadB4;
    u8* m_pNameStrB8;             // +0xB8
};

struct SQInstr16_M2
{
    s32 m_nOp00;
    s32 m_nArg04;
    u64 m_nRest08;
};
static_assert(sizeof(SQInstr16_M2) == 0x10, "SQInstr16_M2");

struct SQFuncState_M2
{
    u8 m_Pad0000[0x4378];
    u32* m_pBreaks4378;           // +0x4378
    u32 m_nBreakCount4380;        // +0x4380
    u8 m_Pad4384[0x0C];
    u32* m_pConts4390;            // +0x4390
    u32 m_nContCount4398;         // +0x4398
    u8 m_Pad439C[0x64];
    SQInstr16_M2* m_pInstrs4400;  // +0x4400
    u32 m_nInstrCount4408;        // +0x4408
    u8 m_Pad440C[0x1C];
    u32 m_nTargetPos4428;         // +0x4428
    u8 m_Pad442C[0xDC];
    u8 m_bFlag4508;               // +0x4508
};
static_assert(__builtin_offsetof(SQFuncState_M2, m_bFlag4508) == 0x4508, "m_bFlag4508");

struct SQCompilerCtx_M2
{
    u8 m_bFlag00;
    u8 m_Pad01[7];
    SQFuncState_M2* m_pFS08;      // +0x08
};

struct SQJumpList_M2
{
    s32 m_nCount00;               // +0x00
    u32 m_anPos04[1];             // +0x04
};

struct SQAstToken_M2
{
    s32 m_nKind00;                // +0x00
};

struct SQTokenBuf_M2
{
    u8 m_Pad00[0x20];
    SQInstr16_M2* m_pData20;      // +0x20
    s32 m_nCap28;                 // +0x28
    s32 m_nCount2C;               // +0x2C
    s32 m_nNextId30;              // +0x30
};

extern "C"
{
    s32 SQ_Snprintf_M2(char* pDst, s64 nSize, const char* pszFmt, ...);
    SQAstToken_M2* SQ_ParseConstInner_M2(SQCompilerCtx_M2* pComp);
    SQAstToken_M2* SQ_FoldConstExpr_M2(SQCompilerCtx_M2* pComp, SQAstToken_M2* pNode, void* pCtx);
    SQAstToken_M2* SQ_FindNonConst_M2(SQCompilerCtx_M2* pComp, SQAstToken_M2* pNode);
    __declspec(noreturn) void SQ_CompileErrAt_M2(SQCompilerCtx_M2* pComp, SQAstToken_M2* pNode, const char* pszMsg);
    extern u8 g_SQConstFoldCtx_M2[8];
    s32 SQ_Vsnprintf_M2(char* pDst, u64 nSize, const char* pszFmt, va_list ap);
    void SQ_TruncateFmtBuf_M2(char* pDst, s32 nMax);
    void SQ_EmitPopTrap_M2(SQFuncState_M2* pFS);
    void Miles_DestroySubA_M2(void* pSub);
    void Miles_DestroySubB_M2(void* pSub);
    void* SQ_ReallocBuf_M2(void* pOld, s32 nOldBytes, s32 nNewBytes);
}



// ============================================================================
// Wave 4 Batch 3: Zero-callee-saved Miles & Squirrel VM helpers
// ============================================================================

struct MilesListNode_M3
{
    MilesListNode_M3* m_pNext00;  // +0x00
    MilesListNode_M3* m_pPrev08;  // +0x08
};

struct MilesListHead_M3
{
    u64 m_nPad00;
    u64 m_nPad08;
    u64 m_nCount10;               // +0x10
};

struct SQStackSlot16_M3
{
    u32 m_nType00;                // +0x00
    u32 m_nPad04;
    union
    {
        s32 m_nInt08;
        f32 m_flFloat08;
        u64 m_nRaw08;
    };
};
static_assert(sizeof(SQStackSlot16_M3) == 0x10, "SQStackSlot16_M3");

struct SQVMMinMax_M3
{
    u8 m_Pad00[0x58];
    SQStackSlot16_M3* m_pStack58; // +0x58
};

struct SQConstAstNode_M3
{
    u8 m_Pad00[0x18];
    u32 m_nType18;                // +0x18
    u32 m_nPad1C;
    union
    {
        s32 m_nInt20;
        f32 m_flFloat20;
    };
};

extern "C"
{
    extern void Miles_ForwardSoundCall_M3(void* a, void* b, void* c, s32 d, void* e, u64 f, void* g, s32 h);
    extern void Miles_FreeNode32_M3(void* pNode, u64 nSize);
    extern void Miles_SetChannelFloat_M3(void* pVM, f32 flVal, s32 nMode, s32 nSub);
    extern const char* SQ_TypeNameFromId_M3(u32 nType);
    [[noreturn]] extern void SQ_ConstTypeError_M3(void* pComp, void* pNode, const char* pszFmt, const char* pszType);
    extern void SQ_PushIntResult_M3(void* pVM, s32 nVal);
    extern void SQ_PushFloatResult_M3(void* pVM, f32 flVal);
}



// ============================================================================
// Wave 4 Batch 4: Prong B Squirrel parser & AST validation call-chain routines
// ============================================================================

struct SQParserState_M4
{
    u32 m_nPad00;
    s32 m_nCurTok04;              // +0x04
    void* m_pArena08;             // +0x08
    u8 m_Pad10[0x10];
    u8 m_Lexer20[0x40];           // +0x20
};

struct SQAstBinNode_M4
{
    u8 m_Pad00[0x28];
    s32 m_nOp28;                  // +0x28
    s32 m_nSubOp2C;               // +0x2C
    SQAstBinNode_M4* m_pLeft30;   // +0x30
    SQAstBinNode_M4* m_pRight38;  // +0x38
};

struct SQAstCheckNode_M4
{
    s32 m_nKind00;                // +0x00
    s32 m_nPad04;
    s32 m_nChildCount08;          // +0x08
    u8 m_Pad0C[0x24];
    SQAstCheckNode_M4* m_apChildren30[1]; // +0x30
};

struct SQVariantSlot16_M4
{
    void* m_pData00;              // +0x00
    u32 m_nPad08;
    u16 m_wFlags0C;               // +0x0C
    s16 m_wType0E;                // +0x0E
};
static_assert(sizeof(SQVariantSlot16_M4) == 0x10, "SQVariantSlot16_M4");

struct SQVMRef_M4
{
    u64 m_nPad00;
    u8* m_pInner08;               // +0x08
};

extern "C"
{
    extern u8 g_SQAstKindTable_M4[];
    extern s32 SQ_LexNextTok_M4(void* pLexer);
    extern SQAstBinNode_M4* SQ_AllocAstNode_M4(void* pArena, s32 nKind, s32 nSub);
    extern SQAstBinNode_M4* SQ_ParseBitXor_M4(SQParserState_M4* pComp);
    extern SQAstBinNode_M4* SQ_ParseBitAnd_M4(SQParserState_M4* pComp);
    extern SQAstBinNode_M4* SQ_ParseEqual_M4(SQParserState_M4* pComp);
    extern SQAstBinNode_M4* SQ_ParseLogicalAnd_M4(SQParserState_M4* pComp);
    extern void SQ_ReleaseObjRef_M4(void* pShared4050, void* pObj);
    extern void SQ_FreeRaw_M4(void* pPtr, u64 nBytes);
    [[noreturn]] extern void SQ_AstCheckErr_M4(void* pComp, void* pNode, const char* pszMsg);
}



// ============================================================================
// Wave 4 Batch 5: Squirrel string rstrip builtin (204B)
// ============================================================================

struct SQStrStackSlot16_M5
{
    u32 m_nType00;
    u32 m_nPad04;
    u8* m_pObj08;
};

struct SQVMForStr_M5
{
    u8 m_Pad00[0x58];
    SQStrStackSlot16_M5* m_pStack58;
};

extern "C"
{
    extern s32 SQ_GetFallbackObjLen_M5(SQVMForStr_M5* pVM, u32 nType);
    extern s32 SQ_IsSpaceChar_M5(s32 ch);
    extern void SQ_PushStringLen_M5(SQVMForStr_M5* pVM, const char* pszStr, s32 nLen);
}

// ============================================================================
// Wave 4 Batch 6: Squirrel Math builtins (Min, Max, Asin, Acos)
// ============================================================================

struct SQMathSlot16_M6
{
    u32 m_nType00;
    u32 m_nPad04;
    union { s32 m_nInt08; f32 m_flFloat08; u64 m_nRaw08; };
};
static_assert(sizeof(SQMathSlot16_M6) == 0x10, "SQMathSlot16_M6");

struct SQMathVM_M6
{
    u8 m_Pad00[0x58];
    SQMathSlot16_M6* m_pStack58;
};

extern "C"
{
    extern f32 g_flSQMathOne_M6;
    extern f32 g_flSQMathEpsSq_M6;
    extern f32 g_flSQMathNegOne_M6;
    extern void SQ_PushFloat_M6(SQMathVM_M6* pVM, f32 flVal);
    extern s32 SQ_ThrowMathErr_M6(SQMathVM_M6* pVM, const char* pszMsg);
    extern f32 SQ_Asinf_M6(f32 x);
    extern f32 SQ_Acosf_M6(f32 x);
}

// ============================================================================
// Wave 4 Batch 7: Straight-Line Miles Cleanup & Squirrel Compiler Helpers
// ============================================================================

struct SQSpanArg_M7
{
    const char* m_pBegin00;
    const char* m_pEnd08;
    const char* m_pCur10;
};

struct SQDynArray_M7
{
    s32 m_nTag00;                 // +0x00 (+0x250)
    u32 m_nPad04;
    u32* m_pData08;               // +0x08 (+0x258)
    u32 m_nCount10;               // +0x10 (+0x260)
    u32 m_nCap14;                 // +0x14 (+0x264)
};

struct SQCompilerPush_M7
{
    u8 m_Pad00[0x250];
    SQDynArray_M7 m_Stack250;     // +0x250
};

struct SQSharedErr_M7
{
    u8 m_Pad0000[0x4238];
    void* m_pCompiler4238;        // +0x4238
    u8 m_Pad4240[0x1E8];
    void* m_pErrHandler4428;      // +0x4428
    s32 m_nTag4430;               // +0x4430
    u32 m_nPad4434;
    s32 m_nErrorCount4438;        // +0x4438
    u32 m_nPad443C;
    char* m_pszErrBuf4440;        // +0x4440
    s32 m_nErrBufCap4448;         // +0x4448
};

struct SQVMErr_M7
{
    u8 m_Pad00[0x58];
    SQMathSlot16_M6* m_pStack58;  // +0x58
    SQSharedErr_M7* m_pShared60;  // +0x60
};

extern "C"
{
    extern void Miles_CleanupSubA_M7(void* pSub);
    extern void Miles_CleanupSubB_M7(void* pSub);
    extern void* SQ_ReallocBuf_M7(void* pOld, u32 nOldBytes, u32 nNewBytes, s32 nTag);
    extern const char* SQ_TypeName_M7(s32 nType);
    extern void SQ_FormatBuf_M7(char* pDst, const char* pszFmt, const char* pszType);
    extern s32 SQ_ThrowErrStr_M7(SQVMErr_M7* pVM, const char* pszMsg);
    extern void* SQ_ParseSubExpr_M7(SQCompilerPush_M7* pComp);
    extern void SQ_EmitSubExpr_M7(SQCompilerPush_M7* pComp, void* pExpr, s32 nZero);
    extern void SQ_InitLexerSpan_M7(void* pComp, SQVMErr_M7* pVM, SQSpanArg_M7* pSpan, const char* pszSrc);
    extern u8 SQ_CompileBuffer_M7(void* pComp, void* a, void* b, s32 nTag, void* c, s32 nNeg1);
    extern u8 g_MilesEntTag_M7[];
    extern void* SQ_ResolveMilesEnt_M7(SQVMErr_M7* pVM, SQMathSlot16_M6* pSlot, void* pTag);
    extern void Miles_SetSoundNameA_M7(void* pEnt, const char* pszName);
    extern void Miles_SetSoundNameB_M7(void* pEnt, const char* pszName);
    extern void SQ_ReportMilesErr_M7(void* pHandler, SQVMErr_M7* pVM);
    extern s32 SQ_FormatPrintArg_M7(SQVMErr_M7* pVM, s32 nArg, s32 nZero, s32* pOutLen, const char** ppOutStr);
    extern void SQ_PushStrLen_M7(SQVMErr_M7* pVM, const char* pszStr, s32 nLen);
    extern void* g_apSQLookupTables_M7[];
    extern bool SQ_HasKeyInTable_M7(SQVMErr_M7* pVM, void* pTable, SQMathSlot16_M6* pKey);
    extern void SQ_PushBool_M7(SQVMErr_M7* pVM, u32 bVal);
}

// @decomp va=0x14105fd80 symbol=SQ_BuiltinFormatStr_M7 status=cleaned name=SQ_BuiltinFormatStr_M7 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_BuiltinFormatStr_M7(SQVMErr_M7* pVM, s32 nArg)
{
    s32 nIdx = nArg;
    const char* pszOut = 0;
    nArg = 0;
    if (SQ_FormatPrintArg_M7(pVM, nIdx, 0, &nArg, &pszOut) < 0)
        return -1;
    SQ_PushStrLen_M7(pVM, pszOut, nArg);
    return 1;
}




// ============================================================================
// Wave 4 Batch 8: Miles Channel Bank Constructor & List Helpers
// ============================================================================

struct MilesListNode32_M8
{
    MilesListNode32_M8* m_pNext00;
    MilesListNode32_M8* m_pPrev08;
};

struct MilesListHead_M8
{
    u8 m_Pad00[0x10];
    u64 m_nCount10;
};

struct MilesVec16_M8
{
    u64 a, b;
};

extern "C"
{
    extern MilesVec16_M8 g_MilesDefaultRange_M8;
    extern void Miles_FreeNode32_M8(void* pMem, u64 nSize);
}

// @decomp va=0x141048a30 symbol=Miles_InitChannelBank_M8 status=cleaned name=Miles_InitChannelBank_M8 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u8* Miles_InitChannelBank_M8(u8* pBank, u32 nMode)
{
    *(volatile u32*)(pBank + 0x20) = nMode;
    __m128 vDef;
    {
        u8* pSub = pBank + 0x28;
        *(volatile u64*)(pSub + 0x00) = 0;
        *(volatile u16*)(pSub + 0x08) = 0;
        *(volatile u64*)(pSub + 0x10) = 0;
        *(volatile u64*)(pSub + 0x18) = 0;
        *(volatile u64*)(pSub + 0x20) = 0;
        *(volatile u64*)(pSub + 0x38) = 0;
        *(volatile u64*)(pSub + 0x40) = 0;
        *(volatile u16*)(pSub + 0x48) = 0;
        *(volatile u64*)(pSub + 0x50) = 0;
        *(volatile u64*)(pSub + 0x58) = 0;
        *(volatile u8*)(pSub + 0x70) = 0;
        vDef = _mm_loadu_ps((const float*)&g_MilesDefaultRange_M8);
        _mm_storeu_ps((float*)(pSub + 0x28), vDef);
        _mm_storeu_ps((float*)(pSub + 0x60), vDef);
        _mm_storeu_ps((float*)(pSub + 0x78), vDef);
        *(u8* volatile*)(pBank + 0x80) = pSub;
        *(u8* volatile*)(pBank + 0x78) = pSub;
    }

#define MILES_INIT_SUB_M8(off) do { \
        u8* pSub = pBank + (off) + 8; \
        *(volatile u32*)(pBank + (off)) = nMode; \
        *(volatile u64*)(pSub + 0x00) = 0; \
        *(volatile u16*)(pSub + 0x08) = 0; \
        *(volatile u64*)(pSub + 0x10) = 0; \
        *(volatile u64*)(pSub + 0x18) = 0; \
        *(volatile u64*)(pSub + 0x20) = 0; \
        _mm_storeu_ps((float*)(pSub + 0x28), vDef); \
        *(volatile u64*)(pSub + 0x38) = 0; \
        *(volatile u64*)(pSub + 0x40) = 0; \
        *(volatile u16*)(pSub + 0x48) = 0; \
        *(volatile u64*)(pSub + 0x50) = 0; \
        *(volatile u64*)(pSub + 0x58) = 0; \
        _mm_storeu_ps((float*)(pSub + 0x60), vDef); \
        *(volatile u8*)(pSub + 0x70) = 0; \
        _mm_storeu_ps((float*)(pSub + 0x78), vDef); \
        *(u8* volatile*)(pBank + (off) + 0x60) = pSub; \
        *(u8* volatile*)(pBank + (off) + 0x58) = pSub; \
    } while (0)

    MILES_INIT_SUB_M8(0xB0);
    MILES_INIT_SUB_M8(0x140);
    MILES_INIT_SUB_M8(0x1D0);
    MILES_INIT_SUB_M8(0x280);
    MILES_INIT_SUB_M8(0x310);
#undef MILES_INIT_SUB_M8
    return pBank;
}

// @decomp va=0x141052900 symbol=Miles_FreeListNode_M8 status=cleaned name=Miles_FreeListNode_M8 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_FreeListNode_M8(void* pUnused, void* pNode)
{
    (void)pUnused;
    Miles_FreeNode32_M8(pNode, 0x20);
}


// ============================================================================
// Wave 4 Batch 9: Miles Channel Bank Destructor
// ============================================================================

extern "C"
{
    extern void Miles_DestroySubA_M9(u8* pSub);
    extern void Miles_DestroySubB_M9(u8* pSub);
}



// ============================================================================
// Wave 4 Batch 10: Miles / Script Compiler Array & Dispatch Helpers
// ============================================================================

struct MilesU32Vec_M10
{
    u8 m_Pad00[0x250];
    u32 m_nAllocFlags250;         // +0x250
    u32 m_nPad254;
    u32* m_pData258;              // +0x258
    u32 m_nCount260;              // +0x260
    u32 m_nCap264;                // +0x264
};

extern "C"
{
    extern u32* Miles_ReallocU32_M10(u32* pOld, u32 nOldBytes, u32 nNewBytes, u32 nFlags);
    extern void* Miles_EvalScopeA_M10(MilesU32Vec_M10* pThis);
    extern void Miles_EvalScopeB_M10(MilesU32Vec_M10* pThis, void* pRes, u32 nZero);
    extern void Miles_DispatchEvt7_M10(void* a1, void* a2, void* a3, u32 a4, void* a5, void* a6, void* a7, u32 a8);
}



// ============================================================================
// Wave 4 Batch 11: Tight-Block Miles Async & Script AST Helpers
// ============================================================================

struct SQAstWalkNode_M11
{
    s32 m_nKind00;                // +0x00
    s32 m_nLoc04;                 // +0x04
    s32 m_nChildCount08;          // +0x08
    u32 m_nPad0C;
    u8 m_Pad10[0x20];
    SQAstWalkNode_M11* m_apChildren30[1]; // +0x30
};

struct SQEmitState_M11
{
    u8 m_Pad0000[0x4400];
    u8* m_pInstrs4400;            // +0x4400
    u32 m_nInstrCount4408;        // +0x4408
    u8 m_Pad440C[0x1C];
    u32 m_nLastJump4428;          // +0x4428
};

struct SQEmitDriver_M11
{
    u64 m_q00;
    SQEmitState_M11* m_pState08;  // +0x08
};

extern "C"
{
    extern s32 Miles_CancelSlotImpl_M11(MilesAsyncHandle_M* pHandle, s32 nNegOne);
    extern void SQ_EmitLineNum_M11(SQEmitState_M11* pState, u32 nLine, u32 nZero);
    extern void SQ_EmitPreNode_M11(SQEmitDriver_M11* pDrv, SQAstWalkNode_M11* pNode);
    extern void SQ_EmitNodeBody_M11(SQEmitDriver_M11* pDrv, SQAstWalkNode_M11* pNode, s32 nNegOne);
    extern u8 g_aSQAstKindFlags_M11[256][2];
    extern void SQ_EmitPopResult_M11(SQEmitState_M11* pState);
}

