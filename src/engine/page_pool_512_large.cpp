// Source Engine: Lazily initializes and returns the 512-page SList memory pool.
#include "tier0/platform.h"
#include <new>

namespace PagePool512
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
    Page pages[512];
    byte tail[24];

    FORCEINLINE Pool() : lock(0) {}
};
static_assert(sizeof(Page) == 64, "Page metadata");
static_assert(sizeof(Pool) == 0x8060, "Page pool");
extern "C" Pool* g_Pool_1696CC590;
extern "C" byte g_Storage_16A185F30[sizeof(Pool)];
}
using namespace PagePool512;

// @decomp va=0x14045f1b0 symbol=GetPool_14045F1B0 status=cleaned name=GetPagePool_512 subsys=engine_core
extern "C" DECOMP_NOINLINE Pool* GetPool_14045F1B0()
{
    if (!g_Pool_1696CC590)
    {
        Clear_14119FFD0(g_Storage_16A185F30, 0, sizeof(Pool));
        g_Pool_1696CC590 = new (g_Storage_16A185F30) Pool;
    }
    return g_Pool_1696CC590;
}
