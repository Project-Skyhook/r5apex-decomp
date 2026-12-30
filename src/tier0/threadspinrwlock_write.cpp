#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThreadRWLock
{
    volatile s32 m_lockInfo;
    volatile u32 m_writerId;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(u32);
extern "C" __declspec(dllimport) u32 __stdcall timeBeginPeriod(u32);
extern "C" bool g_bTimerPeriodSet_1696CC5B9;

FORCEINLINE void YieldThread(u32 milliseconds)
{
    if (!g_bTimerPeriodSet_1696CC5B9)
    {
        g_bTimerPeriodSet_1696CC5B9 = true;
        timeBeginPeriod(1);
    }
    Sleep(milliseconds);
}
}

extern "C" __declspec(dllimport) u32 __stdcall GetCurrentThreadId();

// @decomp va=0x1404630a0 symbol=CThreadSpinRWLock_LockForWrite_1404630A0 status=cleaned name=CThreadSpinRWLock::LockForWrite subsys=engine_core
extern "C" DECOMP_NOINLINE void CThreadSpinRWLock_LockForWrite_1404630A0(ThreadRWLock* lock)
{
    if ((lock->m_lockInfo & 0x10000) == 0 && _InterlockedCompareExchange((volatile long*)&lock->m_lockInfo, 0x10000, 0) == 0)
    {
        lock->m_writerId = GetCurrentThreadId();
        return;
    }
    for (s32 i = 0x2000; i != 0; --i)
    {
        if ((lock->m_lockInfo & 0x10000) == 0 && _InterlockedCompareExchange((volatile long*)&lock->m_lockInfo, 0x10000, 0) == 0)
        {
            goto acquired;
        }
        _mm_pause();
    }
    for (s32 i = 0x2000; i != 0; --i)
    {
        if ((lock->m_lockInfo & 0x10000) == 0 && _InterlockedCompareExchange((volatile long*)&lock->m_lockInfo, 0x10000, 0) == 0)
        {
            goto acquired;
        }
        _mm_pause();
        if ((i % 1024) == 0)
        {
            YieldThread(0);
        }
    }
    for (s32 i = 0x8000; i != 0; --i)
    {
        if ((lock->m_lockInfo & 0x10000) == 0 && _InterlockedCompareExchange((volatile long*)&lock->m_lockInfo, 0x10000, 0) == 0)
        {
            goto acquired;
        }
        _mm_pause();
        YieldThread(0);
    }
    while (true)
    {
        if ((lock->m_lockInfo & 0x10000) == 0 && _InterlockedCompareExchange((volatile long*)&lock->m_lockInfo, 0x10000, 0) == 0)
        {
            goto acquired;
        }
        _mm_pause();
        YieldThread(1);
    }
acquired:
    lock->m_writerId = GetCurrentThreadId();
}
