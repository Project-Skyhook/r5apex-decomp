#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
extern "C" char g_Current_1418463A1[];
extern "C" char g_NewName_1418463B1[16];
extern "C" int g_Updated_141845E68;
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);

extern "C" u32 g_BrowseCount_1418465CC;
extern "C" u32 g_MyCount_141845ED4;

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x1402007f0 symbol=Engine_SetCachedName status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_SetCachedName(void*, const char* name)
{
    if (Compare_140466D30(name, g_Current_1418463A1))
    {
        CopyName_1411BD6D0(g_NewName_1418463B1, name, 16);
        g_NewName_1418463B1[15] = 0;
        g_Updated_141845E68 = 0;
    }
}

// @decomp va=0x140200560 symbol=Engine_GetCommunityCount status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u32 Engine_GetCommunityCount(void*, const char* list)
{
    if (!Compare_140466D30(list, "browsecommunities"))
    {
        u32 count = g_BrowseCount_1418465CC;
        return count < 1 ? 1 : count;
    }
    return !Compare_140466D30(list, "mycommunities") ? g_MyCount_141845ED4 : 0;
}
