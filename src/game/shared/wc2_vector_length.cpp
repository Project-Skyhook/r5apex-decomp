// Source Engine game/shared: NormalizeVector implementation.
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

// @decomp va=0x140a6ee20 symbol=NormalizeVector_140A6EE20 status=cleaned name=NormalizeVector subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 NormalizeVector_140A6EE20(Vector3* vector)
{
    const f32 length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared(*vector))));
    if (length > 0.0f)
    {
        const f32 scale = 1.0f / length;
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
    else
    {
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
    }
    return length;
}


