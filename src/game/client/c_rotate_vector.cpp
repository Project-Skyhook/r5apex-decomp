#include <intrin.h>
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>

extern "C" void Rotate_14042AFD0(const Vector&, const Vector&, float, Vector&);
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x1408b25e0 symbol=RotateAroundAxis_1408B25E0 status=cleaned name=RotateAroundAxis subsys=client_entities
extern "C" DECOMP_NOINLINE Vector RotateAroundAxis_1408B25E0(const Vector& point, const Vector& axis, float degrees)
{
    float lengthSquared = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (!(float(fabs(double(lengthSquared - 1.0f))) < 0.01f))
    {
        Warning_1408DDB70("rotationAxis is not normalized. Length of %.2f", _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared))));
        return point;
    }
    Vector result;
    Rotate_14042AFD0(point, axis, degrees * 0.017453292f, result);
    return result;
}
