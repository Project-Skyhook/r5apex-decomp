// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <xmmintrin.h>

namespace
{
struct CollisionProperty
{
    byte pad[0x10];
    Vector mins;
    Vector maxs;
};
}

// @decomp va=0x140b734e0 symbol=CollisionProperty_Radius2D status=cleaned name=CCollisionProperty::BoundingRadius2D subsys=particles
extern "C" DECOMP_NOINLINE float CollisionProperty_Radius2D(const CollisionProperty* self)
{
    const float x = self->maxs.x - self->mins.x;
    const float y = self->maxs.y - self->mins.y;
    const float d2 = y * y + x * x + 0.0f;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(d2))) * 0.5f;
}
