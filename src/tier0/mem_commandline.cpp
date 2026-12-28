// Source Engine Tier0: CStdMemAlloc, CCommandLine & ICpuTopology

#include "tier0/platform.h"

// ============================================================================
// Interfaces & Data Structures
// ============================================================================

struct IMemAlloc
{
    virtual void  Slot00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
    virtual void  Slot02() = 0;
    virtual void  Slot03() = 0;
    virtual void  Slot04() = 0;
    virtual void  Free(void* pMem) = 0;    // +0x28
};

struct IStdMemAllocVtable
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void DumpStats() = 0; // +0x68
};

struct SBHPoolHeader_t;

struct SBHPoolEntry_t
{
    SBHPoolHeader_t* m_pPool;
    u8               m_pad08[0x38];
};

struct SBHHeap1_t
{
    u8             m_pad00[0x50];
    SBHPoolEntry_t m_Entries[0x3BFF];
    u8             m_padF0010[0x38];
    u8*            m_pBase; // +0xF0048
};

struct SBHHeap2_t
{
    u8             m_pad00[0x50];
    SBHPoolEntry_t m_Entries[0x1FF];
    u8             m_pad8010[0x38];
    u8*            m_pBase; // +0x8048
};

struct CStdMemAlloc
{
    void**      m_vtable;            // +0x0000
    u64         m_pad08;             // +0x0008
    u8          m_Heap1[0x10C0];     // +0x0010
    SBHHeap1_t* m_pHeap1Info;        // +0x10D0
    u64         m_pad10D8;           // +0x10D8
    u8          m_Heap2[0x10C0];     // +0x10E0
    SBHHeap2_t* m_pHeap2Info;        // +0x21A0
    u8          m_pad21A8[0x18];     // +0x21A8
    u8          m_CompactLock[0x28]; // +0x21C0
    bool        m_bInCompact;        // +0x21E8
};

struct ICommandLine
{
    virtual void CreateCmdLine(int argc, char** argv) = 0; // +0x00
    virtual void CreateCmdLineStr(const char* psz) = 0;    // +0x08
};

struct CCommandLine
{
    void** m_vtable;       // +0x00
    char*  m_pszCmdLine;   // +0x08
    u8     m_pad10[0x18];  // +0x10
    int    m_nParmCount;   // +0x28
    u32    m_pad2C;        // +0x2C
    char*  m_ppParms[256]; // +0x30
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern void*      g_pCRTAllocFailedHandler;
extern void*      g_ICpuTopologyVtable;
extern u8         g_CommandLineLock[0x28];
extern IMemAlloc* g_pGlobalMemAlloc;

extern void       SizedDelete(void* ptr, size_t size);
extern IMemAlloc* CreateGlobalMemAlloc();
extern void       AllocFailedCallback(size_t nSize, const char* pszReason);
extern void       SBH1_Compact(void* pHeap, bool bForce);
extern void       SBH2_Compact(void* pHeap, bool bForce);
extern void       SBH1_Free(void* pPool, void* pMem);
extern void       SBH2_Free(void* pPool, void* pMem);
extern void       CRT_Free(void* pMem);
extern char*      Engine_strdup(const char* s);
extern void       Engine_strncat(char* dst, const char* src, size_t maxLen);

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) int  __stdcall TryEnterCriticalSection(void* lpCS);
}

// ============================================================================
// ICpuTopology & CStdMemAlloc
// ============================================================================

