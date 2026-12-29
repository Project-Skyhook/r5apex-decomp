// Source Engine: Tier0/Tier1 ConVar, TSListTests, Job Threading, StudioRender, and FileSystem helpers

#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// ============================================================================
// OS & CRT External Declarations
// ============================================================================

struct RTL_CRITICAL_SECTION_OPAQUE
{
    u8 data[40];
};

extern "C" {
__declspec(dllimport) void  __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION_OPAQUE* cs);
__declspec(dllimport) void  __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION_OPAQUE* cs);
__declspec(dllimport) void* __stdcall InterlockedPushEntrySList(void* pList, void* pEntry);
__declspec(dllimport) void  __stdcall Sleep(u32 dwMilliseconds);
__declspec(dllimport) u32   __stdcall timeBeginPeriod(u32 uPeriod);

int  V_snprintf(char* dest, size_t destLen, const char* fmt, ...);
char* Strncpy_1411BD6D0(char* dst, const char* src, size_t maxLen);
}

// ============================================================================
// ConVar & ConCommandBase
// ============================================================================

struct IConVarMgr
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void S20()=0; virtual void S21()=0; virtual void S22()=0;
    virtual bool IsInCallback() = 0;                                // +0x118
    virtual void QueueFloatSet(void* pVar, float flVal) = 0;        // +0x120
    virtual void QueueIntSet(void* pVar, int nVal) = 0;             // +0x128
};

struct IConVarVtbl
{
    virtual void S00()=0;
    virtual void S01()=0;
    virtual bool IsFlagSet(int flag) = 0;                           // +0x10
    virtual void S03()=0; virtual void S04()=0; virtual void S05()=0; virtual void S06()=0;
    virtual void S07()=0; virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual void S0B()=0; virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0;
    virtual void S0F()=0; virtual void S10()=0; virtual void S11()=0; virtual void S12()=0;
    virtual bool ClampValue(float& flVal) = 0;                      // +0x98
    virtual void ChangeStringValue(const char* str, float flOld) = 0; // +0xA0
};

struct ConCommandBase
{
    void**          m_vtable;          // +0x00
    ConCommandBase* m_pNext;           // +0x08
    u8              m_bRegistered;     // +0x10
    u8              pad_11[7];
    const char*     m_pszName;         // +0x18
    const char*     m_pszHelpString;   // +0x20
    const char*     m_pszUsageString;  // +0x28
    char*           m_pszOverride;     // +0x30
    int             m_nFlags;          // +0x38
    u32             pad_3C;

    FORCEINLINE IConVarVtbl* AsIface() { return reinterpret_cast<IConVarVtbl*>(this); }
};

struct ConVarData : ConCommandBase
{
    u8    pad_40[0x28];
    float m_fValue;   // +0x68
    int   m_nValue;   // +0x6C
    u8    m_bHasMin;  // +0x70
    u8    pad_71[3];
    float m_fMinVal;  // +0x74
    u8    m_bHasMax;  // +0x78
    u8    pad_79[3];
    float m_fMaxVal;  // +0x7C
};

extern IConVarMgr* g_pCVarMgr;

#pragma float_control(precise, on, push)
// @decomp va=0x140470300 symbol=CEmptyConVar_vfunc_19 status=cleaned name=CEmptyConVar::vfunc_19 subsys=engine_core
extern "C" bool CEmptyConVar_vfunc_19(ConVarData* self, float* pVal)
{
    if (self->m_bHasMin && *pVal < self->m_fMinVal)
    {
        *pVal = self->m_fMinVal;
        return true;
    }
    if (self->m_bHasMax && *pVal > self->m_fMaxVal)
    {
        *pVal = self->m_fMaxVal;
        return true;
    }
    return false;
}

// @decomp va=0x140470340 symbol=CEmptyConVar_vfunc_15 status=cleaned name=CEmptyConVar::vfunc_15 subsys=engine_core
extern "C" void CEmptyConVar_vfunc_15(ConVarData* self, float flValue)
{
    if (flValue == self->m_fValue)
        return;

    if (self->AsIface()->IsFlagSet(0xB00000) && g_pCVarMgr && !g_pCVarMgr->IsInCallback())
    {
        g_pCVarMgr->QueueFloatSet(self, flValue);
        return;
    }

    self->AsIface()->ClampValue(flValue);
    float flOld = self->m_fValue;
    self->m_fValue = flValue;
    self->m_nValue = static_cast<int>(flValue);

    if (!(self->m_nFlags & 0x1000))
    {
        char szTemp[32];
        V_snprintf(szTemp, sizeof(szTemp), "%f", static_cast<double>(flValue));
        self->AsIface()->ChangeStringValue(szTemp, flOld);
    }
}
#pragma float_control(pop)

