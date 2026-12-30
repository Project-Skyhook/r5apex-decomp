// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AxisRange
{
    byte reserved[0x18];
    float low, high;
};
extern "C" float g_ClientScale_164C68D9C;
extern "C" float g_ServerScale_165C4D150;
extern "C" float Pow_1411C57C0(float, float);

static FORCEINLINE float MaxScalar(float a, float b)
{
    return _mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)).m128_f32[0];
}

static FORCEINLINE float MinScalar(float a, float b)
{
    return _mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)).m128_f32[0];
}

static FORCEINLINE float ClampAxis(float adjusted, float low, float high)
{
    return MinScalar(MaxScalar(adjusted, low), high);
}

static FORCEINLINE float AdjustAxis(const AxisRange* axis, int raw, int exponent, float input,
                                    float limit, const float& scale)
{
    float low = axis->low;
    float high = axis->high;
    float range = high - low;
    float value = range / 1023.0f * raw + low;
    float sign;
    if (input < 0.0f)
    {
        sign = -1.0f;
        input = -input;
    }
    else
        sign = 1.0f;
    if (input <= limit)
        return value;

    float difference = limit - input;
    float base = scale;
    float power = exponent == 2 ? base * base : Pow_1411C57C0(base, float(exponent));
    value = power * (1.0f / 480.0f) * sign * difference * range + value;
    return ClampAxis(value, low, high);
}
}

// @decomp va=0x140889800 symbol=ClientAdjustAxis_140889800 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float ClientAdjustAxis_140889800(const AxisRange* axis, int raw, int exponent, float input, float limit)
{
    return AdjustAxis(axis, raw, exponent, input, limit, g_ClientScale_164C68D9C);
}

// @decomp va=0x140c18d80 symbol=ServerAdjustAxis_140C18D80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float ServerAdjustAxis_140C18D80(const AxisRange* axis, int raw, int exponent, float input, float limit)
{
    return AdjustAxis(axis, raw, exponent, input, limit, g_ServerScale_165C4D150);
}
