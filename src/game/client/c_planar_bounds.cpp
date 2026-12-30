// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <cmath>
#include <intrin.h>

namespace
{
struct Collision
{
    byte pad[16];
    Vector mins, maxs;
    byte gap[0x44 - 0x28];
    float radius;
};
struct Entity
{
    byte pad[0x458];
    Collision collision;
    byte gap[0xa00 - 0x4a0];
    Vector2D size;
};
extern "C" void CollisionChanged_1407F12F0(Collision*);
}

// @decomp va=0x1406e2ae0 symbol=UpdatePlanarBounds_1406E2AE0 status=cleaned name=UpdatePlanarBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePlanarBounds_1406E2AE0(Entity* self)
{
    Vector mins = {0, 0, -0.1f};
    Vector maxs = {0, 0, 0.1f};
    if (self->size.x > 0)
        maxs.x = self->size.x;
    else
        mins.x = self->size.x;
    if (self->size.y > 0)
        maxs.y = self->size.y;
    else
        mins.y = self->size.y;
    Collision& c = self->collision;
    if (mins.x != c.mins.x || mins.y != c.mins.y || mins.z != c.mins.z ||
        maxs.x != c.maxs.x || maxs.y != c.maxs.y || maxs.z != c.maxs.z)
    {
        c.mins.x = mins.x;
        c.mins.y = mins.y;
        c.mins.z = mins.z;
        _ReadWriteBarrier();
        c.maxs.x = maxs.x;
        c.maxs.y = maxs.y;
        c.maxs.z = maxs.z;
        float x = maxs.x - mins.x;
        float y = maxs.y - mins.y;
        float z = maxs.z - mins.z;
        c.radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z))) * 0.5f;
        CollisionChanged_1407F12F0(&c);
    }
}
