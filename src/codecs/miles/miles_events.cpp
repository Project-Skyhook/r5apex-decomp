#include <intrin.h>
// Scripted Audio / VScript VM & Compiler Helpers
// Source Engine codecs/miles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <csetjmp>

struct SQObjectAudio
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
    } m_Val;                     // +0x08
};
static_assert(sizeof(SQObjectAudio) == 0x10, "SQObjectAudio size mismatch");

struct SQSharedStateAudio
{
    u8 _pad00[0x4378];
    u8 m_bParseError;            // +0x4378
    u8 _pad4379[0xB7];
    s32 m_nAllocType;            // +0x4430
};

struct SQVMAudio
{
    u8 _pad00[0x54];
    s32 m_nStackBaseIdx;         // +0x54
    SQObjectAudio* m_pStackBase; // +0x58
    SQSharedStateAudio* m_pShared; // +0x60
    u8 _pad68[0x10];
    s32 m_nTop;                  // +0x78
};

struct SQExpNodeAudio
{
    u8 _pad00[0x10];
    void* m_pType;               // +0x10
};

struct SQCompilerAudio
{
    u32 _pad00;
    s32 m_nToken;                // +0x04
    u8 _pad08[0x18];
    u8 m_Lexer[0x28];            // +0x20
    const char* m_pszTokenStr;   // +0x48
    s32 m_nTokenInt;             // +0x50
    f32 m_flTokenFloat;          // +0x54
    u8 _pad58[0x16C];
    s32 m_nFlag1C4;              // +0x1C4
    s32 m_nFlag1C8;              // +0x1C8
    s32 m_nField1CC;             // +0x1CC
    u8 _pad1D0[0xB0];
    jmp_buf m_ErrorJmp;          // +0x280
    u8 _pad380[0x04];
    s32 m_nField384;             // +0x384
    u8 _pad388[0x05];
    u8 m_bField38D;              // +0x38D
    u8 _pad38E[0x02];
    SQVMAudio* m_pVM;            // +0x390
};
static_assert(offsetof(SQCompilerAudio, m_nFlag1C4) == 0x1C4, "m_nFlag1C4 offset mismatch");
static_assert(offsetof(SQCompilerAudio, m_ErrorJmp) == 0x280, "m_ErrorJmp offset mismatch");
static_assert(offsetof(SQCompilerAudio, m_pVM) == 0x390, "m_pVM offset mismatch");

struct SQActiveThreadAudio
{
    SQVMAudio* m_pVM;            // +0x00
};

struct SQThreadContextAudio
{
    SQActiveThreadAudio* m_pCurrent; // +0x00
};

extern "C" {
extern SQThreadContextAudio* g_apSQThreadContexts[];

bool SQCompiler_TypesCompatible(SQCompilerAudio* self, SQSharedStateAudio* pSS, void* pDeclared, SQExpNodeAudio* pExpr);
const char* SQCompiler_UnknownTypeExplanation(SQCompilerAudio* self, SQExpNodeAudio* pExpr);
const char* SQType_ToString(void* pType);
__declspec(noreturn) void SQCompiler_Error(SQCompilerAudio* self, const char* pszFmt, ...);
s64 SQ_SnprintfAudio(char* pBuf, s64 nSize, const char* pszFmt, ...);
const char* SQLexer_TokenToString(void* pLexer, s32 nTok);
s32 C_isalphaAudio(s32 ch);
s32 SQ_ThrowScriptErrorAudio(SQVMAudio* v, const char* pszFmt, ...);
const char* SQ_TypeToStringAudio(u32 nType);
void SQThread_SetWaitTime(SQThreadContextAudio* pCtx, SQActiveThreadAudio* pThread, f32 flTime);
s32 SQThread_Suspend(SQVMAudio* v, SQActiveThreadAudio* pThread, s32 nMode);
s32 SQLexer_LexAudio(void* pLexer);
void* SQCompiler_ParseType_rAudio(SQCompilerAudio* self, void** ppBuf, s32* pCap, u8 bA, u8 bB, u8 bC, u8 bD);
void* SQTypeTable_InternAudio(SQSharedStateAudio* pShared, void* pType);
}

// @decomp va=0x14106b330 symbol=SQCompiler_CheckTypeMatch status=cleaned name=SQCompiler::CheckTypeMatch subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_CheckTypeMatch(SQCompilerAudio* self, SQExpNodeAudio* pExpr, void* pDeclaredType)
{
    if (!SQCompiler_TypesCompatible(self, self->m_pVM->m_pShared, pDeclaredType, pExpr))
    {
        const char* pszExplain = SQCompiler_UnknownTypeExplanation(self, pExpr);
        const char* pszDecl = SQType_ToString(pDeclaredType);
        SQCompiler_Error(self, "Given value of type \"%s\" doesn't match declared type of \"%s\"%s",
                         SQType_ToString(pExpr->m_pType), pszDecl, pszExplain);
    }
}

