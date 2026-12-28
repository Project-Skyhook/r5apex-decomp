#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1410524f0 symbol=FieldOp_10524F0 status=matched name=sub_1410524f0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u64* FieldOp_10524F0(void*, u64* out, u64 value)
{
    *out = value;
    return out;
}

// @decomp va=0x141068aa0 symbol=FieldOp_1068AA0 status=matched name=sub_141068aa0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool FieldOp_1068AA0(u32* p)
{
    return *p - 1 > 1;
}
