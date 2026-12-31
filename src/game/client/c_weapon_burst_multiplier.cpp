// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/client/entity_handle_lookup.h"
#include "game/shared/weapon_curve.h"

namespace
{
struct Owner
{
    void** vtbl;
    u8 reserved[0x2238];
    u8* m_pData;
};

struct Globals
{
    u8 reserved[0x28];
    float curtime;
};

struct BurstMultiplierWeapon
{
    uint8_t pad_0000[0x1300];
    uint32_t m_hOwner;
    uint8_t pad_1304[0x114];
    float m_startMultiplier;
    float m_endMultiplier;
    float m_transitionDuration;
    float m_transitionEndTime;
    uint8_t pad_1428[0x1064];
    uint8_t m_useTransition;
};
} // namespace

extern "C" float Floor_141201848(float);
extern "C" Globals* g_pGlobals_14171F448;
extern "C" u32 g_BurstMultiplierOffset_142386238;

static DECOMP_NOINLINE float Weapon_EvalSmoothstep_Client_140A5B3C0(const BurstMultiplierWeapon* self, float time)
{
    return WeaponCurve::EvalSmoothstep(time, self->m_transitionEndTime, self->m_transitionDuration);
}

// @decomp va=0x140a5b2c0 symbol=GetClientWeaponBurstMult_140A5B2C0 status=cleaned name=GetClientWeaponBurstMult subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetClientWeaponBurstMult_140A5B2C0(BurstMultiplierWeapon* self)
{
    if (!self->m_useTransition)
    {
        Owner* owner = reinterpret_cast<Owner*>(ClientHandles::ResolveByIndex(self->m_hOwner));
        if (reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x4b8 / 8])(owner))
        {
            Owner* player = reinterpret_cast<Owner* (*)(Owner*)>(owner->vtbl[0x550 / 8])(owner);
            float roundedInput = *reinterpret_cast<float*>(player->m_pData + g_BurstMultiplierOffset_142386238) + 0.5f;
            return static_cast<float>(_mm_cvttss_si32(_mm_set_ss(Floor_141201848(roundedInput))));
        }
        return 40.0f;
    }

    const float time = g_pGlobals_14171F448->curtime;
    if (time >= self->m_transitionEndTime || 0.f >= self->m_transitionDuration)
        return self->m_endMultiplier;
    const float base = self->m_startMultiplier;
    const float t = Weapon_EvalSmoothstep_Client_140A5B3C0(self, time);
    return base + t * (self->m_endMultiplier - base);
}
