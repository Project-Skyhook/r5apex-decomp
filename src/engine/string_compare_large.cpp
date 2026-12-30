#include "tier1/stricmp.h"

// @decomp va=0x140466d30 symbol=Compare_140466D30 status=cleaned name=V_stricmp_Unrolled subsys=engine_core
extern "C" DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