// @decomp va=0x140463cb0 symbol=ICpuTopology_VectorDtor status=cleaned name=ICpuTopology::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* ICpuTopology_VectorDtor(void** self, u32 flags)
{
    *self = &g_ICpuTopologyVtable;
    if (flags & 1)
    {
        SizedDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1404623d0 symbol=CStdMemAlloc_DumpStatsReturn status=cleaned name=CStdMemAlloc::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE int CStdMemAlloc_DumpStatsReturn(CStdMemAlloc* self)
{
    ((IStdMemAllocVtable*)self)->DumpStats();
    return -2;
}

// @decomp va=0x140461580 symbol=CStdMemAlloc_SetCRTAllocFailed status=cleaned name=CStdMemAlloc::vfunc_33 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_SetCRTAllocFailed(CStdMemAlloc* /*self*/, size_t nSize)
{
    if (!g_pCRTAllocFailedHandler)
    {
        AllocFailedCallback(nSize, "via CStdMemAlloc::SetCRTAllocFailed");
    }
}

// @decomp va=0x1404628a0 symbol=CStdMemAlloc_CompactHeap status=cleaned name=CStdMemAlloc::vfunc_32 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_CompactHeap(CStdMemAlloc* self)
{
    if (TryEnterCriticalSection(self->m_CompactLock))
    {
        if (!self->m_bInCompact)
        {
            self->m_bInCompact = true;
            SBH2_Compact(self->m_Heap2, true);
            SBH1_Compact(self->m_Heap1, true);
            self->m_bInCompact = false;
        }
        LeaveCriticalSection(self->m_CompactLock);
    }
}

// @decomp va=0x140462040 symbol=CStdMemAlloc_Free status=cleaned name=CStdMemAlloc::vfunc_5 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_Free(CStdMemAlloc* self, u8* pMem)
{
    if (!pMem)
        return;

    SBHHeap1_t* pH1 = self->m_pHeap1Info;
    u8* pBase1 = pH1->m_pBase;
    if (pMem >= pBase1 && (s64)(pMem - pBase1) < 0xF000000)
    {
        u64 idx = (u64)(pMem - pBase1) >> 14;
        if (idx < 0x3C00)
        {
            SBHPoolHeader_t* pPool = pH1->m_Entries[idx].m_pPool;
            if (pPool)
                SBH1_Free(pPool, pMem);
        }
        return;
    }

    SBHHeap2_t* pH2 = self->m_pHeap2Info;
    u8* pBase2 = pH2->m_pBase;
    if (pMem >= pBase2 && (s64)(pMem - pBase2) < 0x2000000)
    {
        u64 idx = (u64)(pMem - pBase2) >> 16;
        if (idx < 0x200)
        {
            SBHPoolHeader_t* pPool = pH2->m_Entries[idx].m_pPool;
            if (pPool)
                SBH2_Free(pPool, pMem);
        }
        return;
    }

    CRT_Free(pMem);
}

// ============================================================================
// CCommandLine
// ============================================================================

// @decomp va=0x14045d3c0 symbol=CCommandLine_CreateCmdLineArgv status=cleaned name=CCommandLine::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CCommandLine_CreateCmdLineArgv(CCommandLine* self, int argc, char** argv)
{
    EnterCriticalSection(g_CommandLineLock);
    char szFull[2048];
    szFull[0] = '\0';
    szFull[2047] = '\0';
    for (int i = 0; i < argc; ++i)
    {
        Engine_strncat(szFull, "\"", 2047);
        Engine_strncat(szFull, argv[i], 2047);
        Engine_strncat(szFull, "\"", 2047);
        Engine_strncat(szFull, " ", 2047);
    }
    ((ICommandLine*)self)->CreateCmdLineStr(szFull);
    LeaveCriticalSection(g_CommandLineLock);
}

// @decomp va=0x14045e200 symbol=CCommandLine_GetParm status=cleaned name=CCommandLine::vfunc_12 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CCommandLine_GetParm(CCommandLine* self, int nIndex)
{
    EnterCriticalSection(g_CommandLineLock);
    const char* psz = (nIndex >= 0 && nIndex < self->m_nParmCount) ? self->m_ppParms[nIndex] : "";
    LeaveCriticalSection(g_CommandLineLock);
    return psz;
}

// @decomp va=0x14045e250 symbol=CCommandLine_SetParm status=cleaned name=CCommandLine::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void CCommandLine_SetParm(CCommandLine* self, int nIndex, const char* pNewParm)
{
    EnterCriticalSection(g_CommandLineLock);
    if (pNewParm && nIndex >= 0 && nIndex < self->m_nParmCount)
    {
        char* pOld = self->m_ppParms[nIndex];
        if (pOld)
        {
            IMemAlloc* pAlloc = g_pGlobalMemAlloc;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc();
                g_pGlobalMemAlloc = pAlloc;
            }
            pAlloc->Free(pOld);
        }
        self->m_ppParms[nIndex] = Engine_strdup(pNewParm);
    }
    LeaveCriticalSection(g_CommandLineLock);
}
