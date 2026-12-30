#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Lock
{
    volatile long state;
    unsigned owner;
};
struct Symbols
{
    byte table[0x60];
    Lock lock;
};
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" void InitSymbols_14047FDC0();
extern "C" void WaitForLock_1404630A0(Lock*);
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" void AddString_140480280(Symbols*, u16*, const char*);
}

// @decomp va=0x14047fe40 symbol=InternSymbol_14047FE40 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void InternSymbol_14047FE40(u16* result, const char* text)
{
    InitSymbols_14047FDC0();
    Symbols* symbols = g_Symbols_14D40E7D0;
    if (!(symbols->lock.state & 0x10000) &&
        !_InterlockedCompareExchange(&symbols->lock.state, 0x10000, 0))
        symbols->lock.owner = GetCurrentThreadId();
    else
        WaitForLock_1404630A0(&symbols->lock);
    u16 value;
    AddString_140480280(symbols, &value, text);

    memset(&symbols->lock, 0, sizeof(Lock));
    *result = value;
}
