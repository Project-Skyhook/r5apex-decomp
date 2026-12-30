#include "mathlib/vector.h"

namespace
{
struct Plane4
{
    float nx;
    float ny;
    float nz;
    float halfExtent;
};

struct CollisionBox
{
    Plane4 planes[3];
    Vector   center;
};
}

// @decomp va=0x140f59d80 symbol=SCollisionBox_containsPoint status=cleaned name=SCollisionBox::containsPoint subsys=particles
extern "C" DECOMP_NOINLINE s32 SCollisionBox_containsPoint(const CollisionBox* self, const Vector* pt)
{
    s32 result = -1;
    const Plane4* p = self->planes;
    for (s32 left = 3; left; --left, ++p)
    {
        const float cd = p->nx * self->center.x + p->ny * self->center.y + p->nz * self->center.z;
        const float pd = p->nx * pt->x + p->ny * pt->y + p->nz * pt->z;
        const float maxD = p->halfExtent + cd;
        const float minD = cd - p->halfExtent;
        if (pd > maxD + 0.07f || minD - 0.07f > pd)
        {
            result = 1;
            break;
        }
        if (pd > maxD - 0.07f)
            result = 0;
        if (minD + 0.07f > pd)
            result = 0;
    }
    return result;
}
