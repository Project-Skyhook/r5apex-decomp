#include "tier0/platform.h"
#include <intrin.h>

namespace
{
union SymbolLock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    u64 word;
};

extern "C" SymbolLock g_SymbolLock_1635A3C70;
extern "C" u8 g_PathSymbols_1635A3C10[];
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" void LockSlow_1404630A0(SymbolLock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" void* SetPathId_14038C840(void*, u16*, int);
}

// @decomp va=0x14038ca60 symbol=FileSystem_SetPathId_14038CA60 status=cleaned name=CBaseFileSystem::vfunc_16 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_SetPathId_14038CA60(void* fs, const char* path, bool enabled)
{
    auto& lock = g_SymbolLock_1635A3C70;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = GetCurrentThreadId();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(g_PathSymbols_1635A3C10, &symbol, path);
    _addcarry_u64(0, 0, 0, &lock.word);
    SetPathId_14038C840(fs, &symbol, enabled);
}
