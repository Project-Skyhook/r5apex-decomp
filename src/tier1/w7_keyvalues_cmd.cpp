// Source Engine Tier1: KeyValues conditional evaluation & CCommandLine argument management

#include "tier0/platform.h"
#include <cstring>

// ============================================================================
// Data Structures
// ============================================================================

struct IMemAlloc_KVW7
{
    virtual void v0() = 0;
    virtual void* Alloc(u64 nSize) = 0; // +0x08
};

struct CExpressionEvaluator_KVW7
{
    bool Evaluate(bool& bResult, const char* pExpression, void* pfnGetSymbol);
};

struct KeyValuesErrorStack_KVW7
{
    void ReportError(const char* pError);
};

struct CmdLineMutex_KVW7
{
    u8 m_pad[0x28];
};

struct CCommandLine_W7
{
    u8    m_pad00[0x28];
    s32   m_nParmCount;     // +0x28
    u32   m_pad2C;
    char* m_ppParms[256];   // +0x30
};

struct ExprNode_KVW7
{
    ExprNode_KVW7* m_pLeft;   // +0x00
    ExprNode_KVW7* m_pRight;  // +0x08
    s32            m_nPad10;  // +0x10
    char           m_cOp;     // +0x14
};

struct ExprEval_KVW7
{
    u8          m_pad00[0x08];
    char        m_CurToken;      // +0x08
    u8          m_pad09[0x07];
    const char* m_pExpression;   // +0x10
    s32         m_CurPos;        // +0x18
    u8          m_pad1C[0x8C];
    void      (*m_pfnError)(const char*); // +0xA8
};

// External globals & functions
extern CExpressionEvaluator_KVW7 g_ExpressionEvaluator_W7;
extern IMemAlloc_KVW7*           g_pMemAlloc_KVW7;
extern CmdLineMutex_KVW7         g_CmdLineCS_W7;

extern "C" {
    void* CreateGlobalMemAlloc_KVW7();
    void  Error_KVW7(const char* pFmt, ...);
    void  KVErrorStack_Report_W7(void* pSelf, const char* pMsg);
    bool  ExprEval_Evaluate_W7(void* pSelf, bool& bResult, const char* pExpr, void* pfnSym);
    bool  ExprEval_MakeTerm_W7(ExprEval_KVW7* pSelf, ExprNode_KVW7** ppNode);
    char* StrBuf_Format_W7(char* pBuf, const char* pFmt, ...);

    void __declspec(dllimport) __stdcall EnterCriticalSection(void* lpCS);
    void __declspec(dllimport) __stdcall LeaveCriticalSection(void* lpCS);
}

static inline IMemAlloc_KVW7* GetMemAlloc_KVW7()
{
    if (!g_pMemAlloc_KVW7)
        g_pMemAlloc_KVW7 = (IMemAlloc_KVW7*)CreateGlobalMemAlloc_KVW7();
    return g_pMemAlloc_KVW7;
}

extern "C" {

// @decomp va=0x14045de70 symbol=CCommandLine_AddArgument status=matched name=CCommandLine::AddArgument subsys=engine_core
void CCommandLine_AddArgument(CCommandLine_W7* pThis, const char* pFirst, const char* pLast)
{
    EnterCriticalSection(&g_CmdLineCS_W7);
    if (pLast != pFirst)
    {
        if (pThis->m_nParmCount >= 256)
        {
            Error_KVW7("CCommandLine::AddArgument: exceeded %d parameters", 256);
        }
        u64 nLen = (u64)(pLast - pFirst) + 1;
        pThis->m_ppParms[pThis->m_nParmCount] = (char*)GetMemAlloc_KVW7()->Alloc(nLen);
        std::memcpy(pThis->m_ppParms[pThis->m_nParmCount], pFirst, nLen - 1);
        pThis->m_ppParms[pThis->m_nParmCount][nLen - 1] = '\0';
        ++pThis->m_nParmCount;
    }
    LeaveCriticalSection(&g_CmdLineCS_W7);
}

} // extern "C"
