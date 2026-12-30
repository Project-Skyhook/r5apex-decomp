#include "tier1/strtools.h"

// @decomp va=0x14047c870 symbol=V_stristr_14047C870 status=cleaned name=V_stristr subsys=engine_core
extern "C" DECOMP_NOINLINE const char* V_stristr_14047C870(const char* text, const char* search)
{
    return StringTools::FindInsensitive(text, search);
}
