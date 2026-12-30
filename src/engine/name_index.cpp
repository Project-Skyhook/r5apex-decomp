#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
extern "C" const char* g_Names_1412FF740[8];
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x14023b5a0 symbol=Engine_FindNameIndex status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE byte Engine_FindNameIndex(const char* name)
{
    for (u32 i = 0; i < 8; ++i)
        if (!Compare_140466D30(g_Names_1412FF740[i], name))
            return byte(i);
    return 8;
}
