// @decomp-flags /fp:precise
// Source Engine: Classifies a point against convex hull planes for combat queries.
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>
#include <float.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Plane
{
    Vector normal;
    float distance;
    int flags;
};

struct Hull
{
    u8 pad[8];
    int count;
    u8 pad_C[0x28];
    Plane planes[1];
};
}

// @decomp va=0x140a7efc0 symbol=Convex_ClassifyPoint_140A7EFC0 status=cleaned name=Convex_ClassifyPoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Convex_ClassifyPoint_140A7EFC0(const Hull* hull, const Vector& point)
{
    const float y = point.y;
    const Plane* plane = hull->planes;
    int count = hull->count;
    const float x = point.x;
    const float z = point.z;
    const float radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    const float threshold = (radius * FLT_EPSILON + 0.0001f) * 1600.0f;
    const float epsilon = 0.01f > threshold ? 0.01f : threshold;

    int result = -1;
    do
    {
        const Vector& n = plane->normal;
        const float d = x*n.x + y*n.y + z*n.z - plane->distance;
        if (d > epsilon)
            return 1;
        if (d > -epsilon)
            result = 0;
        ++plane;
    } while (--count);
    return result;
}
