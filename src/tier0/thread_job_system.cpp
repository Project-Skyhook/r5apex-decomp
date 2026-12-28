// Source Engine Tier0: Job Thread System, Memory Allocator Helpers,
// CPU Topology, Chunk Allocator, Platform Process & Thread Helpers

#include "tier0/platform.h"
#include <cstdarg>
#include <intrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct JTJob_t
{
    void*        m_pArg;          // +0x00
    void*        m_pfnJob;        // +0x08
    u8           m_nJobType;      // +0x10
    u8           m_bFlags;        // +0x11
    u16          m_nPad12;        // +0x12
    volatile s32 m_nRefCount;     // +0x14
    u32          m_hParent;       // +0x18
    u32          m_nState1C;      // +0x1C
    u64          m_nGenPacked;    // +0x20
    u64          m_nReserved28;   // +0x28
    u8           m_pad30[0x10];   // total 0x40
};

struct JTGlobalState_t
{
    u8      m_pad00[0x64C0];
    JTJob_t m_Jobs[4096];         // +0x64C0
};

struct SysLogProcInfo_t
{
    u64 m_ProcessorMask; // +0x00
    u32 m_Relationship;  // +0x08
    u8  m_pad0C[0x14];   // total 0x20
};

struct GlpiImpl_t
{
    void**            m_vtable;  // +0x00
    SysLogProcInfo_t* m_pBuffer; // +0x08
    u32               m_nCount;  // +0x10
};

struct ThreadEventObj_t
{
    u8    m_pad00[0x80];
    void* m_hEvent;      // +0x80
    u64   m_nState88;    // +0x88
};

struct ChunkBinNode_t
{
    ChunkBinNode_t* m_pNext;
    ChunkBinNode_t* m_pPrev;
};

struct ChunkAllocatorBins_t
{
    u8             m_pad00[0x48];
    ChunkBinNode_t m_Bins[33]; // +0x48..+0x257 (bins[i].pNext at +0x10, bins[i].pPrev at +0x18)
};

struct ChunkArena_t
{
    u8    m_pad00[0x10];
    u64   m_nSize;       // +0x10
    u8    m_pad18[0x10];
    void* m_pBase;       // +0x28
    u64   m_nMagic;      // +0x30
};

struct MemBinSlot_t
{
    u8  m_pad00[0x14];
    s32 m_nCount;        // +0x14
    u8  m_pad18[0x48];   // total 0x60
};

struct MemBinGroup_t
{
    u8           m_pad00[0x420];
    MemBinSlot_t m_Bins[34]; // +0x420..+0x10DF (m_nCount at +0x434..+0x1094)
};

struct JTQueueHeader_t
{
    u8  m_pad00[0x1C];
    u16 m_wHead;         // +0x1C
    u16 m_wTail;         // +0x1E
};

struct ThreadSlotObj_t
{
    u8    m_pad00[0x30];
    s32   m_nState30;    // +0x30
    s32   m_nState34;    // +0x34
    u8    m_pad38[0x48];
    void* m_hEvent;      // +0x80
    u64   m_nState88;    // +0x88
    u8    m_pad90[0x128]; // total 0x1B8 (440 bytes)
};

struct AlignedCS_t
{
    u8 m_data[0x40];
};

