// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <emmintrin.h>
#include <math.h>

extern "C" float CopySign_1411B2860(float, float);
extern "C" float Sqrt_141203A58(float);

static FORCEINLINE __m128 NarrowAbsoluteOffset(float offset)
{
    const __m128d signMask = _mm_castsi128_pd(_mm_set_epi32(0x7fffffff, -1, 0x7fffffff, -1));
    const __m128d expanded = _mm_set_sd(double(offset));
    return _mm_cvtpd_ps(_mm_and_pd(expanded, signMask));
}

// @decomp va=0x140676380 symbol=StepTowardZero_140676380 status=cleaned name=StepTowardZero subsys=client_entities
extern "C" DECOMP_NOINLINE float StepTowardZero_140676380(float& offset, float& speed, float delta, bool accelerate)
{
    if (accelerate)
    {
        speed -= CopySign_1411B2860(1.0f, offset) * 400.0f * delta;
        float limit = 2.0f * float(fabs(double(offset))) * 600.0f;
        if (speed * speed > limit)
            speed = CopySign_1411B2860(1.0f, speed) * Sqrt_141203A58(limit);
    }
    float step = delta * speed;
    const float absoluteOffset = _mm_cvtss_f32(_mm_move_ss(_mm_set_ss(step), NarrowAbsoluteOffset(offset)));
    if (step > absoluteOffset && offset * step <= 0.0f)
    {
        float result = -offset;
        offset = 0.0f;
        speed = 0.0f;
        return result;
    }
    offset += step;
    return step;
}
