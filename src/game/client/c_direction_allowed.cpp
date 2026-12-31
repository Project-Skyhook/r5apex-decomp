// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

// @decomp va=0x140864bf0 symbol=IsDirectionAllowed_140864BF0 status=cleaned name=IsDirectionAllowed subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsDirectionAllowed_140864BF0(const byte* __restrict data)
{
    const auto& direction = *reinterpret_cast<const Vector2D*>(data + 0x24);
    const float y = direction.y;
    const float x = direction.x;
    const float lengthSquared = y * y + x * x;
    if (lengthSquared < 0.8f * 0.8f)
        return false;
    if (lengthSquared != 0.0f)
    {
        const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared)));
        if (x / length < -0.707f)
            return false;
    }
    return true;
}
