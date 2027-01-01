// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

namespace RenderBlend
{
struct RenderEffect
{
    unsigned packed;
    unsigned reserved;
    float start;
    float duration;
};
struct Globals { byte pad[16]; float time; };
extern "C" Globals* globals_14171F448;
extern "C" float Sin_141203360(float);

static FORCEINLINE float Clamp(float f)
{
    __m128 x = _mm_set_ss(f);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(x, _mm_setzero_ps()), _mm_set_ss(1.f)));
}

static FORCEINLINE float Fade(float elapsed, float duration, float from, float to)
{
    if (0.f == duration)
        return elapsed - duration >= 0.f ? to : from;
    float t = Clamp((elapsed - 0.f) / (duration - 0.f));
    return from + (to - from) * t;
}

template<int A, int B> static FORCEINLINE float Flicker(float phase)
{
    float time = globals_14171F448->time;
    return Sin_141203360(time * B) + Sin_141203360(time * A + phase);
}

// @decomp va=0x1405c5520 symbol=RenderEffectBlend_1405C5520 status=cleaned name=ComputeRenderEffectBlend subsys=client_entities
extern "C" float RenderEffectBlend_1405C5520(const RenderEffect* effect)
{
    unsigned bits = effect->packed;
    int alpha = bits >> 24;
    const float phase = float(int((bits >> 10) & 0x3fff) * 363.0);
    float result;
    // The low five bits select the effect. The high byte supplies its base opacity.
    switch (bits & 31)
    {
    case 3:
        result = Clamp(0.25f * Sin_141203360(globals_14171F448->time * 2.f + phase) + (alpha * (1.f / 255.f)));
        break;
    case 4:
        result = Clamp(0.25f * Sin_141203360(globals_14171F448->time * 8.f + phase) + (alpha * (1.f / 255.f)));
        break;
    case 17:
        result = float(fabs(double(Sin_141203360(globals_14171F448->time * 12.f + phase))));
        break;
    case 1:
        result = Clamp(0.0625f * Sin_141203360(globals_14171F448->time * 2.f + phase) + (alpha * (1.f / 255.f)));
        break;
    case 2:
        result = Clamp(0.0625f * Sin_141203360(globals_14171F448->time * 8.f + phase) + (alpha * (1.f / 255.f)));
        break;
    case 5: case 6: case 15:
        result = Clamp(Fade(globals_14171F448->time - effect->start, effect->duration, (alpha * (1.f / 255.f)), 0.f));
        break;
    case 7: case 8: case 16:
        result = Clamp(Fade(globals_14171F448->time - effect->start, effect->duration, 0.f, (alpha * (1.f / 255.f))));
        break;
    case 9:
        if (Sin_141203360(globals_14171F448->time * 4.f + phase) <= -0.05f)
            result = 0.f;
        else
            result = (alpha * (1.f / 255.f));
        break;
    case 10:
        if (Sin_141203360(globals_14171F448->time * 16.f + phase) <= -0.05f)
            result = 0.f;
        else
            result = (alpha * (1.f / 255.f));
        break;
    case 11:
        if (Sin_141203360(globals_14171F448->time * 36.f + phase) <= -0.05f)
            result = 0.f;
        else
            result = (alpha * (1.f / 255.f));
        break;
    case 12:
        if (Flicker<17, 2>(phase) <= -0.05f)
            result = 0.f;
        else
            result = (alpha * (1.f / 255.f));
        break;
    case 13:
        if (Flicker<23, 16>(phase) <= -0.05f)
            result = 0.f;
        else
            result = (alpha * (1.f / 255.f));
        break;
    default:
        if (!(bits & 0x1e0))
            result = 1.f;
        else
            result = (alpha * (1.f / 255.f));
    }
    return result;
}
}
