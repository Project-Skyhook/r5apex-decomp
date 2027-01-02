// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void WeaponPair_140A61020(byte*, byte* volatile*, byte* volatile*);
extern "C" float Evaluate_140A43ED0(void*);

// @decomp va=0x140905460 symbol=GetClampedValue_140905460 status=cleaned name=GetClampedValue subsys=client_entities
extern "C" DECOMP_NOINLINE float GetClampedValue_140905460(void* self, void*)
{
    byte* owner;
    byte* weapon;
    WeaponPair_140A61020(static_cast<byte*>(self), &weapon, &owner);
    if (!weapon)
        return 0.0f;
    float v = Evaluate_140A43ED0(weapon);
    __m128 value = _mm_max_ss(_mm_set_ss(v), _mm_set_ss(0.0f));
    float low = _mm_cvtss_f32(value);
    __m128 upper = _mm_min_ss(_mm_set_ss(low), _mm_set_ss(1.f));
    return _mm_cvtss_f32(upper);
}
