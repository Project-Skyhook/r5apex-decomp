// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/line_projection.h"
#include <intrin.h>

namespace SpawnRadius
{

struct Variable
{
    byte pad[0x48];
    Variable* parent;
    byte unused[0x18];
    float value;
};
extern "C" Variable* outer_14131B870[];
extern "C" Variable* inner_14131B980[];
extern "C" float SegmentDistanceSquared2D_14042FAB0(const Vector*, const Vector*, const Vector*, float*);

static DECOMP_NOINLINE float CalcLineParam_14042F970(const Vector* pPt, const Vector* pA, const Vector* pB, volatile Vector* pDir)
{
    return MathLib::LineParameter(pPt, pA, pB, pDir);
}

static FORCEINLINE void Score(int index, float distance, float* values)
{
    float outer = outer_14131B870[index]->parent->value;
    if (distance < outer * outer)
    {
        float inner = inner_14131B980[index]->parent->value;
        float score = _mm_cvtss_f32(_mm_load_ss(&values[index]));
        if (distance < inner * inner)
            values[index] = score + 1.f;
        else
            values[index] = score + (outer - _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distance)))) / (outer - inner);
    }
}
}
using namespace SpawnRadius;

// @decomp va=0x140e16b00 size=451 symbol=RateSpawnSegment_140E16B00 status=cleaned name=RateSpawnSegment subsys=server_and_world
extern "C" DECOMP_NOINLINE void RateSpawnSegment_140E16B00(int index, const Vector* point, const Vector* start, const Vector* end, float* scores, float* nearest)
{
    Vector direction;
    float t = CalcLineParam_14042F970(point, start, end, &direction);
    t = t < 0 ? 0 : (t > 1 ? 1 : t);
    const volatile Vector& dir = direction;
    float px = point->x;
    float x = t * dir.x;
    float y = t * dir.y;
    Vector closest;
    closest.x = x + start->x;
    closest.y = y + start->y;
    closest.z = direction.z * t + start->z;
    float dx = px - closest.x;
    float dy = point->y - closest.y;
    float dz = point->z - closest.z;
    float distance = dy * dy + dx * dx + dz * dz;
    float planar = u32(index) > 1 ? distance : SegmentDistanceSquared2D_14042FAB0(point, start, end, nullptr);
    Score(index, distance, scores);
    Score(index + 3, planar, scores);
    if (nearest[index] > distance)
        nearest[index] = distance;
}
