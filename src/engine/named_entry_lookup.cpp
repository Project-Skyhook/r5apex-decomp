// @decomp-ltcg
#include <string.h>
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct NamedEntry
{
    const char* name;
    u8 data[0x28];
};

extern "C" NamedEntry g_NamedEntries_14171BC98[26];

// @decomp va=0x140465070 symbol=Engine_FindNamedEntry26 status=cleaned name=Engine_FindNamedEntry26 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_FindNamedEntry26(const char* name)
{
    if (!name || !name[0])
        return -1;
    s64 len = 0;
    while (++len < 0x100 && name[len])
    {
    }
    if (len >= 0x100)
        return -1;
    for (u32 i = 0; i < 0x1a; ++i)
    {
        if (!Compare_140466D30(name, g_NamedEntries_14171BC98[i].name))
            return (s32)i;
    }
    return -1;
}
}
