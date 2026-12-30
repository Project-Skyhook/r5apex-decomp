// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct WeaponCharge
{
    byte pad[0x155c];
    int m_i155c, m_i1560;
    byte gap[0x180c - 0x1564];
    float m_f180c;
    byte tail[8];
    float m_f1818;
};
extern "C" float GetChargeTime_141007F00(void*);
extern "C" float GetChargeRate_14101BE50(void*);
}

// @decomp va=0x141007f60 size=195 symbol=GetServerWeaponChargeProgress_141007F60 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetServerWeaponChargeProgress_141007F60(WeaponCharge* self)
{
    if (self->m_i155c > 0 && self->m_i1560 >= 1)
        return 1.0f;

    float t = GetChargeTime_141007F00(self);
    float start;
    if (self->m_i155c > 0)
    {
        start = self->m_f1818;
        float res = 0.0f;
        if (start != 0.0f)
            res = t / start;
        return res;
    }
    else
    {
        float rate = GetChargeRate_14101BE50(self);
        float invRate = rate == 0.0f ? 0.0f : 1.0f / rate;
        float fade = self->m_f180c;
        start = (fade + invRate) - fade;
        if (t > start && fade > 0.0f)
            return 1.0f - (t - start) / fade;
    }
    float res = 0.0f;
    if (start != 0.0f)
        res = t / start;
    return res;
}
