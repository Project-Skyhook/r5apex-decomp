// Server clip to bounds.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"

namespace WorldBounds
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
extern "C" Vector g_invalid_141F06DE0;

static FORCEINLINE float Distance(const Vector& normal, const Vector& origin, const Vector& point)
{
    return (point.x - origin.x) * normal.x + (point.y - origin.y) * normal.y + (point.z - origin.z) * normal.z;
}

static FORCEINLINE void Intersect(Vector& destination, const Vector& source, float a, float b)
{
    float inverse = 1.0f / (a - b);
    Vector result;
    result.x = source.x + (destination.x - source.x) * a * inverse;
    result.y = source.y + (destination.y - source.y) * a * inverse;
    result.z = source.z + (destination.z - source.z) * a * inverse;
    destination = result;
}

static DECOMP_NOINLINE bool ClipPlane_140430300(
    const Vector& normal, const Vector& origin, Vector& start, Vector& end, float tolerance)
{
    float a = Distance(normal, origin, start) + tolerance;
    float b = Distance(normal, origin, end) + tolerance;
    if (a >= 0)
    {
        if (!(b >= 0))
            Intersect(end, start, a, b);
    }
    else if (b >= 0)
        Intersect(start, end, b, a);
    else
    {
        start = g_invalid_141F06DE0;
        end = g_invalid_141F06DE0;
        return false;
    }
    return true;
}
}
using namespace WorldBounds;

// @decomp va=0x140c425d0 symbol=ClipToBounds_140C425D0 status=cleaned name=ClipToBounds subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ClipToBounds_140C425D0(Vector& start, Vector& end, float low, float high)
{
    if ((start.x < low) | (start.y < low) | (start.z < low) |
        (end.x < low) | (end.y < low) | (end.z < low) |
        (start.x > high) | (start.y > high) | (start.z > high) |
        (end.x > high) | (end.y > high) | (end.z > high))
    {
        Vector mins{low, low, low}, maxs{high, high, high};
        ClipPlane_140430300({1, 0, 0}, mins, start, end, 0);
        ClipPlane_140430300({0, 1, 0}, mins, start, end, 0);
        ClipPlane_140430300({0, 0, 1}, mins, start, end, 0);
        ClipPlane_140430300({-1, 0, 0}, maxs, start, end, 0);
        ClipPlane_140430300({0, -1, 0}, maxs, start, end, 0);
        ClipPlane_140430300({0, 0, -1}, maxs, start, end, 0);
        if (g_invalid_141F06DE0.x == start.x && g_invalid_141F06DE0.y == start.y && g_invalid_141F06DE0.z == start.z)
            return false;
    }
    return true;
}
