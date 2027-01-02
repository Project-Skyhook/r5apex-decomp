// @decomp-flags /fp:precise
#include "game/server/weapon_callback.h"
using namespace WeaponCallback;
extern "C" const double g_NegativeOne_1415BC538;

// @decomp va=0x14101a5c0 size=182 symbol=Weapon_GetChargeDecay_14101A5C0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetChargeDecay_14101A5C0(byte* self)
{
    float duration = Field<float>(self, 0x1de8);
    float current = Field<float>(self, 0x128c);
    if (duration == 0.f)
        return current;
    float time = g_Globals_14D4EC368->curtime;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    float start = Field<float>(self, 0x1288);
    if (start > time)
        return current;
    float value = current + (time - start) * float(g_NegativeOne_1415BC538 / duration);
    float zero = 0.f;
    float p = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(zero)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(p), _mm_set_ss(1.f)));
}
