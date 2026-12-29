// Source Engine: Lazily initializes and returns the 15360-page SList memory pool.
#include "tier0/platform.h"
#include <new>

namespace PagePool15360
{
extern "C" __declspec(dllimport) void __stdcall InitializeSListHead(void*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

struct List
{
    byte storage[16];
    FORCEINLINE List()
    {
        if (reinterpret_cast<size_t>(this) & 15)
        {
            Error_140464C60("CTSListBase: Misaligned list\n");
            __debugbreak();
        }
        InitializeSListHead(this);
    }
};
struct Page
{
    byte pad[24];
    int references;
    byte reserved[12];
    List free;
    byte tail[8];

    FORCEINLINE Page() : references(0) {}
};
struct Pool
{
    u64 state;
    byte pad[24];
    List free;
    u64 lock;
    byte reserved[16];
    Page pages[15360];
    byte tail[24];

    FORCEINLINE Pool() : state(0), lock(0) {}
};
static_assert(sizeof(Page) == 64, "Page metadata");
static_assert(sizeof(Pool) == 0xf0060, "Page pool");
extern "C" Pool* g_Pool_1696CC598;
extern "C" byte g_Storage_16A18DFA0[sizeof(Pool)];
}
using namespace PagePool15360;

// @decomp va=0x14045f0e0 symbol=GetPool_14045F0E0 status=cleaned name=GetPagePool_15360 subsys=engine_core
extern "C" DECOMP_NOINLINE Pool* GetPool_14045F0E0()
{
    if (!g_Pool_1696CC598)
    {
        Clear_14119FFD0(g_Storage_16A18DFA0, 0, sizeof(Pool));
        g_Pool_1696CC598 = new (g_Storage_16A18DFA0) Pool;
    }
    return g_Pool_1696CC598;
}
