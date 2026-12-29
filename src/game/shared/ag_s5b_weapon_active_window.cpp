// @decomp-flags /fp:precise
// Source Engine: Client weapon active timing window predicate.
#include "tier0/platform.h"

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};

struct ClientWeaponWindow
{
    uint8_t pad_0000[0x1304];
    float m_startTime;  // 0x1304
    uint8_t pad_1308[0x594];
    float m_duration;   // 0x189c
    uint8_t pad_18a0[0x2e7];
    uint8_t m_bEnabled; // 0x1b87
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;

// @decomp va=0x140a504b0 symbol=Weapon_IsInActiveWindow_Client_140A504B0 status=cleaned name=Weapon_IsInActiveWindow_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsInActiveWindow_Client_140A504B0(
    const ClientWeaponWindow* self)
{
    if (!self->m_bEnabled)
        return false;
    float start = self->m_startTime;
    return (start + self->m_duration) > gpGlobals_Client_14171F448->curtime && start != 0.0f;
}
