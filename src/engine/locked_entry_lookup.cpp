// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Entry
{
    byte pad00[0x8];
    void* object;
};
struct Lock;
extern "C" Lock g_Lock_14173E5F0;
extern "C" s64 g_Count_14173E5E0;
extern "C" Entry** g_Entries_14173E5C8;
extern "C" __declspec(dllimport) void EnterCriticalSection(Lock*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(Lock*);
}

// @decomp va=0x140268810 symbol=FindLockedEntry_140268810 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool FindLockedEntry_140268810(void*, void* object)
{
    struct Guard
    {
        Guard() { EnterCriticalSection(&g_Lock_14173E5F0); }
        ~Guard() { LeaveCriticalSection(&g_Lock_14173E5F0); }
    } guard;
    s64 count = g_Count_14173E5E0;
    for (int i = 0; i < int(count); ++i)
    {
        if (g_Entries_14173E5C8[i]->object == object)
        {
            return true;
        }
    }
    return false;
}
