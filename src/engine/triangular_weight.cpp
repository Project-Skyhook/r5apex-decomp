// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1402b44d0 symbol=Engine_EvalTriWeight status=cleaned name=EvalTriWeight subsys=engine_core
extern "C" DECOMP_NOINLINE float Engine_EvalTriWeight(const float* pVal, float t)
{
    float v = (*pVal - (t * 31.0f - 7.0f)) / 7.0f;
    const auto lower = _mm_max_ss(_mm_set_ss(v), _mm_setzero_ps());
    v = _mm_cvtss_f32(_mm_min_ss(lower, _mm_set_ss(1.0f)));
    if (0.4f > v)
        return v / 0.4f;
    if (v > 0.6f)
        return (1.0f - v) / 0.4f;
    return 1.0f;
}
