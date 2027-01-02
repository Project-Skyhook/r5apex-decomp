#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PathInitializer
{
    byte reserved[0x7c];
    s32 firstPoint;
    s32 lastPoint;
};
}

// @decomp va=0x140ab83b0 size=60 status=cleaned symbol=CreateAlongPath_GetReadControlPointMask_140AB83B0
extern "C" DECOMP_NOINLINE u64 CreateAlongPath_GetReadControlPointMask_140AB83B0(const PathInitializer* self)
{
    s32 hiVal = self->lastPoint;
    s32 loVal = IndexOps::ThroughCarry(self->firstPoint);
    s32 maxVal = (loVal < hiVal) ? hiVal : loVal;
    maxVal = IndexOps::ThroughSimd(maxVal);
    u64 upper = __ll_lshift(1ULL, u32(maxVal) + 1u) - 1ULL;
    s32 minVal = (loVal < hiVal) ? loVal : hiVal;
    u64 lower = ~(__ll_lshift(1ULL, static_cast<u8>(minVal)) - 1ULL);
    return upper & lower;
}
