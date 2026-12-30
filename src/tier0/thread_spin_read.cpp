#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThreadRWLock
{
    volatile s32 m_lockInfo;
    u32 m_writerId;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(u32);
extern "C" __declspec(dllimport) u32 __stdcall timeBeginPeriod(u32);
extern "C" bool g_bTimerPeriodSet_1696CC5B9;

FORCEINLINE bool TryReadLock(ThreadRWLock* lock)
{
    if (lock->m_lockInfo & 0x10000)
        return false;
    const long readers = static_cast<u16>(lock->m_lockInfo);
    return _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lock->m_lockInfo),
                                       readers + 1, readers) == readers;
}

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

// @decomp va=0x1404631f0 symbol=CThreadSpinRWLock_LockForRead_1404631F0 status=cleaned name=CThreadSpinRWLock::LockForRead subsys=engine_core
extern "C" DECOMP_NOINLINE void CThreadSpinRWLock_LockForRead_1404631F0(ThreadRWLock* lock)
{
    for (s32 i = 0x2000; i != 0; --i)
    {
        if (TryReadLock(lock))
            return;
        _mm_pause();
    }
    for (s32 i = 0x2000; i != 0; --i)
    {
        if (TryReadLock(lock))
            return;
        _mm_pause();
        if ((i % 1024) == 0)
        {
            YieldThread(0);
        }
    }
    lock = reinterpret_cast<ThreadRWLock*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(lock))));
    for (s32 i = 0x8000; i != 0; --i)
    {
        if (TryReadLock(lock))
            return;
        _mm_pause();
        YieldThread(0);
    }
    while (true)
    {
        if (TryReadLock(lock))
            return;
        _mm_pause();
        YieldThread(1);
    }
}
