// @decomp-flags /fp:precise
// Source Engine: Weapon alternate charge/cooldown fraction calculation.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime;
};

template<size_t StateOffset, size_t CooldownOffset>
struct AltChargeWeapon
{
    byte pad0[StateOffset];
    s32 m_weapState;
    byte pad1[0x330];
    float m_altChargeEndTime;
    byte pad2[CooldownOffset - StateOffset - 0x338];
    float m_cooldownTime;
    byte pad3[0xc];
    float m_cooldownDelay;
    byte pad4[0x9c];
    float m_altChargeRate;
    byte pad5[9];
    bool m_bAltChargeActive;
    byte pad6[0xc5e];
    float m_altChargeStartTime;
};

using ClientAltChargeWeapon = AltChargeWeapon<0x1344, 0x1d38>;
using ServerAltChargeWeapon = AltChargeWeapon<0x1234, 0x1ca8>;
static_assert(offsetof(ClientAltChargeWeapon, m_altChargeStartTime) == 0x2a54, "Client charge layout");
static_assert(offsetof(ServerAltChargeWeapon, m_altChargeStartTime) == 0x29c4, "Server charge layout");

static FORCEINLINE float Clamp01(float v)
{
    __m128 x = _mm_set_ss(v);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(x, _mm_setzero_ps()), _mm_set_ss(1.f)));
}

}

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" GlobalVarsBase* gpGlobals_Server_14D4EC368;

// @decomp va=0x140a435b0 size=250 symbol=Weapon_GetAltChargeFraction_Client_140A435B0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetAltChargeFraction_Client_140A435B0(const ClientAltChargeWeapon* self)
{
    int32_t state = self->m_weapState;
    if (!(state == 7 && self->m_altChargeEndTime > gpGlobals_Client_14171F448->curtime) &&
        self->m_bAltChargeActive)
    {
        float elapsed = gpGlobals_Client_14171F448->curtime - self->m_altChargeEndTime;
        if (!(elapsed < 0.0f) && self->m_cooldownTime != 0.0f)
        {
            float chargeFrac = Clamp01((self->m_altChargeEndTime - self->m_altChargeStartTime) / self->m_altChargeRate);
            float decayFrac = Clamp01((elapsed - self->m_cooldownDelay) / self->m_cooldownTime);
            return Clamp01(chargeFrac - decayFrac);
        }
        return 0.0f;
    }

    float start;
    if (state == 7 && self->m_altChargeEndTime > gpGlobals_Client_14171F448->curtime)
        start = gpGlobals_Client_14171F448->curtime - (self->m_altChargeEndTime - self->m_altChargeRate);
    else
        start = 0.0f;
    return start / self->m_altChargeRate;
}

// @decomp va=0x141007420 size=250 symbol=Weapon_GetAltChargeFraction_Server_141007420 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetAltChargeFraction_Server_141007420(const ServerAltChargeWeapon* self)
{
    int32_t state = self->m_weapState;
    if (!(state == 7 && self->m_altChargeEndTime > gpGlobals_Server_14D4EC368->curtime) &&
        self->m_bAltChargeActive)
    {
        float elapsed = gpGlobals_Server_14D4EC368->curtime - self->m_altChargeEndTime;
        if (!(elapsed < 0.0f) && self->m_cooldownTime != 0.0f)
        {
            float chargeFrac = Clamp01((self->m_altChargeEndTime - self->m_altChargeStartTime) / self->m_altChargeRate);
            float decayFrac = Clamp01((elapsed - self->m_cooldownDelay) / self->m_cooldownTime);
            return Clamp01(chargeFrac - decayFrac);
        }
        return 0.0f;
    }

    float start;
    if (state == 7 && self->m_altChargeEndTime > gpGlobals_Server_14D4EC368->curtime)
        start = gpGlobals_Server_14D4EC368->curtime - (self->m_altChargeEndTime - self->m_altChargeRate);
    else
        start = 0.0f;
    return start / self->m_altChargeRate;
}
