#include "tier0/platform.h"
#include <string.h>

// @decomp va=0x140e42280 size=41 symbol=CompareStringKeys_140E42280 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CompareStringKeys_140E42280(const char* const* a, const char* const* b)
{
    return strcmp(*a, *b) == 0;
}
