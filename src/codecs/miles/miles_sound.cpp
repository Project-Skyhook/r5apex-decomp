// Audio & Scripted VM Native Bindings
// Source Engine codecs/miles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cstdarg>

struct SQString
{
    u8 _pad00[0x40];
    char m_szVal[1];             // +0x40
};

struct SQObject
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQString* pString;
        struct SQTable* pTable;
        struct SQArray* pArray;
    } m_Val;                     // +0x08
};

struct SQSharedState
{
    u8 _pad00[0x4428];
    void* m_pErrorHandler;       // +0x4428
    s32 m_nAllocType;            // +0x4430
    u32 _pad4434;                // +0x4434
    s32 m_bHasError;             // +0x4438
};

struct SQVM
{
    u8 _pad00[0x48];
    void* m_pJmpBuf;             // +0x48
    u64* m_pErrorOut;            // +0x50
    SQObject* m_pStackBase;      // +0x58
    SQSharedState* m_pSharedState; // +0x60
    u8 _pad68[0x10];
    s32 m_nTop;                  // +0x78
    u8 _pad7c[0x0c];
    SQObject* m_pStack;          // +0x88
    u8 _pad90[0xa0];
    s32 m_nNativeCallDepth;      // +0x130
};

struct SQThreadState
{
    u8 _pad00[0x14c];
    s32 m_nSuspendFlag;          // +0x14c
    u8 m_SuspendQueue[0x20];     // +0x150
};

extern "C" SQObject g_SQNullObject;
extern "C" Vector g_vecAudioListenerPos;

extern "C" __declspec(noreturn) void CRT_longjmp(void* pJmpBuf, s32 nVal);
extern "C" s32 V_snprintf_sq(char* pDest, s64 nSize, const char* pszFmt, ...);
extern "C" s32 V_vsnprintf_fmt(char* pDest, s64 nSize, const char* pszFmt, va_list ap);
extern "C" void V_FixupTruncatedString(char* pBuf, s32 nMaxLen);
extern "C" s32 sq_throwerror(SQVM* pVM, const char* pszErr);
extern "C" void SQTable_Clear(void* pTable);
extern "C" void SQTable_Rehash(void* pTable, bool bForce);
extern "C" void SQObjectVec_Resize_SQ(void* pVec, u32 nSize, const SQObject* pFill);
extern "C" void SQArray_ShrinkToFit(void* pArray);
extern "C" s32 SQThread_RaiseError(SQVM* pVM, const char* pszMsg);
extern "C" void SQThread_PushWaitId(void* pQueue, s32 nWaitId);
extern "C" void CScriptVM_CallInternal(void* pVM, s32 nArg);
extern "C" void C_srand(u32 nSeed);
extern "C" f32 C_sqrtf(f32 flVal);
extern "C" s32 C_isspace(s32 ch);
extern "C" void sq_pushfloat(SQVM* pVM, f32 flVal);
extern "C" void sq_pushstring(SQVM* pVM, const char* pszStr, s32 nLen);
extern "C" s32 sqstd_format(SQVM* pVM, s32 nFmtIdx, s32 nOffset, s32* pOutLen, char** ppOutStr);
extern "C" s32 SQScript_ExecStep(SQVM* pVM);
extern "C" void SQScript_ExecBound(void* pArg1, const char* pszArg2);
extern "C" void SQScript_ReportError(void* pHandler, SQVM* pVM);

// @decomp va=0x141060f70 symbol=SQUserData_Describe status=cleaned name=SQUserData::vfunc_4 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQUserData_Describe(
    void* self, char* pBuf, s32 nBufSize)
{
    return V_snprintf_sq(pBuf, (s64)nBufSize, "/*userdata*/");
}

// @decomp va=0x1410601d0 symbol=CScriptVM_CallWithArg status=cleaned name=CScriptVM::CallWithArg subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 CScriptVM_CallWithArg(void* pVM, void* pUnused, s32 nArg)
{
    CScriptVM_CallInternal(pVM, nArg);
    return 1;
}

// @decomp va=0x14105e060 symbol=SQVM_AbortWithError status=cleaned name=SQVM::AbortWithError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void SQVM_AbortWithError(SQVM* self, u64 nErrorVal)
{
    if (self->m_pErrorOut)
    {
        *self->m_pErrorOut = nErrorVal;
    }
    CRT_longjmp(self->m_pJmpBuf, -1);
}

// @decomp va=0x14105ce60 symbol=SQMath_Srand status=cleaned name=SQMath::Srand subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQMath_Srand(SQVM* pVM)
{
    SQObject* pArg = &pVM->m_pStackBase[1];
    if (pArg->m_nType == 0x5000002U)
    {
        C_srand((u32)pArg->m_Val.nInt);
        return 0;
    }
    C_srand((u32)(s32)pArg->m_Val.flFloat);
    return 0;
}

