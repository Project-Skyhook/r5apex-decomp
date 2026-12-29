// Source Engine networksystem: FindNetworkSymbol and GetNetworkSymbolName implementations.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
union SymbolLock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct SymbolEntry
{
    byte reserved[8];
    u16 block;
    u16 offset;
};

struct SymbolTable
{
    byte reserved[8];
    const SymbolEntry* entries;
    byte pad[0x30];
    const char* const* blocks;
    byte pad2[0x18];
    SymbolLock lock;
};

extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(SymbolLock*);
extern "C" void WaitForRead_1404631F0(SymbolLock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" const char g_EmptyName_141324120[];
}

// @decomp va=0x14033d610 symbol=FindNetworkSymbol_14033D610 status=cleaned name=FindNetworkSymbol subsys=network
extern "C" DECOMP_NOINLINE u16* FindNetworkSymbol_14033D610(SymbolTable* table, u16* result, const char* name)
{
    auto& lock = table->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);

    FindSymbol_140480280(table, result, name);
    memset(&lock, 0, sizeof(SymbolLock));
    return result;
}

// @decomp va=0x14033d690 symbol=GetNetworkSymbolName_14033D690 status=cleaned name=GetNetworkSymbolName subsys=network
extern "C" DECOMP_NOINLINE const char* GetNetworkSymbolName_14033D690(SymbolTable* table, const u16* symbol)
{
    auto& lock = table->lock;
    long count;
    if ((lock.state & 0x10000) ||
        (count = static_cast<u16>(lock.state), _InterlockedCompareExchange(&lock.state, count + 1, count) != count))
        WaitForRead_1404631F0(&lock);

    const u16 index = *symbol;
    const char* name;
    if (index == 0xffff)
        name = g_EmptyName_141324120;
    else
    {
        const auto& entry = table->entries[index];
        name = table->blocks[entry.block] + 0x12 + entry.offset;
    }

    _InterlockedDecrement(&lock.state);
    return name;
}
