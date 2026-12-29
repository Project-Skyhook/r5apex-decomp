// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine materialsystem: ClipPlane implementation.
#include "tier0/platform.h"

namespace RenderBounds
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
extern "C" Vector g_InvalidPosition_141F06DE0;

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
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

// @decomp va=0x140430300 symbol=ClipPlane_140430300 status=cleaned name=ClipPlane subsys=rendering
extern "C" DECOMP_NOINLINE bool ClipPlane_140430300(
    const Vector& normal, const Vector& origin, Vector& start, Vector& end, float tolerance)
{
    const Vector fromStart{start.x - origin.x, start.y - origin.y, start.z - origin.z};
    float a = Dot(normal, fromStart) + tolerance;
    const Vector fromEnd{end.x - origin.x, end.y - origin.y, end.z - origin.z};
    float b = Dot(normal, fromEnd) + tolerance;
    if (a >= 0)
    {
        if (!(b >= 0))
            Intersect(end, start, a, b);
    }
    else if (b >= 0)
        Intersect(start, end, b, a);
    else
    {
        start = g_InvalidPosition_141F06DE0;
        end = g_InvalidPosition_141F06DE0;
        return false;
    }
    return true;
}
}
