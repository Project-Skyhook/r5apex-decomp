// Source Engine filesystem: FilePath_Initialize implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace FileSymbol {
union Lock {
    struct {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct Path {
    int flags;
    void* data;
    u16 symbol;
    const char* name;
    u64 extra;
    bool active;
};

extern "C" Lock g_SymbolLock_1635A3C70;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" const char g_EmptyPath_141324120[];
extern "C" u8 g_PathSymbols_1635A3C10[];
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
}
using namespace FileSymbol;

// @decomp va=0x14038bec0 symbol=FilePath_Initialize_38BEC0 status=cleaned name=FilePath_Initialize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Path* FilePath_Initialize_38BEC0(Path* path)
{
    path->symbol = 0xffff;
    auto& lock = g_SymbolLock_1635A3C70;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(g_PathSymbols_1635A3C10, &symbol, g_EmptyPath_141324120);
    lock.word = 0;
    path->symbol = symbol;
    path->name = g_EmptyPath_141324120;
    path->flags = 0;
    path->extra = 0;
    path->data = nullptr;
    path->active = false;
    return path;
}
