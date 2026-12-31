// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"
#include <math.h>
#include <intrin.h>

namespace
{
struct Ray
{
    float start[4];
    Vector delta;
    byte reserved[20];
    Vector extent;
    byte pad[32];
    bool isRay;
};
}

// @decomp va=0x140318670 symbol=RayTolerance_140318670 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE float RayTolerance_140318670(const Ray* ray)
{
    if (ray->isRay)
        return 0.0002f;
    const Vector& d = ray->delta;
    const Vector& e = ray->extent;
    float x = d.x;
    float y = d.y;
    float z = d.z;
    float projection = float(fabs(double(y * e.y))) + float(fabs(double(x * e.x))) + float(fabs(double(z * e.z)));
    const float lengthSq = y * y + x * x + z * z;
    const float inv = 1.0f / (1.0f > lengthSq ? 1.0f : lengthSq);
    return projection * inv + 0.001f;
}
