#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry { int id; byte reserved[32]; };
extern "C" Entry* g_Entries_14173B2C0;
extern "C" int g_Count_14173B2D8;
}

// @decomp va=0x140201ad0 symbol=EngineClient_GetEntryId status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineClient_GetEntryId(void*, int index)
{
    // The caller supplies a valid entry index or the -1 sentinel.
    if (index == -1)
    {
        _ReadBarrier();
        return 0;
    }
    _ReadBarrier();
    if (!g_Count_14173B2D8)
    {
        _ReadBarrier();
        return 0;
    }
    return g_Entries_14173B2C0[index].id;
}
