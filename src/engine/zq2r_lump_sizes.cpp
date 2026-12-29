// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct MapLump
{
    byte reserved[8];
    unsigned size;
    byte tail[12];
};

extern "C" unsigned g_MapLumpCount_16705B9E8;
extern "C" MapLump g_MapLumps_167043860[];
}

// @decomp va=0x1402702d0 symbol=SumMapLumpSizes_1402702D0 status=cleaned name=SumMapLumpSizes subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned SumMapLumpSizes_1402702D0()
{
    const unsigned count = g_MapLumpCount_16705B9E8;
    unsigned total = 0;
    for (unsigned index = 0; index < count; ++index)
        total += g_MapLumps_167043860[index].size;
    return total;
}
