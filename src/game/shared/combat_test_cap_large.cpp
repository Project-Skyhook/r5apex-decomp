// @decomp-flags /fp:precise
// Source Engine: Tests point penetration against a cylinder end cap.
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Cylinder
{
    u8 pad[0x18];
    Vector* center;
    float* rotation;
    u8 pad28[8];
    float radiusSquared;
    u8 pad34[12];
    float distance;
    u8 pad44[0x28];
    Vector normal;
};
}

// @decomp va=0x140a94bd0 symbol=Cylinder_TestCap_140A94BD0 status=cleaned name=Cylinder_TestCap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Cylinder_TestCap_140A94BD0(float* depth, const Vector& point, const Cylinder* cylinder)
{
    float x = point.x;
    float y = point.y;
    float z = point.z;
    const Vector& n = cylinder->normal;
    *depth = cylinder->distance - (x*n.x + y*n.y + z*n.z);
    if (*depth <= FLT_EPSILON)
        return false;

    x -= cylinder->center->x;
    y -= cylinder->center->y;
    z -= cylinder->center->z;

    const float* axis = cylinder->rotation;
    const float projection = x*axis[1] + y*axis[5] + z*axis[9];
    x -= axis[1] * projection;
    y -= axis[5] * projection;
    z -= axis[9] * projection;
    return x*x + y*y + z*z < cylinder->radiusSquared;
}
