// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <cstddef>

namespace
{
struct Entry16 { u8 b[16]; };
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" u32 g_OwnerThread_1641E443C;
extern "C" s32 g_Count_164323240;
extern "C" Entry16* g_Items_164323228;
extern "C" Entry16 g_Last_16434FCE8;
}

// @decomp va=0x1405f0d10 symbol=PopLastIfOwnerThread_1405F0D10 status=cleaned name=PopLastIfOwnerThread subsys=client_entities
extern "C" DECOMP_NOINLINE void PopLastIfOwnerThread_1405F0D10()
{
    if (GetCurrentThreadId() != g_OwnerThread_1641E443C)
        return;
    s32 idx = g_Count_164323240 - 1;
    if (idx < 0)
        return;
    g_Last_16434FCE8 = g_Items_164323228[idx];
    const ptrdiff_t numToShift = g_Count_164323240 - idx - 1;
    if (numToShift > 0)
    {
        std::memmove(&g_Items_164323228[idx], &g_Items_164323228[idx + 1],
                     static_cast<size_t>(numToShift) * sizeof(Entry16));
    }
    g_Count_164323240--;
}
