#pragma once

#include "tier0/platform.h"
#include <intrin.h>

union SymbolLock
{
    struct
    {
        volatile long state;
        uint32_t owner;
    };
    volatile uint64_t word;
};

extern "C" SymbolLock g_SymbolLock_1634F4388;
extern "C" uint8_t g_SymbolTable_1634F4328[];
extern "C" uint32_t (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(SymbolLock* lock);
extern "C" void FindSymbol_140480280(void* table, uint16_t* outSym, const char* name);

static FORCEINLINE void LockSymbolTable(SymbolLock& lock)
{
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
}
