// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"

// Three local axes and half-extents followed by the box center.
static DECOMP_NOINLINE void OrientedBox_GetCorners(const float box[15], float corners[8][3])
{
    corners[0][0] = box[12] - box[0] * box[3] - box[4] * box[7] - box[8] * box[11];
    corners[0][1] = box[13] - box[1] * box[3] - box[5] * box[7] - box[9] * box[11];
    corners[0][2] = box[14] - box[2] * box[3] - box[6] * box[7] - box[10] * box[11];

    corners[1][0] = box[12] + box[0] * box[3] - box[4] * box[7] - box[8] * box[11];
    corners[1][1] = box[13] + box[1] * box[3] - box[5] * box[7] - box[9] * box[11];
    corners[1][2] = box[14] + box[2] * box[3] - box[6] * box[7] - box[10] * box[11];

    corners[2][0] = box[12] - box[0] * box[3] + box[4] * box[7] - box[8] * box[11];
    corners[2][1] = box[13] - box[1] * box[3] + box[5] * box[7] - box[9] * box[11];
    corners[2][2] = box[14] - box[2] * box[3] + box[6] * box[7] - box[10] * box[11];

    corners[3][0] = box[12] + box[0] * box[3] + box[4] * box[7] - box[8] * box[11];
    corners[3][1] = box[13] + box[1] * box[3] + box[5] * box[7] - box[9] * box[11];
    corners[3][2] = box[14] + box[2] * box[3] + box[6] * box[7] - box[10] * box[11];

    corners[4][0] = box[12] - box[0] * box[3] - box[4] * box[7] + box[8] * box[11];
    corners[4][1] = box[13] - box[1] * box[3] - box[5] * box[7] + box[9] * box[11];
    corners[4][2] = box[14] - box[2] * box[3] - box[6] * box[7] + box[10] * box[11];

    corners[5][0] = box[12] + box[0] * box[3] - box[4] * box[7] + box[8] * box[11];
    corners[5][1] = box[13] + box[1] * box[3] - box[5] * box[7] + box[9] * box[11];
    corners[5][2] = box[14] + box[2] * box[3] - box[6] * box[7] + box[10] * box[11];

    corners[6][0] = box[12] - box[0] * box[3] + box[4] * box[7] + box[8] * box[11];
    corners[6][1] = box[13] - box[1] * box[3] + box[5] * box[7] + box[9] * box[11];
    corners[6][2] = box[14] - box[2] * box[3] + box[6] * box[7] + box[10] * box[11];

    corners[7][0] = box[12] + box[0] * box[3] + box[4] * box[7] + box[8] * box[11];
    corners[7][1] = box[13] + box[1] * box[3] + box[5] * box[7] + box[9] * box[11];
    corners[7][2] = box[14] + box[2] * box[3] + box[6] * box[7] + box[10] * box[11];
}

static DECOMP_NOINLINE void AddPointToBoundsLB2(float* bounds, const float* pt)
{
    if (bounds[0] > pt[0]) bounds[0] = pt[0];
    if (pt[0] > bounds[3]) bounds[3] = pt[0];
    if (bounds[1] > pt[1]) bounds[1] = pt[1];
    if (pt[1] > bounds[4]) bounds[4] = pt[1];
    if (bounds[2] > pt[2]) bounds[2] = pt[2];
    if (pt[2] > bounds[5]) bounds[5] = pt[2];
}


// @decomp va=0x140f592f0 symbol=OrientedBox_GetBounds_140F592F0 linkage=internal caller=Bounds_ExpandSigned_140F593F0 status=cleaned name=OrientedBox_GetBounds subsys=particles
DECOMP_NOINLINE void OrientedBox_GetBounds_140F592F0(const float box[15], float bounds[6])
{
    bounds[0] = bounds[1] = bounds[2] = 1.e37f;
    bounds[3] = bounds[4] = bounds[5] = -1.e37f;
    float corners[8][3];
    OrientedBox_GetCorners(box, corners);
    AddPointToBoundsLB2(bounds, corners[0]);
    AddPointToBoundsLB2(bounds, corners[1]);
    AddPointToBoundsLB2(bounds, corners[2]);
    AddPointToBoundsLB2(bounds, corners[3]);
    AddPointToBoundsLB2(bounds, corners[4]);
    AddPointToBoundsLB2(bounds, corners[5]);
    AddPointToBoundsLB2(bounds, corners[6]);
    AddPointToBoundsLB2(bounds, corners[7]);
    static_cast<volatile float&>(bounds[0]) -= 0.05f;
    static_cast<volatile float&>(bounds[1]) -= 0.05f;
    static_cast<volatile float&>(bounds[2]) -= 0.05f;
    static_cast<volatile float&>(bounds[3]) += 0.05f;
    static_cast<volatile float&>(bounds[4]) += 0.05f;
    static_cast<volatile float&>(bounds[5]) += 0.05f;
}

// @decomp va=0x140f593f0 symbol=Bounds_ExpandSigned_140F593F0 status=cleaned name=Bounds_ExpandSigned subsys=particles
extern "C" DECOMP_NOINLINE void Bounds_ExpandSigned_140F593F0(
    const float* oriented, float* box, void*, float dx, float dy, float dz)
{
    OrientedBox_GetBounds_140F592F0(oriented, box);
    if (dx > 0.0f)
        box[3] += dx;
    else
        box[0] += dx;
    if (dy > 0.0f)
        box[4] += dy;
    else
        box[1] += dy;
    if (dz > 0.0f)
        box[5] += dz;
    else
        box[2] += dz;
}
