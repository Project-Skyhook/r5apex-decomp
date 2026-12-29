// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Client world-curve float remap helper (/fp:precise).
#include "tier0/platform.h"
#include <emmintrin.h>

extern "C" extern u8* g_pWorldCurve_ec3;

// @decomp va=0x1408af9e0 size=142 status=cleaned symbol=GetWorldCurveFloat_8af9e0
extern "C" DECOMP_NOINLINE float GetWorldCurveFloat_8af9e0(float val)
{
    u8* obj = g_pWorldCurve_ec3;
    if (!obj[0xA40])
        return 3.4028234663852886e+38f;
    float b = *reinterpret_cast<float*>(obj + 0xA5C);
    float a = *reinterpret_cast<float*>(obj + 0xA58);
    float d = *reinterpret_cast<float*>(obj + 0xA54);
    float c = *reinterpret_cast<float*>(obj + 0xA50);
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    float t = (val - a) / (b - a);
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return c + (d - c) * t;
}