struct ChunkRegion_t
{
    u8  m_pad00[0x368];
    u32 m_nFlags368;     // +0x368
    u8  m_pad36C[0x34];
    u32 m_nFlag3A0;      // +0x3A0
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern JTGlobalState_t g_JTState;
extern void*           g_IMemAllocVtable;
extern void*           g_CpuidImplVtable;
extern u8              g_EbisuLangCS[0x28];
extern const char*     g_pszContentId;
extern char            g_szDefaultContentId[16];
extern void*           g_pVirtualSpanCallback;
extern u8              g_ExceptionLock[8];
extern void*           g_pPrevUnhandledExceptionFilter;
extern u8              g_TSListHead[16];
extern volatile u64    g_nJTGlobalQueueBits;
extern u64             g_nChunkArenaMagic;
extern ThreadSlotObj_t g_ThreadSlotArray[64];
extern AlignedCS_t     g_ThreadSlotLocks[64];
extern s32             g_nTempFmtIdx;
extern char            g_szTempFmtBuf[8][512];
extern u32             g_dwTlsRefSlot;
extern u64             g_nChunkPageGranularity;

extern void            SizedDelete(void* ptr, size_t size);
extern void*           CRT_acrt_iob_func(u32 idx);
extern s32             CRT_fflush(void* pStream);
extern const char*     EbisuSDK_GetLanguage();
extern const char*     CRT_getenv(const char* name);
extern void*           Sys_VirtualSpan_CreateInternal(void* pArg0, size_t nSize, u32 nType, void* pArg3, bool bZero);
extern s32             Engine_sprintf(char* dst, const char* fmt, ...);
extern void            Sys_VirtualSpan_OnFail(size_t nSize, const char* pszMsg);
extern void            ThreadEvent_Stop(ThreadEventObj_t* self);
extern void            Engine_UnhandledExceptionFilter();
extern void            Tier0_LogMessageV(void* pArg0, void* pArg1, const char* pszFmt, va_list ap);
extern u8*             MemHeap_GetPoolA();
extern u8*             MemHeap_GetPoolB();
extern void            CStdMemAlloc_CalcSmallBinUsage_Ext(const void* pBins, u64* pUsed, u64* pFree);
extern void            CStdMemAlloc_CalcLargeBinUsage_Ext(const void* pBins, u64* pUsed, u64* pFree);
extern void            CThread_Dtor(void* self);
extern u64*            CRT_LocalPrintfOptions();
extern s32             CRT_stdio_common_vsprintf_s(u64 opts, char* dst, size_t dstSize, size_t maxCount, const char* fmt, void* locale, va_list ap);
extern s32             CRT_stdio_common_vsprintf(u64 opts, char* dst, size_t dstSize, const char* fmt, void* locale, va_list ap);
extern void            ThreadSlot_ResetState(ThreadSlotObj_t* pSlot, s32 nMode);
extern void            ThreadSlot_StopEvent(ThreadSlotObj_t* pSlot);
extern void            ChunkAlloc_InitParams();
extern ChunkRegion_t*  ChunkAlloc_InitRegion(void* pMem, u64 nSize);
extern s32             Tier0_vsnprintf_CRT(char* dst, size_t nSize, const char* fmt, va_list ap);
extern u32             JT_AllocJobSlot_T0();
extern void            JT_EnqueueJob_T0(u8 nType, u32 nSlot);
extern void            JT_WakeWorkers_T0(u8 nType, s32 nCount);
extern u8              g_JTWaitCheckFn[1];
extern void            JT_HelpWithJobType(void* pfnCheck, u32 hJob, u64 nMask, u64 nTypeBit);
extern void            JT_WaitJobInternal(void* pfnCheck, u32 hJob, u64 nHelpTypes, u64 nTypeBit, volatile u64* pGenSlot, u8 bFlag);

extern __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern __declspec(dllimport) s32   __stdcall TerminateProcess(void* hProcess, u32 uExitCode);
extern __declspec(dllimport) s32   __stdcall GetProcessAffinityMask(void* hProcess, u64* lpProcessAffinityMask, u64* lpSystemAffinityMask);
extern __declspec(dllimport) void  __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void  __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) s32   __stdcall CloseHandle(void* hObject);
extern __declspec(dllimport) void  __stdcall InitializeSRWLock(void* pLock);
extern __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void (*pfnFilter)());
extern __declspec(dllimport) u16   __stdcall QueryDepthSList(void* pListHead);
extern __declspec(dllimport) void* __stdcall TlsGetValue(u32 dwTlsIndex);
extern __declspec(dllimport) s32   __stdcall TlsSetValue(u32 dwTlsIndex, void* lpTlsValue);
extern __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddr, size_t dwSize, u32 flAllocType, u32 flProtect);
}

