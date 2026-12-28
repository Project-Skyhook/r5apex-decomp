#include "tier0/platform.h"
// @decomp-flags /fp:precise

// Three (direction.xyz, half-extent) rows followed by the box center.
// Corner index bits select the positive side of each local axis.
// @decomp va=0x140f58e40 symbol=OrientedBox_GetCorners status=matched name=OrientedBox_GetCorners subsys=particles
extern "C" DECOMP_NOINLINE void OrientedBox_GetCorners(const float box[15], float corners[8][3])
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
