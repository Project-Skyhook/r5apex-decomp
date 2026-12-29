// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: WeaponChargeFractionProxy::vfunc_1 (BindWeaponChargeMaterialProxy).
// ---------------------------------------------------------------------------

namespace
{
struct Entity;
struct Proxy;
struct Networkable;
struct Source;
struct ChargeState
{
    byte paddingBeforeFraction[0x1d34];
    float chargeFraction;
    byte paddingBeforeChargeTime[0x1de8 - 0x1d38];
    float chargeTime;
    byte paddingBeforeEnabled[0x1df5 - 0x1dec];
    bool enabled;
};

struct Networkable
{
    struct Methods
    {
        void* reserved[0x30 / 8];
        Entity* (*GetEntity)(Networkable*);
    }* methods;
};

struct Source
{
    struct Methods
    {
        void* reserved;
        Networkable* (*GetNetworkable)(Source*);
    }* methods;
};

extern "C" ChargeState* GetChargeState_14073CC10(Entity*);
extern "C" float ReadChargeFraction_140A50850(ChargeState*);
extern "C" void SetValue_1406E7A50(Proxy*, float);

FORCEINLINE bool HasCharge(const ChargeState* state, float fraction)
{
    return fraction != 0.0f || (state->chargeTime > 0.0f && state->enabled);
}

FORCEINLINE float CosineEase(float fraction)
{
    __m128 scaled = _mm_set1_ps(fraction * 3.1415927410125732f);
    __m128 angle = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0), _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 quadrantFloat = _mm_cvtepi32_ps(quadrant);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), quadrant);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), quadrant);
    __m128 selectSine = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), quadrantFloat));
    __m128 square = _mm_mul_ps(angle, angle);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), square);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(1.0f));
    cosine = _mm_andnot_ps(selectSine, cosine);

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), square);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, square), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(square, angle)), angle);
    sine = _mm_and_ps(sine, selectSine);

    __m128 value = _mm_xor_ps(_mm_or_ps(cosine, sine), _mm_castsi128_ps(sign));
    return (1.0f - _mm_cvtss_f32(value)) * 0.5f;
}

}

// @decomp va=0x14073cd40 symbol=BindWeaponChargeMaterialProxy_14073CD40 status=cleaned name=WeaponChargeFractionProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindWeaponChargeMaterialProxy_14073CD40(Proxy* proxy, Source* source)
{
    if (!source)
        return;

    auto* networkable = source->methods->GetNetworkable(source);
    auto* state = GetChargeState_14073CC10(networkable->methods->GetEntity(networkable));
    if (!state)
        return SetValue_1406E7A50(proxy, 0.0f);

    const float current = state->chargeFraction;
    if (!HasCharge(state, current))
        return;

    float fraction = 0.0f;
    if (HasCharge(state, current))
    {
        const auto charge = _mm_set_ss(ReadChargeFraction_140A50850(state));
        fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(charge, _mm_setzero_ps()), _mm_set_ss(1.0f)));
    }

    SetValue_1406E7A50(proxy, CosineEase(fraction));
}
