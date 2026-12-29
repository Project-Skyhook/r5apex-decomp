// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientTriangleEdges
{
struct Point { float x,y,z,w; };
struct Triangle
{
    Point a,b,c;
    unsigned flags;
};

FORCEINLINE bool NearZero(float value)
{
    return float(fabs(double(value))) <= 1.1920928955078125e-7f;
}
// @decomp va=0x140a707c0 symbol=CheckTriangleEdge_140A707C0 status=cleaned name=CheckTriangleEdge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CheckTriangleEdge_140A707C0(const Triangle& tri, float u, float v)
{
    unsigned flags = tri.flags;
    if (!(flags & 1) && NearZero(v))
    {
        if ((flags & 8) && NearZero(u))
            return false;
        if ((flags & 16) && NearZero(u-1.f))
            return false;
        if (tri.b.x != tri.a.x)
            return tri.a.x >= tri.b.x;
        if (tri.b.y != tri.a.y)
            return tri.a.y >= tri.b.y;
        if (tri.b.z != tri.a.z)
            return tri.a.z >= tri.b.z;
        return false;
    }
    if (!(flags & 4) && NearZero(u))
    {
        if ((flags & 8) && NearZero(v))
            return false;
        if ((flags & 32) && NearZero(v-1.f))
            return false;
        if (tri.b.x != tri.a.x)
            return tri.c.x >= tri.a.x;
        if (tri.a.y != tri.c.y)
            return tri.c.y >= tri.a.y;
        if (tri.a.z != tri.c.z)
            return tri.c.z >= tri.a.z;
        return false;
    }
    if (!(flags & 2) && NearZero(u+v-1.f))
    {
        if ((flags & 16) && NearZero(v))
            return false;
        if ((flags & 32) && NearZero(u))
            return false;
        if (tri.c.x != tri.b.x)
            return tri.b.x >= tri.c.x;
        if (tri.c.y != tri.b.y)
            return tri.b.y >= tri.c.y;
        if (tri.c.z != tri.b.z)
            return tri.b.z >= tri.c.z;
        return false;
    }
    return false;
}
}
