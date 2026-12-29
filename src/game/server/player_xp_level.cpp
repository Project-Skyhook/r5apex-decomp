// Server player XP-to-level calculation helper.
#include "tier0/platform.h"

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" int g_levelCount_14D4EA6C8;
extern "C" int g_minimumXP_14D4EA6E0[];

// @decomp va=0x140c61770 symbol=GetLevelForXP_140C61770 status=cleaned name=GetLevelForXP subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetLevelForXP_140C61770(int xp)
{
    if (xp < 0)
    {
        ReportError_1408DDB70("XP %d too low", xp);
        return 1;
    }
    for (int level = g_levelCount_14D4EA6C8; level >= 1; --level)
    {
        if (xp >= g_minimumXP_14D4EA6E0[level])
            return level;
    }
    return 1;
}
