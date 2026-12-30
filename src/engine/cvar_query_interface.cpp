#include <intrin.h>
// @decomp-ltcg
#include <string.h>
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

}

extern "C" __declspec(dllexport) bool InterfaceNameEquals(const char* requested, const char* version)
{
    return !Compare_140466D30(requested, version);
}

// @decomp va=0x140211a00 symbol=QueryCvarInterface_140211A00 status=cleaned name=QueryCvarInterface subsys=engine_core
extern "C" DECOMP_NOINLINE void* QueryCvarInterface_140211A00(void* self, const char* requested)
{

    return InterfaceNameEquals(requested, "VCvarQuery001") ? self : nullptr;
}
