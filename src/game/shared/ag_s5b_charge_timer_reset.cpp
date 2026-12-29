// @decomp-flags /fp:precise
// Source Engine: Server weapon charge-timer reset mutator with edict dirty flag.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x78];
    int16_t* edictFlags; // 0x78
};

struct ServerWeaponChargeTimer
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x14ee];
    float m_chargeTimer;  // 0x1548
    uint8_t pad_154c[0x5c4];
    float m_chargeRate;   // 0x1b10
};
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;

// @decomp va=0x14101d9c0 symbol=Weapon_ResetChargeTimer_Server_14101D9C0 status=cleaned name=Weapon_ResetChargeTimer_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ResetChargeTimer_Server_14101D9C0(ServerWeaponChargeTimer* self)
{
    if (self->m_chargeRate <= 0.0f)
        return;

    if (self->m_chargeTimer != -2.0f)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
        self->m_chargeTimer = -2.0f;
    }
}
