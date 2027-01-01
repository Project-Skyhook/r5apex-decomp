// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>

namespace PhysicsRun
{
struct PhysicsSettings
{
    u64 words[31];
};
struct Setting
{
    u8 pad00[0x68];
    float value;
};
struct Bounds
{
    float minimum[2];
    PhysicsSettings settings;
    float extra[2];
    float weights[2];
    float increment;
};

static_assert(sizeof(PhysicsSettings) == 0xf8, "Settings size");
static_assert(offsetof(Bounds, extra) == 0x100, "Extension offset");

extern "C" PhysicsSettings g_DefaultSettings_14D414778;
extern "C" Bounds g_Bounds_16A2A1640;
extern "C" Setting* g_MinimumA_1422B52A8;
extern "C" Setting* g_MinimumB_141F2FC08;
extern "C" Setting* g_ExtraA_141F1C718;
extern "C" Setting* g_ExtraB_141F11B98;
extern "C" Setting* g_WeightA_141F24FF8;
extern "C" Setting* g_WeightB_1422B70A8;
extern "C" Setting* g_AltMinimumA_141F295E8;
extern "C" Setting* g_AltMinimumB_141F1F558;
extern "C" Setting* g_AltExtraA_141F2ED98;
extern "C" Setting* g_AltExtraB_1422B68A8;
extern "C" Setting* g_AltWeightA_1422B44B8;
extern "C" Setting* g_AltWeightB_1422B5648;

static FORCEINLINE float Max(float value, float minimum)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(minimum)));
}
static FORCEINLINE float Min(float value, float maximum)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(value), _mm_set_ss(maximum)));
}
static FORCEINLINE float Clamp(float value, float minimum, float maximum)
{
    return Min(Max(value, minimum), maximum);
}

// @decomp va=0x1405aea10 symbol=UpdateBounds_1405AEA10 status=cleaned name=UpdateBounds subsys=physics
extern "C" DECOMP_NOINLINE void UpdateBounds_1405AEA10(void*, bool primary, bool reduce)
{
    g_Bounds_16A2A1640.settings = g_DefaultSettings_14D414778;
    float minA, minB, extraA, extraB, weightA;
    if (primary)
    {
        minA = g_Bounds_16A2A1640.minimum[0] = g_MinimumA_1422B52A8->value;
        minB = g_Bounds_16A2A1640.minimum[1] = g_MinimumB_141F2FC08->value;
        extraA = g_Bounds_16A2A1640.extra[0] = g_ExtraA_141F1C718->value;
        extraB = g_Bounds_16A2A1640.extra[1] = g_ExtraB_141F11B98->value;
        weightA = g_Bounds_16A2A1640.weights[0] = g_WeightA_141F24FF8->value;
        g_Bounds_16A2A1640.weights[1] = g_WeightB_1422B70A8->value;
    }
    else
    {
        minA = g_Bounds_16A2A1640.minimum[0] = g_AltMinimumA_141F295E8->value;
        minB = g_Bounds_16A2A1640.minimum[1] = g_AltMinimumB_141F1F558->value;
        extraA = g_Bounds_16A2A1640.extra[0] = g_AltExtraA_141F2ED98->value;
        extraB = g_Bounds_16A2A1640.extra[1] = g_AltExtraB_1422B68A8->value;
        weightA = g_Bounds_16A2A1640.weights[0] = g_AltWeightA_1422B44B8->value;
        g_Bounds_16A2A1640.weights[1] = g_AltWeightB_1422B5648->value;
    }

    g_Bounds_16A2A1640.minimum[0] = minA = Clamp(minA, 30.f, 500.f);
    g_Bounds_16A2A1640.minimum[1] = minB = Clamp(minB, 30.f, 500.f);
    g_Bounds_16A2A1640.extra[0] = extraA = Clamp(extraA, 0.f, 250.f);
    g_Bounds_16A2A1640.extra[1] = extraB = Clamp(extraB, 0.f, 250.f);
    g_Bounds_16A2A1640.weights[0] = Clamp(weightA, 0.f, 1.f);
    g_Bounds_16A2A1640.weights[1] = Clamp(g_Bounds_16A2A1640.weights[1], 0.f, 1.f);
    if (g_Bounds_16A2A1640.weights[1] < FLT_EPSILON && (extraA > FLT_EPSILON || extraB > FLT_EPSILON))
        g_Bounds_16A2A1640.weights[1] = 0.01f;

    // The minimum and extension share a 500-unit budget for each range.
    const float excessA = extraA + minA - 500.f;
    if (excessA > 0.f)
        g_Bounds_16A2A1640.extra[0] = extraA -= excessA;
    const float excessB = extraB + minB - 500.f;
    if (excessB > 0.f)
        g_Bounds_16A2A1640.extra[1] = extraB -= excessB;

    if (reduce)
    {
        for (int i = 0; i < 2; ++i)
        {
            g_Bounds_16A2A1640.extra[i] *= .75f;
            g_Bounds_16A2A1640.minimum[i] = Max(30.f, g_Bounds_16A2A1640.minimum[i] * .75f);
        }
        g_Bounds_16A2A1640.weights[1] = Min(g_Bounds_16A2A1640.weights[1] * 2.5f, 1.f);
        minA = g_Bounds_16A2A1640.minimum[0];
        if (primary)
        {
            g_Bounds_16A2A1640.weights[0] = 0.f;
            g_Bounds_16A2A1640.weights[1] = 0.f;
            g_Bounds_16A2A1640.extra[0] = 0.f;
            g_Bounds_16A2A1640.extra[1] = 0.f;
        }
    }

    float increment = 100.f > minA   ? 20.f
                      : 200.f > minA ? 50.f
                      : 300.f > minA ? 55.f
                      : 450.f > minA ? 60.f
                                     : -1.f;
    g_Bounds_16A2A1640.increment = increment;
}

} // namespace PhysicsRun
