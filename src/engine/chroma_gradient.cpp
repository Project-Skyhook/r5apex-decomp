// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <cstring>
#include "tier0/pointer_bits.h"
#include <intrin.h>

// @decomp va=0x1402b6ac0 symbol=Chroma_BuildGradient_1402B6AC0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Chroma_BuildGradient_1402B6AC0(Color32* output, const float* startInput, const float* end)
{
    const float* start = PointerOps::ThroughCarry(startInput);
    const float endColor[] = { end[0], end[1], end[2] };
    const float startColor[] = { start[0], start[1], start[2] };
    for (int i = 0; i < 256; ++i)
    {
        const float t = static_cast<float>(i) / 255.0f;
        const float u = 1.0f - t;
        float color[] = {
            startColor[0] * u + endColor[0] * t,
            startColor[1] * u + endColor[1] * t,
            startColor[2] * u + endColor[2] * t
        };

        unsigned packed = 0;
        const float* p = color;
        for (int j = 0; j < 24; j += 8)
        {
            __m128 value = _mm_max_ss(_mm_load_ss(p++), _mm_setzero_ps());
            float channel = _mm_cvtss_f32(_mm_min_ss(value, _mm_set_ss(1.0f)));
            packed |= unsigned(byte(channel * channel * 255.0f + 0.5f)) << j;
        }
        std::memcpy(output + i, &packed, sizeof(packed));
    }
}
