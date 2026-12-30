// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct PlaneGeom
{
    byte pad00[0x3c];
    float bounds[6];
};
}

// @decomp va=0x140a81ba0 symbol=Plane_ComputeBounds_140A81BA0 status=cleaned name=dxPlane::computeAABB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Plane_ComputeBounds_140A81BA0(PlaneGeom* self)
{
    constexpr float limit = 999999.0f;
    self->bounds[0] = -limit;
    self->bounds[1] = limit;
    self->bounds[2] = -limit;
    self->bounds[3] = limit;
    self->bounds[4] = -limit;
    self->bounds[5] = limit;
}

// @decomp va=0x1405736e0 symbol=Hull_CompareAngles_1405736E0 status=cleaned name=Hull_CompareAngles subsys=physics
extern "C" DECOMP_NOINLINE s32 Hull_CompareAngles_1405736E0(const double* const* a, const double* const* b)
{
    return **a > **b ? 1 : -1;
}