// @decomp va=0x1410446a0 symbol=SQScript_ExecAndCheckError status=cleaned name=SQScript::ExecAndCheckError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQScript_ExecAndCheckError(SQVM* pVM)
{
    s32 nRet = SQScript_ExecStep(pVM);
    SQSharedState* pSS = pVM->m_pSharedState;
    if (pSS->m_bHasError != 0)
    {
        SQScript_ReportError(pSS->m_pErrorHandler, pVM);
        return -1;
    }
    return nRet;
}

// @decomp va=0x14104c660 symbol=SQThread_SuspendCheck status=cleaned name=SQThread::SuspendCheck subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQThread_SuspendCheck(SQVM* pVM, SQThreadState** ppState, s32 nWaitId)
{
    if (pVM->m_nNativeCallDepth > 2)
    {
        return SQThread_RaiseError(pVM, "Cannot suspend thread from within code function calls");
    }
    if ((*ppState)->m_nSuspendFlag == 0)
    {
        (*ppState)->m_nSuspendFlag = 1;
        SQThread_PushWaitId((*ppState)->m_SuspendQueue, nWaitId);
    }
    return 0;
}

// @decomp va=0x141044cf0 symbol=SQScript_ExecBoundAndCheckError status=cleaned name=SQScript::ExecBoundAndCheckError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQScript_ExecBoundAndCheckError(SQVM* pVM)
{
    SQObject* pBase = pVM->m_pStackBase;
    SQScript_ExecBound(&pBase[1].m_nPad, pBase[2].m_Val.pString->m_szVal);
    SQSharedState* pSS = pVM->m_pSharedState;
    if (pSS->m_bHasError == 0)
    {
        return 0;
    }
    SQScript_ReportError(pSS->m_pErrorHandler, pVM);
    return -1;
}

// @decomp va=0x14105fee0 symbol=sqstd_string_lstrip status=cleaned name=sqstd_string_lstrip subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sqstd_string_lstrip(SQVM* pVM)
{
    const char* pszStr = pVM->m_pStackBase[1].m_Val.pString->m_szVal;
    while (*pszStr != '\0' && C_isspace((u8)*pszStr))
    {
        ++pszStr;
    }
    sq_pushstring(pVM, pszStr, -1);
    return 1;
}

// @decomp va=0x1410446e0 symbol=SQScript_SetAudioListenerPos status=cleaned name=SQScript::SetAudioListenerPos subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQScript_SetAudioListenerPos(SQVM* pVM)
{
    Vector* pVec = (Vector*)&pVM->m_pStackBase[1].m_nPad;
    g_vecAudioListenerPos.x = pVec->x;
    g_vecAudioListenerPos.y = pVec->y;
    g_vecAudioListenerPos.z = pVec->z;
    SQSharedState* pSS = pVM->m_pSharedState;
    if (pSS->m_bHasError == 0)
    {
        return 0;
    }
    SQScript_ReportError(pSS->m_pErrorHandler, pVM);
    return -1;
}

// @decomp va=0x14105d370 symbol=SQMath_Sqrt status=cleaned name=SQMath::Sqrt subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQMath_Sqrt(SQVM* pVM)
{
    SQObject* pArg = &pVM->m_pStackBase[1];
    f32 flVal = (pArg->m_nType == 0x5000004U) ? pArg->m_Val.flFloat : (f32)pArg->m_Val.nInt;
    if (flVal < 0.0f)
    {
        return sq_throwerror(pVM, "Square root of a negative number is not defined");
    }
    sq_pushfloat(pVM, C_sqrtf(flVal));
    return 1;
}

// @decomp va=0x1410636b0 symbol=sq_clear status=cleaned name=sq_clear subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 sq_clear(SQVM* pVM)
{
    SQObject* pObj = &pVM->m_pStack[(u32)(pVM->m_nTop - 1)];
    switch (pObj->m_nType)
    {
    case 0xa000020U:
    {
        void* pTable = pObj->m_Val.pTable;
        SQTable_Clear(pTable);
        SQTable_Rehash(pTable, true);
        return 0;
    }
    case 0x8000040U:
    {
        u8* pArray = (u8*)pObj->m_Val.pArray;
        SQObjectVec_Resize_SQ(pArray + 0x40, 0, &g_SQNullObject);
        SQArray_ShrinkToFit(pArray);
        return 0;
    }
    default:
        return sq_throwerror(pVM, "clear only works on table and array");
    }
}