// ============================================================================
// Tier0 JobThread, Platform, Allocator & Thread Helpers
// ============================================================================

// @decomp va=0x1404487b0 symbol=Sys_InitExceptionFilter status=cleaned name=Sys_InitExceptionFilter subsys=engine_core
extern "C" DECOMP_NOINLINE void Sys_InitExceptionFilter()
{
    InitializeSRWLock(g_ExceptionLock);
    g_pPrevUnhandledExceptionFilter = SetUnhandledExceptionFilter(&Engine_UnhandledExceptionFilter);
}

// @decomp va=0x14045bef0 symbol=JT_IsJobDone status=cleaned name=JT_IsJobDone subsys=engine_core
extern "C" DECOMP_NOINLINE bool JT_IsJobDone(u64 hJob)
{
    u32 gen = (u32)(g_JTState.m_Jobs[hJob & 0xFFF].m_nGenPacked >> 32);
    return ((gen ^ (u32)hJob) & 0xFFFFC000u) != 0;
}

// @decomp va=0x1404611e0 symbol=Plat_FlushAndExitProcess status=cleaned name=Plat_FlushAndExitProcess subsys=engine_core
extern "C" DECOMP_NOINLINE void Plat_FlushAndExitProcess()
{
    CRT_fflush(CRT_acrt_iob_func(1));
    CRT_fflush(CRT_acrt_iob_func(2));
    TerminateProcess(GetCurrentProcess(), 1);
}

// @decomp va=0x140461550 symbol=IMemAlloc_VectorDtor status=cleaned name=IMemAlloc::vfunc_39 subsys=engine_core
extern "C" DECOMP_NOINLINE void* IMemAlloc_VectorDtor(void** self, u32 flags)
{
    *self = &g_IMemAllocVtable;
    if (flags & 1)
    {
        SizedDelete(self, 8);
    }
    return self;
}

// @decomp va=0x140463ce0 symbol=DefaultImpl_GetCoreAffinityMask status=cleaned name=DefaultImpl::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 DefaultImpl_GetCoreAffinityMask(void* /*self*/, s32 nCore)
{
    u64 processMask = 0;
    u64 systemMask;
    if (nCore == 1)
    {
        GetProcessAffinityMask(GetCurrentProcess(), &processMask, &systemMask);
        return processMask;
    }
    return 0;
}

// @decomp va=0x140463d20 symbol=GlpiImpl_GetNumberOfCores status=cleaned name=GlpiImpl::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 GlpiImpl_GetNumberOfCores(const GlpiImpl_t* self)
{
    u64 processMask;
    u64 systemMask;
    GetProcessAffinityMask(GetCurrentProcess(), &processMask, &systemMask);
    u32 nCores = 0;
    for (u32 i = 0; i < self->m_nCount; ++i)
    {
        if (self->m_pBuffer[i].m_Relationship == 0 && (self->m_pBuffer[i].m_ProcessorMask & processMask) != 0)
        {
            ++nCores;
        }
    }
    return nCores;
}

// @decomp va=0x1404649d0 symbol=CpuidImpl_VectorDtor status=cleaned name=CpuidImpl::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CpuidImpl_VectorDtor(void** self, u32 flags)
{
    *self = &g_CpuidImplVtable;
    if (flags & 1)
    {
        SizedDelete(self, 0x58);
    }
    return self;
}

// @decomp va=0x140465220 symbol=EbisuSDK_GetLanguageThreadSafe status=cleaned name=EbisuSDK_GetLanguageThreadSafe subsys=engine_core
extern "C" DECOMP_NOINLINE const char* EbisuSDK_GetLanguageThreadSafe()
{
    EnterCriticalSection(g_EbisuLangCS);
    const char* pszLang = EbisuSDK_GetLanguage();
    LeaveCriticalSection(g_EbisuLangCS);
    return pszLang;
}

