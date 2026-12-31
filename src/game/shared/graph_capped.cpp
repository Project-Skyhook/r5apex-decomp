// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE float RemapInterval(float value, float low, float high, float from, float to)
{
    float t = (value - low) / (high - low);
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return from + (to - from) * t;
}
}

// @decomp va=0x1408cc590 symbol=Client_Script_GraphCapped status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_Script_GraphCapped(float value, float low, float high, float from, float to)
{
    if (low == high)
    {
        if (value - high >= 0.0f)
            return to;
        return from;
    }
    return RemapInterval(value, low, high, from, to);
}

// @decomp va=0x140c5be70 symbol=RemapValClamped_140C5BE70 status=cleaned name=sub_140c5be70 subsys=server_and_world
extern "C" DECOMP_NOINLINE float RemapValClamped_140C5BE70(float value, float low, float high, float from, float to)
{
    if (low == high)
    {
        return value - high >= 0.0f ? to : from;
    }
    return RemapInterval(value, low, high, from, to);
}
