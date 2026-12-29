// Shared math: rescales a 3D vector to a target length.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Vector3
{
    f32 x, y, z;
};

static FORCEINLINE f32 LengthSquared(const Vector3& value)
{
    return value.x * value.x + value.y * value.y + value.z * value.z;
}
}

// @decomp va=0x140a6eea0 symbol=SetVectorLength_140A6EEA0 status=cleaned name=SetVectorLength subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetVectorLength_140A6EEA0(Vector3* vector, f32 targetLength)
{
    Vector3& result = *vector;
    const f32 length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared(result))));
    if (length > 0.0f)
    {
        const f32 scale = targetLength / length;
        result.x *= scale;
        result.y *= scale;
        result.z *= scale;
    }
    else
    {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
    }

}
