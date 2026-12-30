#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"
#include <xmmintrin.h>

// @decomp va=0x140f43c80 symbol=SampleSplineSeg_140F43C80 status=cleaned name=SampleSplineSeg subsys=particles
extern "C" DECOMP_NOINLINE void SampleSplineSeg_140F43C80(const float* pts, s32 count, const float* lens, float u, float totalLen, float alphaSq, Vector* __restrict out)
{
    float target = u * totalLen;
    s32 seg = 0;
    float acc = 0.0f;
    float frac = 0.0f;
    for (s32 i = 2; i < count; ++i)
    {
        float segLen = lens[i];
        float next = segLen + acc;
        if (target >= acc && next > target)
        {
            seg = i;
            frac = (target - acc) / segLen;
            break;
        }
        acc = next;
    }
    const float* current = pts + seg * 3;
    float s = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(alphaSq)));
    float w0 = 1.0f - s;
    float w1 = (1.0f - frac) * s;
    float w2 = s * frac;
    out->x = w0 * PointerOps::ThroughSimd(pts)[0] + w1 * current[-3] + w2 * current[0];
    out->y = w0 * pts[1] + w1 * current[-2] + w2 * current[1];
    out->z = w0 * pts[2] + w1 * current[-1] + w2 * current[2];
}
