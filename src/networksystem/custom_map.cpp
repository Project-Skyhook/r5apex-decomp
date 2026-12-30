#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Setting
{
    byte reserved[0x58];
    const char* text;
    byte pad60[0xc];
    int value;
};
extern "C" int g_NetMode_14184500C;
extern "C" Setting* g_Override_1418415D8;
extern "C" bool g_Alternate_14B37CA3A;
extern "C" Setting* g_Solo_14173D688;
extern "C" u32 g_Flags_141737578;
extern "C" Setting* g_Map_141737588;
extern "C" char g_CurrentMap_16073AE15[];
extern "C" bool Network_HasOnePlayer();
}

// @decomp va=0x14030f490 symbol=Net_IsCustomMap_14030F490 status=cleaned name=Net_IsCustomMap subsys=network
extern "C" DECOMP_NOINLINE bool Net_IsCustomMap_14030F490()
{
    if (g_NetMode_14184500C == 3 || g_Override_1418415D8->value)
        goto customMap;

    if (!g_Alternate_14B37CA3A)
    {
        if (!g_Solo_14173D688->value || !Network_HasOnePlayer())
            goto standardMap;

        const char* value;
        if (g_Flags_141737578 & 0x1000)
            value = "FCVAR_NEVER_AS_STRING";
        else
            value = g_Map_141737588->text ? g_Map_141737588->text : "";
        if (!strcmp(g_CurrentMap_16073AE15, value))
            goto standardMap;
    }
    else if (!g_Solo_14173D688->value || !Network_HasOnePlayer())
        goto standardMap;

customMap:
    return true;

standardMap:
    return false;
}
