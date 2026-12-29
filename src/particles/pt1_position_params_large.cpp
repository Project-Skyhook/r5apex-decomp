// Source Engine particles: C_OP_SetControlPointPositions::vfunc_1 (SetControlPointPositions_InitParams) implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Point
{
    int index;
    int parent;
    float offset[3];
};

struct SetControlPointPositions
{
    byte base[0x70];
    Point points[4];
    int flags;
    int reference;
};

static FORCEINLINE int ClampPoint(int point, int minimum)
{
    if (point <= 63)
    {
        if (point < minimum)
        {
            _ReadWriteBarrier();
            return minimum;
        }
        return point;
    }
    return 63;
}

static FORCEINLINE void Clamp(Point& p)
{
    p.index = ClampPoint(p.index, -1);
    p.parent = ClampPoint(p.parent, 0);
}
}

// @decomp va=0x140ad8690 symbol=SetControlPointPositions_InitParams_140AD8690 status=cleaned name=C_OP_SetControlPointPositions::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void SetControlPointPositions_InitParams_140AD8690(SetControlPointPositions* op)
{
    Clamp(op->points[0]);
    Clamp(op->points[1]);
    Clamp(op->points[2]);
    Point& last = op->points[3];
    int index = last.index;
    int clamped = -1;
    if (index <= 63)
    {
        if (index >= -1)
        {
            _ReadWriteBarrier();
            clamped = index;
        }
    }
    else
        clamped = 63;
    last.index = clamped;
    last.parent = ClampPoint(last.parent, 0);
    op->reference = ClampPoint(op->reference, 0);
}
