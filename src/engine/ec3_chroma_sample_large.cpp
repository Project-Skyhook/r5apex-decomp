// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: Chroma_Sample implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Point { float x, y; };
struct Layout
{
    const float *x, *y, *width, *height;
};
using Curve = float (*)(const Point&, float);
extern "C" const Point g_SampleOffsets_141300580[];
}

// @decomp va=0x1402b4c50 symbol=Chroma_Sample_1402B4C50 status=cleaned name=Chroma_Sample subsys=engine_core
extern "C" DECOMP_NOINLINE void Chroma_Sample_1402B4C50(float time, byte* out, const Layout* layout, int count, Curve curve)
{
    for (int i = 0; i < count; ++i)
    {
        float x = layout->x[i];
        float y = layout->y[i];
        float width = layout->width[i];
        float height = layout->height[i];
        float sum = 0;
        const float* offset = &g_SampleOffsets_141300580[0].y;
        for (int j = 0; j != 5; ++j, offset += 2)
        {
            Point p = { width * offset[-1] + x, height * offset[0] + y };
            sum += curve(p, time);
        }
        __m128 value = _mm_set_ss(sum / 5.0f);
        value = _mm_max_ss(value, _mm_setzero_ps());
        value = _mm_min_ss(value, _mm_set_ss(1.0f));
        out[i] = byte(int(_mm_cvtss_f32(value) * 255.0f + 0.5f));
    }
}
