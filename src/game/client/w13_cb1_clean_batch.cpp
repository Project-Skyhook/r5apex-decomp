// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace W13CB1Clean
{

struct Vec3
{
    f32 x, y, z;
};

struct GroundPlaneState
{
    u8   pad_00[0x266C];
    Vec3 normal;
};

static FORCEINLINE f32 Dot(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// @decomp va=0x1408665a0 symbol=IsNotCeiling_1408665A0 status=matched name=sub_1408665a0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsNotCeiling_1408665A0(GroundPlaneState* self)
{
    Vec3 down = { 0.0f, 0.0f, -1.0f };
    return static_cast<f64>(Dot(self->normal, down)) > -0.999;
}

} // namespace W13CB1Clean