// @decomp va=0x140470420 symbol=CEmptyConVar_vfunc_16 status=cleaned name=CEmptyConVar::vfunc_16 subsys=engine_core
extern "C" void CEmptyConVar_vfunc_16(ConVarData* self, int nValue)
{
    if (nValue == self->m_nValue)
        return;

    if (self->AsIface()->IsFlagSet(0xB00000) && g_pCVarMgr && !g_pCVarMgr->IsInCallback())
    {
        g_pCVarMgr->QueueIntSet(self, nValue);
        return;
    }

    float flValue = static_cast<float>(nValue);
    if (self->AsIface()->ClampValue(flValue))
    {
        nValue = static_cast<int>(flValue);
    }

    float flOld = self->m_fValue;
    self->m_fValue = flValue;
    self->m_nValue = nValue;

    if (!(self->m_nFlags & 0x1000))
    {
        char szTemp[32];
        V_snprintf(szTemp, sizeof(szTemp), "%d", nValue);
        self->AsIface()->ChangeStringValue(szTemp, flOld);
    }
}

// ============================================================================
// TSListTests & Job Threading
// ============================================================================

struct TSQueueNode
{
    TSQueueNode* m_pNext; // +0x00
    int          m_nVal;  // +0x08
};

struct ITSQueueTestVtbl
{
    virtual void S00()=0;
    virtual bool Pop(int* pOut) = 0;   // +0x08
    virtual bool Validate() = 0;       // +0x10
    virtual void OnFail() = 0;         // +0x18
};

extern u8                          g_bTSUseMutex;
extern volatile u8                 g_bTSStartFlag;
extern u8                          g_bTSTimePeriodSet;
extern RTL_CRITICAL_SECTION_OPAQUE g_TSQueueMutex;
extern u8                          g_TSFreeSList[];
extern volatile long               g_nTSPopCount;
extern volatile long               g_nTSActiveWorkers;
extern volatile long               g_nTSActivePoppers;
extern int                         g_nTSExpectedWorkers;
extern volatile int                g_nTSRemainingItems;
extern ITSQueueTestVtbl*           g_pTSTestOps;

extern "C" {
TSQueueNode* TSQueue_PopInternal();
void         TSListTests_PushWorkerLoop();
}

// @decomp va=0x140466f70 symbol=TSListTests_CQueueOps_vfunc_1 status=cleaned name=TSListTests::CQueueOps::vfunc_1 subsys=engine_core
extern "C" bool TSListTests_CQueueOps_vfunc_1(void* self, int* pOut)
{
    if (g_bTSUseMutex)
    {
        EnterCriticalSection(&g_TSQueueMutex);
    }

    TSQueueNode* pNode = TSQueue_PopInternal();
    if (pNode)
    {
        *pOut = pNode->m_nVal;
        InterlockedPushEntrySList(g_TSFreeSList, pNode);
        if (g_bTSUseMutex)
        {
            LeaveCriticalSection(&g_TSQueueMutex);
        }
        _InterlockedIncrement(&g_nTSPopCount);
        return true;
    }

    if (g_bTSUseMutex)
    {
        LeaveCriticalSection(&g_TSQueueMutex);
    }
    return false;
}

static FORCEINLINE void ThreadSleepHelper(u32 ms)
{
    if (!g_bTSTimePeriodSet)
    {
        g_bTSTimePeriodSet = 1;
        timeBeginPeriod(1);
    }
    Sleep(ms);
}

// @decomp va=0x1404671c0 symbol=TSListTests_PopThreadFunc status=cleaned name=TSListTests::PopThreadFunc subsys=engine_core
extern "C" u32 TSListTests_PopThreadFunc(void* pParam)
{
    _InterlockedIncrement(&g_nTSActivePoppers);
    _InterlockedIncrement(&g_nTSActiveWorkers);
    while (!g_bTSStartFlag)
    {
        ThreadSleepHelper(1);
    }

    int item;
    for (;;)
    {
        if (!g_pTSTestOps->Pop(&item))
        {
            _mm_pause();
            ThreadSleepHelper(0);
            if (!g_nTSRemainingItems)
                break;
        }
    }

    while (g_pTSTestOps->Pop(&item))
    {
        _mm_pause();
        ThreadSleepHelper(0);
    }

    _InterlockedDecrement(&g_nTSActiveWorkers);
    _InterlockedDecrement(&g_nTSActivePoppers);
    return 0;
}

// @decomp va=0x140467380 symbol=TSListTests_WaitAllThreads status=cleaned name=TSListTests::WaitAllThreads subsys=engine_core
extern "C" void TSListTests_WaitAllThreads()
{
    while (g_nTSActiveWorkers < g_nTSExpectedWorkers)
    {
        ThreadSleepHelper(0);
    }
    g_bTSStartFlag = 1;
    while (g_nTSActiveWorkers > 0)
    {
        ThreadSleepHelper(0);
    }
}

