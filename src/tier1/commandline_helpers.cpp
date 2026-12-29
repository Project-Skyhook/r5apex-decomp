// Source Tier1: CCommandLine buffer stack pop and argument insertion helpers.

#include "tier0/platform.h"
#include <cstring>

struct CmdLineCriticalSection
{
    void* DebugInfo;
    s32   LockCount;
    s32   RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    u64   SpinCount;
};

extern "C" void __declspec(dllimport) __stdcall EnterCriticalSection(CmdLineCriticalSection* lpCriticalSection);
extern "C" void __declspec(dllimport) __stdcall LeaveCriticalSection(CmdLineCriticalSection* lpCriticalSection);

struct IMemAlloc
{
    virtual void* Alloc_v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_v2() = 0;
    virtual void* Realloc_v3() = 0;
    virtual void  Free_v4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern CmdLineCriticalSection g_CmdLineCS;

extern "C" void CCommandLine_ParseCommandLine(void* pThis);

static __forceinline IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

class CCommandLine
{
public:
    virtual void        v0();
    virtual void        v1();
    virtual void        PopBuffer();
    virtual void        v3();
    virtual const char* CheckParm(const char* psz, const char** ppszValue);
    virtual void        v5();
    virtual void        v6();
    virtual float       ParmValue(const char* psz, float flDefaultVal);
    virtual s32         ParmValue(const char* psz, s32 nDefaultVal);
    virtual const char* ParmValue(const char* psz, const char* pDefaultVal);
    virtual void        v10();
    virtual s32         FindParm(const char* psz);
    virtual void        v12();
    virtual void        v13();
    virtual void        v14();
    virtual void*       ScalarDeletingDtor(u32 flags);

    char* m_pszCmdLine;     // +0x08
    char* m_pszBufStack[2]; // +0x10
    s32   m_nBufDepth;      // +0x20
    s32   m_pad24;
    s32   m_nParmCount;     // +0x28
    s32   m_pad2C;
    char* m_ppParms[256];   // +0x30
};

extern "C" {

// Frees the active command line string, restores the previous buffer from the stack
// (if any), and re-parses command-line parameters under the command-line critical section.
// @decomp va=0x14045d7c0 symbol=CCommandLine_PopBuffer status=cleaned name=CCommandLine::PopBuffer subsys=engine_core
void CCommandLine_PopBuffer(CCommandLine* pThis)
{
    EnterCriticalSection(&g_CmdLineCS);
    char* pOld = pThis->m_pszCmdLine;
    if (pOld)
        GetMemAlloc()->Free(pOld);
    if (pThis->m_nBufDepth == 0)
    {
        pThis->m_pszCmdLine = nullptr;
    }
    else
    {
        pThis->m_pszCmdLine = pThis->m_pszBufStack[--pThis->m_nBufDepth];
    }
    CCommandLine_ParseCommandLine(pThis);
    LeaveCriticalSection(&g_CmdLineCS);
}

} // extern "C"

extern "C" void Error(const char* pFmt, ...);

extern "C" {

// Copies the argument slice [pFirst, pLast) into a newly allocated null-terminated
// string and appends it to CCommandLine::m_ppParms (max 256) under the critical section.
// @decomp va=0x14045de70 symbol=CCommandLine_AddArgument status=cleaned name=CCommandLine::AddArgument subsys=engine_core
void CCommandLine_AddArgument(CCommandLine* pThis, const char* pFirst, const char* pLast)
{
    EnterCriticalSection(&g_CmdLineCS);
    if (pLast != pFirst)
    {
        if (pThis->m_nParmCount >= 256)
        {
            Error("CCommandLine::AddArgument: exceeded %d parameters", 256);
        }
        u64 nLen = (u64)(pLast - pFirst) + 1;
        pThis->m_ppParms[pThis->m_nParmCount] = (char*)GetMemAlloc()->Alloc(nLen);
        std::memcpy(pThis->m_ppParms[pThis->m_nParmCount], pFirst, nLen - 1);
        pThis->m_ppParms[pThis->m_nParmCount][nLen - 1] = '\0';
        ++pThis->m_nParmCount;
    }
    LeaveCriticalSection(&g_CmdLineCS);
}

} // extern "C"
