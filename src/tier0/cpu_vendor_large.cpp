// @decomp-remove-flags /GT
// @decomp-flags /GA
// CPUID vendor string comparison helper
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Registers
{
    int eax, ebx, ecx, edx;
};

static FORCEINLINE Registers QueryVendor()
{
    Registers result;
    __cpuid(&result.eax, 0);
    return result;
}
}

// @decomp va=0x140464240 symbol=MatchesVendor_140464240 status=cleaned name=MatchesVendor subsys=engine_core
extern "C" DECOMP_NOINLINE int MatchesVendor_140464240(const int* vendor)
{
    static const Registers cpu = QueryVendor();
    if (cpu.ebx != vendor[0] || cpu.ecx != vendor[2] || cpu.edx != vendor[1])
        return 0;
    return 1;
}
