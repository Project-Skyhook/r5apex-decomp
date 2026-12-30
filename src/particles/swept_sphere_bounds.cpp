// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"

namespace
{
static FORCEINLINE void CopyPosition(Vector& dest, const Vector& pos)
{
    dest.x = pos.x;
    dest.y = pos.y;
    dest.z = pos.z;
}
struct Sphere
{
    Vector center;
    float radius;
};
struct Bounds
{
    Vector mins;
    Vector maxs;
};
}

// @decomp va=0x140f58610 symbol=ComputeSweptSphereBounds status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ComputeSweptSphereBounds(const Sphere* sphere, Bounds* out, float dt, float vx, float vy, float vz)
{
    const Vector pos{sphere->center.x, sphere->center.y, sphere->center.z};
    CopyPosition(out->maxs, pos);
    CopyPosition(out->mins, pos);
    if (dt > 0.0f)
    {
        const float ex = sphere->center.x + dt * vx;
        const float ey = sphere->center.y + dt * vy;
        const float ez = sphere->center.z + dt * vz;
        if (ex < out->mins.x)
            out->mins.x = ex;
        if (ex > out->maxs.x)
            out->maxs.x = ex;
        if (ey < out->mins.y)
            out->mins.y = ey;
        if (ey > out->maxs.y)
            out->maxs.y = ey;
        if (ez < out->mins.z)
            out->mins.z = ez;
        if (ez > out->maxs.z)
            out->maxs.z = ez;
    }
    const float radius = sphere->radius + 0.05f;
    out->mins.x -= radius;
    out->mins.y -= radius;
    out->mins.z -= radius;
    out->maxs.x += radius;
    out->maxs.y += radius;
    out->maxs.z += radius;
}
