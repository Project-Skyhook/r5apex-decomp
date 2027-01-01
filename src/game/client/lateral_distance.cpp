// @decomp-flags /favor:AMD64
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>

// @decomp va=0x14086bd70 symbol=LateralDistance_14086BD70 status=cleaned name=LateralDistance subsys=client_entities
extern "C" DECOMP_NOINLINE float LateralDistance_14086BD70(const Vector& axis, const Vector& start, const Vector& end)
{
    float x = end.x - start.x;
    union { float y; u32 yBits; };
    y = end.y - start.y;
    float z = end.z - start.z;
    union { float dirz; u32 axisZBits; };
    dirz = axis.z;
    float dot = axis.y * y + x * axis.x + dirz * z;
    x -= axis.x * dot;
    y -= axis.y * dot;
    z -= dirz * dot;
    float ax = float(fabs(double(x)));
    float ay = float(fabs(double(y)));
    float az = float(fabs(double(z)));
    // Take the largest absolute component perpendicular to the axis.
    float largest = ax > ay ? (ax > az ? x : z) : (ay > az ? y : z);
    return float(fabs(double(largest)));
}
