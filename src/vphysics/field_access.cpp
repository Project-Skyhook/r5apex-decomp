// VPhysics comparator and field store helpers
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140572940 symbol=FieldOp_572940 status=cleaned name=VPhysics::CompareIntPtr subsys=physics
extern "C" DECOMP_NOINLINE int FieldOp_572940(int* a, int* b)
{
    return *a - *b;
}

// @decomp va=0x1405a8010 symbol=FieldOp_5A8010 status=cleaned name=VPhysics::StoreU64 subsys=physics
extern "C" DECOMP_NOINLINE void FieldOp_5A8010(void*, u64* out, u64 value)
{
    *out = value;
}
