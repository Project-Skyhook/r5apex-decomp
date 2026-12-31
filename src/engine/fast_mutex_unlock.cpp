#include "tier0/platform.h"

#include <windows.h>
#include <intrin.h>

namespace
{
struct FastMutex
{
    s32 owner;              // +0x00
    s32 depth;              // +0x04
    volatile long waiters;  // +0x08
    u32 pad0c;
    volatile long long semaphore; // +0x10
};
}

// @decomp va=0x1401e30a0 symbol=FastMutex_Unlock status=cleaned name=sub_1401e30a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall FastMutex_Unlock(FastMutex* self)
{
    const s32 depth = static_cast<volatile s32&>(self->depth) - 1;
    static_cast<volatile s32&>(self->depth) = depth;
    if (depth != 0)
        return;
    self->owner = 0;
    if (_InterlockedExchangeAdd(&self->waiters, -1) == 1)
        return;
    if (!self->semaphore)
    {
        HANDLE semaphore = CreateSemaphoreA(nullptr, 0, 1, nullptr);
        if (_InterlockedCompareExchange64(&self->semaphore, reinterpret_cast<long long>(semaphore), 0) != 0)
            CloseHandle(semaphore);
    }
    ReleaseSemaphore(reinterpret_cast<HANDLE>(self->semaphore), 1, nullptr);
}
