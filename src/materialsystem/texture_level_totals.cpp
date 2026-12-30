#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct LevelSizes
{
    byte pad00[0x120];
    u32 bytes[16];
};
extern "C" u32 g_LevelCount_1635A78E0;
extern "C" u64 g_LevelBytes_1635A78F0;
}

// @decomp va=0x1403e98c0 symbol=AdjustLevelTotals status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void AdjustLevelTotals(LevelSizes* levelsInput, u32 first, u32 last)
{
    u64 levelsBits;
    _addcarry_u64(0, reinterpret_cast<u64>(levelsInput), 0, &levelsBits);
    LevelSizes* levels = reinterpret_cast<LevelSizes*>(levelsBits);
    if (last >= first)
    {
        while (first != last)
        {
            g_LevelBytes_1635A78F0 += levels->bytes[first++];
            ++g_LevelCount_1635A78E0;
        }
    }
    else
    {
        while (last != first)
        {
            g_LevelBytes_1635A78F0 -= levels->bytes[last++];
            --g_LevelCount_1635A78E0;
        }
    }
}
