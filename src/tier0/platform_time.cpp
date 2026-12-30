// Source Engine Tier0: Platform time, memory allocator bootstrap, virtual memory commit, logging & exception handling

#include "tier0/platform.h"
#include "tier0/memalloc_init.h"
#include <intrin.h>
#include <stdarg.h>

// ============================================================================
// External platform APIs & globals
// ============================================================================

struct VirtualSpan_t
{
    void* base;
    u32   offset;
};

typedef int (*ExceptionCallbackFn)(void* pExceptionInfo);

extern "C" {
extern bool           g_bTimeInitted;
extern s64            g_ClockFreq;
extern s64            g_ClockFreqMS;
extern s64            g_ClockStart;
extern bool           g_bDeterministicTime;
extern double         g_flDeterministicTime;

extern __declspec(dllimport) int   __stdcall QueryPerformanceFrequency(s64* lpFrequency);
extern __declspec(dllimport) int   __stdcall QueryPerformanceCounter(s64* lpPerformanceCount);
extern __declspec(dllimport) u32   __stdcall timeBeginPeriod(u32 uPeriod);
extern __declspec(dllimport) void  __stdcall Sleep(u32 dwMilliseconds);
extern __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, u32 flAllocationType, u32 flProtect);

extern volatile long  g_nMemAllocLock;
extern IMemAlloc*     g_pGlobalMemAllocInstance;
extern bool           g_bTimePeriodSet;
extern u8             g_GlobalMemAllocStorage[256];
extern IMemAlloc*     InitGlobalMemAllocStorage(void* pStorage);

extern ExceptionCallbackFn g_pExceptionCallback;
extern void                WriteMiniDumpInternal(void* pExceptionInfo);

extern void                SpewMessageV(int channel, const char* fmt, va_list args);

extern void*               g_pVirtualSpanErrorHandler;
extern int                 Engine_sprintf(char* dst, const char* fmt, ...);
extern void                Sys_OutOfMemoryError(size_t size, const char* msg);
}

// ============================================================================
// Time functions
// ============================================================================

// @decomp va=0x140466ba0 symbol=InitTime status=cleaned name=InitTime subsys=engine_core
extern "C" DECOMP_NOINLINE void InitTime()
{
    if (!g_bTimeInitted)
    {
        g_bTimeInitted = true;
        QueryPerformanceFrequency(&g_ClockFreq);
        g_ClockFreqMS = g_ClockFreq / 1000;
        QueryPerformanceCounter(&g_ClockStart);
    }
}

// @decomp va=0x140466c00 symbol=Plat_FloatTime status=cleaned name=Plat_FloatTime subsys=engine_core
extern "C" DECOMP_NOINLINE double Plat_FloatTime()
{
    if (!g_bTimeInitted)
    {
        InitTime();
    }

    if (g_bDeterministicTime)
    {
        g_flDeterministicTime += 1.0 / 66.0;
        return g_flDeterministicTime;
    }

    s64 currentTime;
    QueryPerformanceCounter(&currentTime);
    return (double)(currentTime - g_ClockStart) / (double)g_ClockFreq;
}

// @decomp va=0x140466c70 symbol=Plat_MSTime status=cleaned name=Plat_MSTime subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Plat_MSTime()
{
    if (!g_bTimeInitted)
    {
        InitTime();
    }

    if (g_bDeterministicTime)
    {
        g_flDeterministicTime += 1.0 / 66.0;
        return (u64)(s64)(g_flDeterministicTime * 1000.0);
    }

    s64 currentTime;
    QueryPerformanceCounter(&currentTime);
    return (u64)((currentTime - g_ClockStart) / g_ClockFreqMS);
}

// ============================================================================
// Global memory allocator bootstrap
// ============================================================================

// @decomp va=0x140462930 symbol=CreateGlobalMemAlloc status=cleaned name=CreateGlobalMemAlloc subsys=engine_core
extern "C" DECOMP_NOINLINE IMemAlloc* CreateGlobalMemAlloc()
{
    if (_InterlockedCompareExchange(&g_nMemAllocLock, 1, 0) != 0)
    {
        IMemAlloc* pAlloc = g_pGlobalMemAllocInstance;
        while (!pAlloc)
        {
            if (!g_bTimePeriodSet)
            {
                g_bTimePeriodSet = true;
                timeBeginPeriod(1);
            }
            Sleep(0);
            pAlloc = g_pGlobalMemAllocInstance;
        }
        return pAlloc;
    }

    IMemAlloc* pAlloc = InitGlobalMemAllocStorage(g_GlobalMemAllocStorage);
    g_pGlobalMemAllocInstance = pAlloc;
    return pAlloc;
}

// ============================================================================
// Exception handling, logging & virtual memory
// ============================================================================

// @decomp va=0x140448780 symbol=TopLevelExceptionFilter status=cleaned name=TopLevelExceptionFilter subsys=engine_core
extern "C" DECOMP_NOINLINE int TopLevelExceptionFilter(void* pExceptionInfo)
{
    if (g_pExceptionCallback)
    {
        int res = g_pExceptionCallback(pExceptionInfo);
        if (res)
            return res;
    }
    WriteMiniDumpInternal(pExceptionInfo);
    return 0;
}

// @decomp va=0x1401eaf50 symbol=Warning status=cleaned name=Warning subsys=engine_core
extern "C" DECOMP_NOINLINE void Warning(int channel, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    SpewMessageV(channel, fmt, args);
    va_end(args);
}

// @decomp va=0x140466450 symbol=Sys_VirtualSpan_Commit status=cleaned name=Sys_VirtualSpan_Commit subsys=engine_core
extern "C" DECOMP_NOINLINE void Sys_VirtualSpan_Commit(
    const VirtualSpan_t* pSpan,
    void* pAddress,
    size_t nSize,
    u32 nType)
{
    if (!VirtualAlloc(pAddress, nSize, 0x1000, 4))
    {
        char msg[512];
        if (pSpan)
        {
            Engine_sprintf(
                msg,
                "%s failed on span %p+%u, size %zu, type %u.",
                "Sys_VirtualSpan_Commit",
                pSpan->base,
                pSpan->offset,
                (u32)nSize,
                nType);
        }
        else
        {
            Engine_sprintf(
                msg,
                "%s failed for size %zu, type %u.",
                "Sys_VirtualSpan_Commit",
                (u32)nSize,
                nType);
        }

        if (!g_pVirtualSpanErrorHandler)
        {
            Sys_OutOfMemoryError(nSize, msg);
        }
    }
}
