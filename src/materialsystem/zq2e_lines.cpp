// @decomp-flags /Ot
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include <xmmintrin.h>

namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};

static FORCEINLINE Vector Difference(const Vector& end, const Vector& start)
{
    Vector result;
    result.x = end.x - start.x;
    result.y = end.y - start.y;
    result.z = end.z - start.z;
    return result;
}

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return (a.y * b.y + a.x * b.x) + a.z * b.z;
}

static FORCEINLINE float MagnitudeBound(const Vector& vector)
{
    const float y = static_cast<float>(fabs(static_cast<double>(vector.y)));
    const float x = static_cast<float>(fabs(static_cast<double>(vector.x)));
    const float z = static_cast<float>(fabs(static_cast<double>(vector.z)));
    const float xy = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(y)));
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(xy), _mm_set_ss(z)));
}
}

// @decomp va=0x14042fb90 symbol=ClosestLineParameters_14042FB90 status=cleaned name=ClosestLineParameters subsys=rendering
extern "C" DECOMP_NOINLINE bool ClosestLineParameters_14042FB90(const Vector& startA, const Vector& endA,
    const Vector& startB, const Vector& endB, float* parameterA, float* parameterB)
{
    constexpr float tolerance = 1e-6f;
    Vector directionB;
    directionB.x = endB.x - startB.x;
    directionB.y = endB.y - startB.y;
    directionB.z = endB.z - startB.z;

    const Vector difference = Difference(startA, startB);
    if (tolerance > MagnitudeBound(directionB))
        return false;

    Vector directionA;
    directionA.x = endA.x - startA.x;
    directionA.y = endA.y - startA.y;
    directionA.z = endA.z - startA.z;

    if (tolerance > MagnitudeBound(directionA))
        return false;

    const float differenceB = Dot(directionB, difference);
    const float directionProduct = (directionA.x * directionB.x + directionA.y * directionB.y) + directionA.z * directionB.z;
    const float squareB = Dot(directionB, directionB);
    const float squareA = Dot(directionA, directionA);
    const float determinant = squareA * squareB - directionProduct * directionProduct;
    if (tolerance > static_cast<float>(fabs(static_cast<double>(determinant))))
        return false;

    const float differenceA = Dot(directionA, difference);
    const float a = (directionProduct * differenceB - differenceA * squareB) / determinant;
    *parameterA = a;
    *parameterB = (a * directionProduct + differenceB) / squareB;
    return true;
}
