// @decomp-flags /fp:precise
// Source Engine particle operator parameter clamping helpers.

#include "tier0/platform.h"

static FORCEINLINE s32 ClampInt(s32 v, s32 lo, s32 hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

static FORCEINLINE float ClampFloatRef(const float& v, const float& lo, const float& hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

// @decomp va=0x140aca070 symbol=C_OP_DistanceEmitter_vfunc_1 status=cleaned name=C_OP_DistanceEmitter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceEmitter_vfunc_1(u8* self)
{
    *reinterpret_cast<s32*>(self + 0x80) = ClampInt(*reinterpret_cast<s32*>(self + 0x80), 0, 2);
    *reinterpret_cast<s32*>(self + 0x7c) = ClampInt(*reinterpret_cast<s32*>(self + 0x7c), -1, 0x40);
    *reinterpret_cast<s32*>(self + 0x78) = ClampInt(*reinterpret_cast<s32*>(self + 0x78), -1, 0x40);
    *reinterpret_cast<float*>(self + 0x70) = ClampFloatRef(*reinterpret_cast<float*>(self + 0x70), 0.01f, 3.402823466e+38f);
    *reinterpret_cast<float*>(self + 0x84) = ClampFloatRef(*reinterpret_cast<float*>(self + 0x84), 0.0f, 3.402823466e+38f);
}
