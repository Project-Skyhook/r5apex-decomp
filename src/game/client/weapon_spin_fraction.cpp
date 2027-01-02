// @decomp-flags /fp:precise
#include "game/server/weapon_callback.h"
using namespace WeaponCallback;
extern "C" const double g_NegativeOne_1415BC538;
extern "C" Globals* g_ClientGlobals_14171F448;

// @decomp va=0x140a57850 size=182 symbol=C_WeaponX_GetSpinFrac status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float C_WeaponX_GetSpinFrac(byte* self)
{
    float duration = Field<float>(self, 0x1e78);
    float current = Field<float>(self, 0x139c);
    if (duration == 0.f)
        return current;
    float time = g_ClientGlobals_14171F448->curtime;
    if ((Field<int>(self, 0x18a4) > 0 || (!Field<int>(self, 0x27e0) && !self[0x19f1])) && Field<int>(self, 0x2a4c) > 0)
        time = Field<float>(self, 0x1310);
    float start = Field<float>(self, 0x1398);
    if (start > time)
        return current;
    float value = current + (time - start) * float(g_NegativeOne_1415BC538 / duration);
    float zero = 0.f;
    float p = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(zero)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(p), _mm_set_ss(1.f)));
}
