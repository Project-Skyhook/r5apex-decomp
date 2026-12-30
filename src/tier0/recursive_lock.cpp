#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RecursiveLock
{
    volatile u32 owner;
    volatile int depth;
    volatile long count;
    void* volatile semaphore;
};
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" __declspec(dllimport) void* CreateSemaphoreA(void*, long, long, const char*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" __declspec(dllimport) u32 WaitForSingleObject(void*, u32);
}

// @decomp va=0x1401e2fb0 symbol=AcquireLock_1401E2FB0 status=cleaned name=AcquireLock subsys=engine_core
extern "C" DECOMP_NOINLINE void AcquireLock_1401E2FB0(RecursiveLock* lock)
{
    const u32 id = _mm_cvtsi128_si32(_mm_cvtsi32_si128(GetCurrentThreadId()));
    if (!_InterlockedCompareExchange(&lock->count, 1, 0))
        goto acquired;
    if (lock->owner == id)
    {
        ++lock->depth;
        return;
    }

    for (unsigned spin = 1; spin <= 5; ++spin)
    {
        for (size_t i = spin * 10; i; --i)
            _mm_pause();
        if (!_InterlockedCompareExchange(&lock->count, 1, 0))
            goto acquired;
    }
    if (_InterlockedIncrement(&lock->count) != 1)
    {
        if (!lock->semaphore)
        {
            void* handle = CreateSemaphoreA(nullptr, 0, 1, nullptr);
            if (_InterlockedCompareExchangePointer(&lock->semaphore, handle, nullptr))
                CloseHandle(handle);
        }
        WaitForSingleObject(lock->semaphore, 0xffffffff);
    }
    lock->owner = id;
    lock->depth = 1;
    (void)lock->depth;
    return;

acquired:
    lock->depth = 1;
    lock->owner = id;
}