// @decomp va=0x140465260 symbol=EbisuSDK_GetContentId status=cleaned name=EbisuSDK_GetContentId subsys=engine_core
extern "C" DECOMP_NOINLINE const char* EbisuSDK_GetContentId()
{
    const char* pszId = g_pszContentId;
    if (!pszId)
    {
        pszId = CRT_getenv("ContentId");
        if (!pszId)
            pszId = g_szDefaultContentId;
        g_pszContentId = pszId;
    }
    return pszId;
}

// @decomp va=0x140465e30 symbol=Tier0_LogMessage status=cleaned name=Tier0_LogMessage subsys=engine_core
extern "C" DECOMP_NOINLINE void Tier0_LogMessage(void* pArg0, void* pArg1, const char* pszFmt, ...)
{
    va_list ap;
    va_start(ap, pszFmt);
    Tier0_LogMessageV(pArg0, pArg1, pszFmt, ap);
    va_end(ap);
}

// @decomp va=0x1404663d0 symbol=Sys_VirtualSpan_CreateChecked status=cleaned name=Sys_VirtualSpan_CreateChecked subsys=engine_core
extern "C" DECOMP_NOINLINE void* Sys_VirtualSpan_CreateChecked(void* pArg0, size_t nSize, u32 nType, void* pArg3)
{
    void* pSpan = Sys_VirtualSpan_CreateInternal(pArg0, nSize, nType, pArg3, false);
    if (!pSpan)
    {
        char szErr[512];
        Engine_sprintf(szErr, "%s failed for size %zu, type %u.", "Sys_VirtualSpan_Create", (u32)nSize, nType);
        if (!g_pVirtualSpanCallback)
        {
            Sys_VirtualSpan_OnFail(nSize, szErr);
        }
    }
    return pSpan;
}

// @decomp va=0x140466ce0 symbol=Plat_FlushAndExitProcessCode status=cleaned name=Plat_FlushAndExitProcessCode subsys=engine_core
extern "C" DECOMP_NOINLINE void Plat_FlushAndExitProcessCode(u32 uExitCode)
{
    CRT_fflush(CRT_acrt_iob_func(1));
    CRT_fflush(CRT_acrt_iob_func(2));
    TerminateProcess(GetCurrentProcess(), uExitCode);
}

// @decomp va=0x1404671a0 symbol=TSListTests_CListOps_IsEmpty status=cleaned name=TSListTests::CListOps::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE bool TSListTests_CListOps_IsEmpty()
{
    return QueryDepthSList(g_TSListHead) == 0;
}

// @decomp va=0x1404683e0 symbol=ThreadEvent_Cleanup status=cleaned name=ThreadEvent_Cleanup subsys=engine_core
extern "C" DECOMP_NOINLINE void ThreadEvent_Cleanup(ThreadEventObj_t* self)
{
    ThreadEvent_Stop(self);
    CloseHandle(self->m_hEvent);
    self->m_hEvent = nullptr;
    self->m_nState88 = 0;
}

// @decomp va=0x1404699d0 symbol=CChunkAllocator_InitFreeBins status=cleaned name=CChunkAllocator_InitFreeBins subsys=engine_core
extern "C" DECOMP_NOINLINE void CChunkAllocator_InitFreeBins(ChunkAllocatorBins_t* self)
{
    for (int i = 0; i < 32; ++i)
    {
        ChunkBinNode_t* pBin = &self->m_Bins[i];
        pBin[1].m_pPrev = pBin;
        pBin[1].m_pNext = pBin;
    }
}

// @decomp va=0x14045a6d0 symbol=JT_HasPendingWork status=cleaned name=JT_HasPendingWork subsys=engine_core
extern "C" DECOMP_NOINLINE bool JT_HasPendingWork(const JTQueueHeader_t* self)
{
    if (self->m_wHead != self->m_wTail)
        return true;
    u64 state = g_nJTGlobalQueueBits;
    return (((state >> 8) ^ state) & 0xFF00000000ULL) != 0;
}
