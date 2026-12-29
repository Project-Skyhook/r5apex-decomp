// Server AI navigation height adjustment helper.
#include "tier0/platform.h"
namespace NavProjection
{
struct Vector
{
    float x, y, z;
    float Dot(const Vector& b) const { return x * b.x + y * b.y + z * b.z; }
    Vector operator*(float s) const { return {x * s, y * s, z * s}; }
    void operator+=(const Vector& v) { x += v.x; y += v.y; z += v.z; }
    void operator-=(const Vector& v) { x -= v.x; y -= v.y; z -= v.z; }
};
}
using namespace NavProjection;

// @decomp va=0x140f05840 symbol=AI_AdjustHeight_140F05840 status=cleaned name=AI_AdjustHeight subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjustHeight_140F05840(Vector& origin, const Vector& point, const Vector& normal)
{
    origin -= normal * normal.Dot(origin);
    origin += normal * normal.Dot(point);
}

