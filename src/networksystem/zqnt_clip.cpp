// @decomp-flags /fp:precise
// Clips a line segment against an axis-aligned bounding box with tolerance, returning hit interval info.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Interval
{
    float enter, leave;
    int side;
    bool inside;
};
static FORCEINLINE float Sign(float f)
{
    return _mm_cvtss_f32(_mm_or_ps(_mm_and_ps(_mm_set_ss(f), _mm_set_ss(-0.f)), _mm_set_ss(1.f)));
}
}

// @decomp va=0x1403194c0 symbol=ClipBox_1403194C0 status=cleaned name=ClipBox subsys=network
extern "C" DECOMP_NOINLINE bool ClipBox_1403194C0(const float* start, const float* delta, const float* mins, const float* maxs, float tolerance, Interval* hit)
{
    float enter = 0, enterScale = 1, leave = 1, leaveScale = 1;
    hit->side = -1;
    hit->inside = true;
    for (size_t i = 0; i < 3; ++i)
    {
        float lo = mins[int(i)] - start[int(i)];
        float hi = maxs[int(i)] - start[int(i)];
        float d = delta[int(i)];
        if (!d)
        {
            if (Sign(lo) == Sign(hi))
                return false;
            continue;
        }
        lo -= tolerance;
        hi += tolerance;
        if (d > 0)
        {
            if (lo * enterScale > d * enter)
            {
                enter = lo;
                enterScale = d;
                hit->side = int(i);
                hit->inside = false;
            }
            if (d * leave > hi * leaveScale)
            {
                leave = hi;
                leaveScale = d;
            }
        }
        else
        {
            if (d * enter > hi * enterScale)
            {
                enter = -hi;
                enterScale = -d;
                hit->side = int(i) + 3;
                hit->inside = false;
            }
            if (lo * leaveScale > d * leave)
            {
                leave = -lo;
                leaveScale = -d;
            }
        }
    }
    if (leaveScale * enter > enterScale * leave)
        return false;
    hit->enter = enter / enterScale;
    hit->leave = leave / leaveScale;
    return true;
}
