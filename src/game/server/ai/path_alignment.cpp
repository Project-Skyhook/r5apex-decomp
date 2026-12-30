// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"
#include <intrin.h>
#include <xmmintrin.h>

namespace
{
using Point = Vector;
struct Actor
{
    byte header[0x230];
    unsigned flags;
    byte pad[0x450 - 0x234];
    Point origin;
};
struct Path
{
    byte header[0x10];
    const Point* destination;
};
struct Navigator
{
    byte header[8];
    Actor* actor;
    byte pad[0x40 - 0x10];
    Path* path;
};

extern "C" void RefreshActorCoordinates_140D00790(Actor*);
}

// @decomp va=0x140f159c0 symbol=IsPointAlignedWithPath_140F159C0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsPointAlignedWithPath_140F159C0(const Navigator* navigator, const Point* point)
{
    Actor* actor = navigator->actor;
    if (static_cast<u8>(actor->flags >> 11) & 1)
        RefreshActorCoordinates_140D00790(actor);

    const float x = actor->origin.x;
    const float offsetX = point->x - x;
    const float y = actor->origin.y;
    const float offsetY = point->y - y;
    const Point* goal = navigator->path->destination;
    const float goalX = goal->x - x;
    const float goalY = goal->y - y;
    const float lengthSquared = goalY * goalY + goalX * goalX;
    const __m128 length = _mm_set_ss(lengthSquared);
    if (_mm_movemask_ps(_mm_cmpeq_ss(length, _mm_setzero_ps())) & 1)
        return false;

    const float approx = _mm_cvtss_f32(_mm_rsqrt_ss(length));
    const float inv = (3.0f - (approx * lengthSquared) * approx) * (approx * 0.5f);
    const float projection = (goalY * offsetY + goalX * offsetX) * inv;
    return projection * projection > (offsetY * offsetY + offsetX * offsetX) * 0.5867559313774109f;
}