// @decomp va=0x141069040 symbol=SQCompiler_TokenIdToName status=cleaned name=SQCompiler::TokenIdToName subsys=audio_and_miles
extern "C" DECOMP_NOINLINE const char* SQCompiler_TokenIdToName(SQCompilerAudio* self, s32 nTok, char* pBuf)
{
    if (nTok < 0x100)
    {
        SQ_SnprintfAudio(pBuf, 0x80, "\"%c\"", nTok);
        return pBuf;
    }
    switch (nTok)
    {
    case 0x102:
        return "identifier";
    case 0x103:
        return "string literal";
    case 0x104:
        return "integer literal";
    case 0x105:
        return "float literal";
    case 0x177:
        return "asset literal";
    default:
    {
        const char* pszTok = SQLexer_TokenToString(self->m_Lexer, nTok);
        const char* pszFmt = (C_isalphaAudio(pszTok[0]) || pszTok[0] == '#') ? "keyword \"%s\"" : "\"%s\"";
        SQ_SnprintfAudio(pBuf, 0x80, pszFmt, pszTok);
        return pBuf;
    }
    }
}

// @decomp va=0x14104ce50 symbol=SQ_Wait status=cleaned name=SQ_Wait subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_Wait(SQVMAudio* v)
{
    if (v->m_nTop - v->m_nStackBaseIdx != 2)
        return SQ_ThrowScriptErrorAudio(v, "Wrong number of arguments to Wait( time )");
    SQObjectAudio* pArg = &v->m_pStackBase[1];
    u32 nType = pArg->m_nType;
    f32 flTime;
    if (nType & 0x04000000u)
    {
        if (nType == 0x5000002u)
            flTime = (f32)pArg->m_Val.nInt;
        else
            flTime = pArg->m_Val.flFloat;
    }
    else
    {
        SQ_ThrowScriptErrorAudio(v, "Wait( time ): expected float, found %s", SQ_TypeToStringAudio(nType));
    }
    SQThreadContextAudio* pCtx = g_apSQThreadContexts[v->m_pShared->m_nAllocType];
    SQActiveThreadAudio* pCur = pCtx->m_pCurrent;
    if (!pCur || pCur->m_pVM != v)
        return SQ_ThrowScriptErrorAudio(v, "Called Wait() from script that was not started with SpinOff()");
    SQThread_SetWaitTime(pCtx, pCur, flTime);
    return SQThread_Suspend(v, pCtx->m_pCurrent, 2);
}

// @decomp va=0x141069130 symbol=SQCompiler_CurrentTokenName status=cleaned name=SQCompiler::CurrentTokenName subsys=audio_and_miles
extern "C" DECOMP_NOINLINE const char* SQCompiler_CurrentTokenName(SQCompilerAudio* self, char* pBuf)
{
    s32 nTok = self->m_nToken;
    if (nTok < 0x100)
    {
        SQ_SnprintfAudio(pBuf, 0x80, "\"%c\"", nTok);
        return pBuf;
    }
    switch (nTok)
    {
    case 0x102:
        SQ_SnprintfAudio(pBuf, 0x80, "identifier \"%s\"", self->m_pszTokenStr);
        return pBuf;
    case 0x103:
    {
        const char* pszStr = self->m_pszTokenStr;
        s64 nLen = -1;
        const char* text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(pszStr))));
        do { ++nLen; } while (text[nLen]);
        const char* pszFmt = ((u64)nLen >= 0x14) ? "string \"%.16s...\"" : "string \"%s\"";
        SQ_SnprintfAudio(pBuf, 0x80, pszFmt, pszStr);
        return pBuf;
    }
    case 0x104:
        SQ_SnprintfAudio(pBuf, 0x80, "integer \"%d\"", self->m_nTokenInt);
        return pBuf;
    case 0x105:
        SQ_SnprintfAudio(pBuf, 0x80, "float \"%g\"", (f64)self->m_flTokenFloat);
        return pBuf;
    case 0x177:
        SQ_SnprintfAudio(pBuf, 0x80, "asset $\"%s\"", self->m_pszTokenStr);
        return pBuf;
    default:
    {
        const char* pszTok = SQLexer_TokenToString(self->m_Lexer, nTok);
        const char* pszFmt = (C_isalphaAudio(pszTok[0]) || pszTok[0] == '#') ? "keyword \"%s\"" : "\"%s\"";
        SQ_SnprintfAudio(pBuf, 0x80, pszFmt, pszTok);
        return pBuf;
    }
    }
}

// @decomp va=0x141069f70 symbol=SQCompiler_ParseTypeOnly status=cleaned name=SQCompiler::ParseTypeOnly subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQCompiler_ParseTypeOnly(SQCompilerAudio* self, void** ppOutType)
{
    self->m_nFlag1C4 = 1;
    self->m_nFlag1C8 = 0;
    self->m_nField1CC = 0;
    self->m_bField38D = 0;
    self->m_nField384 = 0;
    if (setjmp(self->m_ErrorJmp) == 0)
    {
        self->m_nToken = SQLexer_LexAudio(self->m_Lexer);
        u8 aBuf[0x400];
        void* pBuf = aBuf;
        s32 nCap = 0x40;
        void* pType = SQCompiler_ParseType_rAudio(self, &pBuf, &nCap, 1, 1, 0, 0);
        *ppOutType = SQTypeTable_InternAudio(self->m_pVM->m_pShared, pType);
        return true;
    }
    self->m_pVM->m_pShared->m_bParseError = 1;
    return false;
}
