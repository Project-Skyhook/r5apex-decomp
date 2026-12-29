// @decomp-flags /fp:precise
// Source Engine: Weapon remaining action cooldown time (client and server).
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};

struct ClientWeaponCooldown
{
    uint8_t pad_0000[0x1308];
    float m_endTimeA;   // 0x1308
    float m_endTimeB;   // 0x130c
    float m_savedTime;  // 0x1310
    uint8_t pad_1314[0x590];
    int32_t m_modeA;    // 0x18a4
    uint8_t pad_18a8[0x149];
    uint8_t m_bFlag;    // 0x19f1
    uint8_t pad_19f2[0xdee];
    int32_t m_modeB;    // 0x27e0
    uint8_t pad_27e4[0x268];
    int32_t m_count;    // 0x2a4c
};

struct ServerWeaponCooldown
{
    uint8_t pad_0000[0x11f8];
    float m_endTimeA;   // 0x11f8
    float m_endTimeB;   // 0x11fc
    float m_savedTime;  // 0x1200
    uint8_t pad_1204[0x610];
    int32_t m_modeA;    // 0x1814
    uint8_t pad_1818[0x149];
    uint8_t m_bFlag;    // 0x1961
    uint8_t pad_1962[0xdee];
    int32_t m_modeB;    // 0x2750
    uint8_t pad_2754[0x268];
    int32_t m_count;    // 0x29bc
};

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" GlobalVarsBase* g_Globals_14D4EC368;

// @decomp va=0x140a43e70 symbol=Weapon_GetRemainingTime_Client_140A43E70 status=cleaned name=Weapon_GetRemainingTime_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetRemainingTime_Client_140A43E70(
    const ClientWeaponCooldown* self)
{
    float refTime = gpGlobals_Client_14171F448->curtime;
    if ((self->m_modeA > 0 || (self->m_modeB == 0 && !self->m_bFlag)) && self->m_count > 0)
        refTime = self->m_savedTime;

    float endTime = FloatMax(self->m_endTimeA, self->m_endTimeB);
    return FloatMax(0.0f, endTime - refTime);
}

// @decomp va=0x141007f00 symbol=Weapon_GetRemainingTime_Server_141007F00 status=cleaned name=Weapon_GetRemainingTime_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetRemainingTime_Server_141007F00(
    const ServerWeaponCooldown* self)
{
    float refTime = g_Globals_14D4EC368->curtime;
    if ((self->m_modeA > 0 || (self->m_modeB == 0 && !self->m_bFlag)) && self->m_count > 0)
        refTime = self->m_savedTime;

    float endTime = FloatMax(self->m_endTimeA, self->m_endTimeB);
    return FloatMax(0.0f, endTime - refTime);
}
