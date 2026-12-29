// Source Engine Tier1: CCommandLine::AddArgument implementation

#include "tier0/platform.h"
#include <cstring>

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(u64 nSize) = 0; // +0x08
};

struct CmdLineMutex
{
    u8 m_pad[0x28];
};

struct CCommandLine
{
    u8    m_pad00[0x28];
    s32   m_nParmCount;   // +0x28
    u32   m_pad2C;
    char* m_ppParms[256]; // +0x30
};

extern IMemAlloc*   g_pMemAlloc;
extern CmdLineMutex g_CmdLineCS;

extern "C" {
    void* CreateGlobalMemAlloc();
    void  Error(const char* pFmt, ...);
    void __declspec(dllimport) __stdcall EnterCriticalSection(void* lpCS);
    void __declspec(dllimport) __stdcall LeaveCriticalSection(void* lpCS);
}

static inline IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = (IMemAlloc*)CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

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