// @decomp va=0x140467520 symbol=TSListTests_PushThreadFunc status=cleaned name=TSListTests::PushThreadFunc subsys=engine_core
extern "C" u32 TSListTests_PushThreadFunc(void* pParam)
{
    _InterlockedIncrement(&g_nTSActiveWorkers);
    while (!g_bTSStartFlag)
    {
        ThreadSleepHelper(0);
    }
    TSListTests_PushWorkerLoop();
    _InterlockedDecrement(&g_nTSActiveWorkers);
    return 0;
}

struct JTThreadMaskEntry
{
    u64 m_nHelpMask;   // +0x00
    u64 m_nSleepMask;  // +0x08
    u8  pad_10[0x30];
};
static_assert(sizeof(JTThreadMaskEntry) == 0x40, "JTThreadMaskEntry size");

extern u32               g_nJTThreadCount;
extern JTThreadMaskEntry g_JTThreadMasks[];

// @decomp va=0x14045cd70 symbol=JT_SetJobTypeAffinity status=cleaned name=JT_SetJobTypeAffinity subsys=engine_core
extern "C" DECOMP_NOINLINE void JT_SetJobTypeAffinity(u8 jobType, u32 helpThreadMask, u32 sleepThreadMask)
{
    s64 bit = 1LL << jobType;
    u64 i = 0;
    if (g_nJTThreadCount > 0)
    {
        do
        {
            u32 tbit = 1U << i;
            if (helpThreadMask & tbit)
                _InterlockedOr64(reinterpret_cast<volatile s64*>(&g_JTThreadMasks[i].m_nHelpMask), bit);
            else
                _InterlockedAnd64(reinterpret_cast<volatile s64*>(&g_JTThreadMasks[i].m_nHelpMask), ~bit);

            if (sleepThreadMask & tbit)
                _InterlockedOr64(reinterpret_cast<volatile s64*>(&g_JTThreadMasks[i].m_nSleepMask), bit);
            else
                _InterlockedAnd64(reinterpret_cast<volatile s64*>(&g_JTThreadMasks[i].m_nSleepMask), ~bit);

            ++i;
        } while (i < g_nJTThreadCount);
    }
}

// ============================================================================
// CommandLine, KeyValuesSystem, StudioRender & FileSystem Helpers
// ============================================================================

struct ICommandLineVtbl
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual const char* CheckParm(const char* psz, const char** ppszValue) = 0; // +0x20
};

struct CommandLineObj
{
    void** m_vtable;
    FORCEINLINE ICommandLineVtbl* AsIface() { return reinterpret_cast<ICommandLineVtbl*>(this); }
};

struct IKeyValuesSystemTier
{
    virtual void S00()=0;
    virtual void* AllocKeyValuesMemory(size_t size) = 0; // +0x08
};

struct KeyValuesSystemTierObj
{
    void** m_vtable;
    FORCEINLINE IKeyValuesSystemTier* AsIface() { return reinterpret_cast<IKeyValuesSystemTier*>(this); }
};

struct CStudioRenderStackData
{
    u8  pad_00[0x140];
    int m_nFlags[3];   // +0x140
    int m_nStackIdx;   // +0x14C
};

extern u8                     g_bCommandLineInit;
extern CommandLineObj         g_CommandLine;
extern KeyValuesSystemTierObj g_KeyValuesSystemTier;
extern char                   g_szGameInfoFilename[260];

// @decomp va=0x140477e70 symbol=KeyValues_AllocMemory status=cleaned name=KeyValues::AllocMemory subsys=engine_core
extern "C" void* KeyValues_AllocMemory(size_t size)
{
    return g_KeyValuesSystemTier.AsIface()->AllocKeyValuesMemory(size);
}

// @decomp va=0x140457a40 symbol=CStudioRenderContext_vfunc_30 status=cleaned name=CStudioRenderContext::vfunc_30 subsys=engine_core
extern "C" int CStudioRenderContext_vfunc_30(const CStudioRenderStackData* self)
{
    int idx = self->m_nStackIdx;
    if (idx >= 0)
        return self->m_nFlags[idx];
    return 0;
}

// @decomp va=0x140448f50 symbol=FileSystem_InitGameInfoFilename status=cleaned name=FileSystem_InitGameInfoFilename subsys=engine_core
extern "C" void FileSystem_InitGameInfoFilename()
{
    const char* pszGameInfo = nullptr;
    if (g_bCommandLineInit && (g_CommandLine.AsIface()->CheckParm("-gameinfo", &pszGameInfo), pszGameInfo != nullptr))
    {
        V_snprintf(g_szGameInfoFilename, 260, "GameInfo_%s.%s", pszGameInfo, "txt");
    }
    else
    {
        Strncpy_1411BD6D0(g_szGameInfoFilename, "GameInfo.txt", 260);
        g_szGameInfoFilename[259] = '\0';
    }
}
