#include "tier0/platform.h"
#include <malloc.h>

// @decomp va=0x14045baa0 symbol=JT_GetStackPointer status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE size_t JT_GetStackPointer()
{
    return reinterpret_cast<size_t>(_alloca(1));
}
