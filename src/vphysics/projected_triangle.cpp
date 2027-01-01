// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <cmath>

namespace ProjectedTriangle
{
struct Point
{
    float xyz[3];
};

// Each vertex stores one component of the normal in its fourth lane.
struct Triangle
{
    float a[3], normalX;
    float b[3], normalY;
    float c[3], normalZ;
};
static_assert(sizeof(Triangle) == 48, "Triangle stride");
}

// @decomp va=0x140f58430 symbol=ContainsProjectedPoint_140F58430 status=cleaned name=ContainsProjectedPoint subsys=physics
extern "C" DECOMP_NOINLINE bool ContainsProjectedPoint_140F58430(const ProjectedTriangle::Triangle* triangle, const ProjectedTriangle::Point* point)
{
    const float nx = static_cast<float>(std::fabs(static_cast<double>(triangle->normalX)));
    const float ny = static_cast<float>(std::fabs(static_cast<double>(triangle->normalY)));
    const double nz = std::fabs(static_cast<double>(triangle->normalZ));

    // Drop the dominant normal axis before computing barycentric coordinates.
    float px, bx, cx;
    float py, by, cy;
    if (nx > ny)
    {
        if (nx > static_cast<float>(nz))
        {
            const float ay = triangle->a[1];
            const float az = triangle->a[2];
            px = point->xyz[1] - ay;
            bx = triangle->b[1] - ay;
            cx = triangle->c[1] - ay;
            py = point->xyz[2] - az;
            by = triangle->b[2] - az;
            cy = triangle->c[2] - az;
        }
        else
        {
            const float ax = triangle->a[0];
            const float ay = triangle->a[1];
            px = point->xyz[0] - ax;
            bx = triangle->b[0] - ax;
            cx = triangle->c[0] - ax;
            py = point->xyz[1] - ay;
            by = triangle->b[1] - ay;
            cy = triangle->c[1] - ay;
        }
    }
    else
    {
        const float ax = triangle->a[0];
        px = point->xyz[0] - ax;
        bx = triangle->b[0] - ax;
        cx = triangle->c[0] - ax;
        float a, p, b, c;
        if (ny > static_cast<float>(nz))
        {
            a = triangle->a[2];
            p = point->xyz[2];
            b = triangle->b[2];
            c = triangle->c[2];
        }
        else
        {
            a = triangle->a[1];
            p = point->xyz[1];
            b = triangle->b[1];
            c = triangle->c[1];
        }
        cy = c - a;
        by = b - a;
        py = p - a;
    }

    const float det = cy * bx - by * cx;
    if (det == 0.0f)
        return false;

    const float invDet = 1.0f / det;
    const float u = (cy * px - py * cx) * invDet;
    if (!(u >= 0.0f))
        return false;
    const float v = (py * bx - by * px) * invDet;
    if (!(v >= 0.0f))
        return false;
    return (1.0f - u) - v >= 0.0f;
}
