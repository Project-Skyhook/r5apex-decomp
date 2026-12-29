// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Ground plane ceiling normal check
// ---------------------------------------------------------------------------

namespace GroundPlaneChecks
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

// Returns true if the stored surface normal does not point straight down (ceiling).
// @decomp va=0x1408665a0 symbol=GroundPlane_IsNotCeiling status=cleaned name=GroundPlane::IsNotCeiling subsys=client_entities
extern "C" DECOMP_NOINLINE bool GroundPlane_IsNotCeiling(GroundPlaneState* self)
{
    Vec3 down = { 0.0f, 0.0f, -1.0f };
    return static_cast<f64>(Dot(self->normal, down)) > -0.999;
}

} // namespace GroundPlaneChecks
