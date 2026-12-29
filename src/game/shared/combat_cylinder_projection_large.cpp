// @decomp-flags /fp:precise
// Source Engine: Projects a cylinder primitive onto a query axis.
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Cylinder
{
    Vector* center;
    float* rotation;
    float halfLength;
    float radius;
};
}

// @decomp va=0x140a918f0 symbol=Cylinder_Project_140A918F0 status=cleaned name=Cylinder_Project subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Cylinder_Project_140A918F0(const Cylinder* cylinder, const Vector& direction,
                                                       float* __restrict lower, float* __restrict upper)
{
    const float* axis = cylinder->rotation;
    float x = direction.x;
    float y = direction.y;
    float z = direction.z;
    const float dot = x*axis[1] + y*axis[5] + z*axis[9];
    const float axial = float(fabs(double(dot))) * cylinder->halfLength;
    const float radialSq = 1.0f - dot*dot;
    const float radial = sqrtf(radialSq > 0.0f ? radialSq : 0.0f) * cylinder->radius;
    const Vector& c = *cylinder->center;
    const float center = x*c.x + y*c.y + z*c.z;
    const float minimum = center - radial - axial;
    const float maximum = center + radial + axial;
    *lower = minimum;
    *upper = maximum;
}
