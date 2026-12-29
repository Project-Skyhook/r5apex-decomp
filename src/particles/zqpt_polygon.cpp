// Particles: tests whether a point lies inside a 2D polygon.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
}

// @decomp va=0x140f435f0 symbol=PointInPolygon_140F435F0 status=cleaned name=PointInPolygon subsys=particles
extern "C" DECOMP_NOINLINE bool PointInPolygon_140F435F0(const Vector& point, const Vector* vertices, int count)
{
    bool inside = false;
    for (int i = 0, j = count - 1; i < count; j = i++)
    {
        const Vector& a = vertices[i];
        const Vector& b = vertices[j];
        if ((a.y > point.y) != (b.y > point.y) &&
            point.x < (b.x - a.x) * (point.y - a.y) / (b.y - a.y) + a.x)
            inside = !inside;
    }
    return inside;
}
