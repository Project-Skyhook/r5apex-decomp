// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/line_projection.h"
#include <intrin.h>

static DECOMP_NOINLINE float CalcLineParam_14042F970(const Vector* pPt, const Vector* pA, const Vector* pB, volatile Vector* pDir)
{
    return MathLib::LineParameter(pPt, pA, pB, pDir);
}

// @decomp va=0x14042fa30 symbol=DistanceToLine_14042FA30 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE float DistanceToLine_14042FA30(const Vector* point, const Vector* start, const Vector* end)
{
    Vector direction;
    float t = CalcLineParam_14042F970(point, start, end, &direction);
    const volatile Vector& dir = direction;
    float px = point->x;
    float py = point->y;
    float x = t * dir.x;
    float y = t * dir.y;
    float z = direction.z * t;
    float cx = x + start->x;
    float cy = y + start->y;
    float cz = z + start->z;
    float dx = px - cx;
    float dy = py - cy;
    float dz = point->z - cz;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz)));
}
