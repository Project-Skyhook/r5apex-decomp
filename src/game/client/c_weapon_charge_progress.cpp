// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ClientWeaponCharge
{
    u8 pad[0x166c];
    int m_i166c;
    int m_i1670;
    u8 pad1674[0x228];
    float m_f189c;
    u8 pad18a0[8];
    float m_f18a8;
};
}

extern "C" float Weapon_GetRemainingTime_Client_140A43E70(void*);
extern "C" float GetTotal_140A58FB0(void*);

// @decomp va=0x140a43ed0 size=166 symbol=GetWeaponChargeProgress_140A43ED0 status=cleaned name=sub_140a43ed0 subsys=weapons_and_combat
extern "C" float GetWeaponChargeProgress_140A43ED0(ClientWeaponCharge* self)
{
    if (self->m_i166c > 0 && self->m_i1670 >= 1)
        return 1.0f;

    float t = Weapon_GetRemainingTime_Client_140A43E70(self);
    float start;
    if (self->m_i166c > 0)
    {
        start = self->m_f18a8;
        float res = 0.0f;
        if (start != 0.0f)
            res = t / start;
        return res;
    }
    else
    {
        float total = GetTotal_140A58FB0(self);
        float fade = self->m_f189c;
        start = total - fade;
        if (t > start && fade > 0.0f)
            return 1.0f - (t - start) / fade;
    }
    float res = 0.0f;
    if (start != 0.0f)
        res = t / start;
    return res;
}
