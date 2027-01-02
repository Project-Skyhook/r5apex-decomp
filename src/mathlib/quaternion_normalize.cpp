// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Quaternion
{
    float x, y, z, w;
};
}

// @decomp va=0x14042e090 symbol=QuaternionNormalize_14042E090 status=cleaned name=sub_14042e090 subsys=rendering
extern "C" DECOMP_NOINLINE float QuaternionNormalize_14042E090(Quaternion& q)
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared == 0.0f)
        return lengthSquared;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared)));
    const float scale = 1.0f / length;
    volatile Quaternion& out = q;
    out.w = q.w * scale;
    out.z *= scale;
    out.y *= scale;
    out.x *= scale;
    return length;
}
