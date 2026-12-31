// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/entity_handle_cast.h"
#include "game/shared/weapon_curve.h"

namespace
{
struct Owner
{
    void** vtbl;
    u8 reserved[0x5f00];
    u8* m_pData;
};

struct Globals
{
    u8 reserved[0x28];
    float curtime;
};

struct BurstMultiplierWeapon
{
    uint8_t pad_0000[0x11f0];
    uint32_t m_hOwner;
    uint8_t pad_11f4[0x114];
    float m_startMultiplier;
    float m_endMultiplier;
    float m_transitionDuration;
    float m_transitionEndTime;
    uint8_t pad_1318[0x10e4];
    uint8_t m_useTransition;
};
} // namespace

extern "C" float Floor_141201848(float);
extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" u32 g_BurstMultiplierOffset_142386238;

// @decomp va=0x14101ef30 symbol=Weapon_EvalSmoothstep_Server_14101EF30 linkage=internal status=cleaned name=Weapon_EvalSmoothstep_Server subsys=weapons_and_combat
static DECOMP_NOINLINE float Weapon_EvalSmoothstep_Server_14101EF30(const BurstMultiplierWeapon* self, float time)
{
    return WeaponCurve::EvalSmoothstep(time, self->m_transitionEndTime, self->m_transitionDuration);
}

// @decomp va=0x14101ee10 symbol=GetServerWeaponBurstMult_14101EE10 status=cleaned name=sub_14101ee10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetServerWeaponBurstMult_14101EE10(BurstMultiplierWeapon* self)
{
    if (!self->m_useTransition)
    {
        Owner* owner = ServerHandles::ResolveByIndex<Owner>(self->m_hOwner);
        if (reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        {
            Owner* player = reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner) ? owner : nullptr;
            float roundedInput = *reinterpret_cast<float*>(player->m_pData + g_BurstMultiplierOffset_142386238) + 0.5f;
            return static_cast<float>(static_cast<int32_t>(Floor_141201848(roundedInput)));
        }
        return 40.0f;
    }

    const float time = g_pGlobals_14D4EC368->curtime;
    if (time >= self->m_transitionEndTime || 0.f >= self->m_transitionDuration)
        return self->m_endMultiplier;
    const float base = self->m_startMultiplier;
    const float t = Weapon_EvalSmoothstep_Server_14101EF30(self, time);
    return base + t * (self->m_endMultiplier - base);
}

extern "C" float GetAimFraction_140BEE700(Owner* player);
extern "C" BurstMultiplierWeapon* FindActive_140B54880(Owner* player);
extern "C" float GetDamage_140BE8EA0(Owner* player);

// @decomp va=0x1410099d0 size=220 symbol=CalcBurstDamage_1410099D0 status=cleaned name=CalcBurstDamage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CalcBurstDamage_1410099D0(Owner* self)
{
    if (GetAimFraction_140BEE700(self) >= 1.0f)
    {
        BurstMultiplierWeapon* weapon = FindActive_140B54880(self);
        float multiplier;
        if (weapon && ServerHandles::ResolveByIndex<Owner>(weapon->m_hOwner))
            multiplier = GetServerWeaponBurstMult_14101EE10(weapon);
        else
            multiplier = 40.0f;
        float damage = GetDamage_140BE8EA0(self) * multiplier + 0.5f;
        return static_cast<s32>(static_cast<s64>(static_cast<float>(static_cast<int>(Floor_141201848(damage)))));
    }

    float damage = GetDamage_140BE8EA0(self) *
        *reinterpret_cast<const float*>(self->m_pData + g_BurstMultiplierOffset_142386238) + 0.5f;
    return static_cast<int>(static_cast<float>(static_cast<int>(Floor_141201848(damage))));
}
