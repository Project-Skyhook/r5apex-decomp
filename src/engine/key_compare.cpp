#include "tier0/platform.h"

// @decomp va=0x1402194d0 symbol=Compare_1402194D0 status=cleaned name=LessUnsigned64 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Compare_1402194D0(const void* left, const void* right)
{
    return *static_cast<const u64*>(left) < *static_cast<const u64*>(right);
}
