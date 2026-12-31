// Source Engine tier1: V_atoui64 implementation.
#include "tier1/strtools_numeric.h"

// @decomp va=0x14047c4b0 symbol=V_atoui64_14047C4B0 status=cleaned name=V_atoui64 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 V_atoui64_14047C4B0(const char* text)
{
    return StringTools::ParseUnsigned64(text);
}
