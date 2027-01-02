#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct Entry { int id; byte reserved[32]; };
struct Bounds { Vector mins; int pad0; Vector maxs; int pad1; };
extern "C" Entry* g_Entries_14173B2C0;
extern "C" Bounds* g_Bounds_14173B2E0;
extern "C" int g_Count_14173B2D8;
}

// @decomp va=0x140201b00 symbol=EngineClient_GetBounds status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineClient_GetBounds(void*, int index, Vector* mins, Vector* maxs)
{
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
    auto& bounds = g_Bounds_14173B2E0[g_Entries_14173B2C0[index].id];
    mins->x = bounds.mins.x;
    mins->y = bounds.mins.y;
    mins->z = bounds.mins.z;
    maxs->x = bounds.maxs.x;
    maxs->y = bounds.maxs.y;
    maxs->z = bounds.maxs.z;
    return 1;
}
