// Source Tier1: CCommandLine implementation

#include "tier0/platform.h"

struct CRITICAL_SECTION_W7
{
    void* DebugInfo;
    s32   LockCount;
    s32   RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    u64   SpinCount;
};

extern "C" void __declspec(dllimport) __stdcall EnterCriticalSection(CRITICAL_SECTION_W7* lpCriticalSection);
extern "C" void __declspec(dllimport) __stdcall LeaveCriticalSection(CRITICAL_SECTION_W7* lpCriticalSection);

struct IMemAlloc_W7
{
    virtual void* Alloc_v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_v2() = 0;
    virtual void* Realloc_v3() = 0;
    virtual void  Free_v4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern IMemAlloc_W7* g_pMemAlloc_W7;
extern "C" IMemAlloc_W7* CreateGlobalMemAlloc_W7();
extern CRITICAL_SECTION_W7 g_CmdLineCS_W7;

extern "C" {
    void   CCommandLine_ParseCommandLine_W7(void* pThis);
    void   CCommandLine_CleanUpParms_W7(void* pThis);
    s32    C_atoi_W7(const char* str);
    double C_atof_W7(const char* str);
    void   operator_delete_W7(void* pMem, size_t sz);
}

static __forceinline IMemAlloc_W7* GetMemAlloc_W7()
{
    if (!g_pMemAlloc_W7)
        g_pMemAlloc_W7 = CreateGlobalMemAlloc_W7();
    return g_pMemAlloc_W7;
}

class CCommandLine_W7
{
public:
    virtual void        v0();
    virtual void        v1();
    virtual void        RemoveParmOrPop();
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

static __forceinline s32 V_stricmp_inline(const char* s1, const char* s2)
{
    for (;;)
    {
        s32 c1 = (u8)*s1;
        s32 c2 = (u8)*s2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = ((u32)(c1 - 'A') <= 25) ? (c1 + 32) : c1;
            s32 l2 = ((u32)(c2 - 'A') <= 25) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        c1 = (u8)s1[1];
        c2 = (u8)s2[1];
        s1 += 2;
        s2 += 2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = ((u32)(c1 - 'A') <= 25) ? (c1 + 32) : c1;
            s32 l2 = ((u32)(c2 - 'A') <= 25) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
    }
}

extern "C" {

// @decomp va=0x14045d7c0 symbol=CCommandLine_PopBuffer status=matched name=CCommandLine::vfunc_2 subsys=engine_core
void CCommandLine_PopBuffer(CCommandLine_W7* pThis)
{
    EnterCriticalSection(&g_CmdLineCS_W7);
    char* pOld = pThis->m_pszCmdLine;
    if (pOld)
        GetMemAlloc_W7()->Free(pOld);
    if (pThis->m_nBufDepth == 0)
    {
        pThis->m_pszCmdLine = nullptr;
    }
    else
    {
        pThis->m_pszCmdLine = pThis->m_pszBufStack[--pThis->m_nBufDepth];
    }
    CCommandLine_ParseCommandLine_W7(pThis);
    LeaveCriticalSection(&g_CmdLineCS_W7);
}

} // extern "C"
