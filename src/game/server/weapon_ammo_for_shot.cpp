#include "tier0/platform.h"

namespace
{
struct WeaponAmmo
{
    uint8_t pad_0000[0x1224];
    int32_t m_clip;      // 0x1224
    uint8_t pad_1228[0x4];
    int32_t m_enabled;   // 0x122c
    uint8_t pad_1230[0x334];
    int32_t m_override;  // 0x1564
    uint8_t pad_1568[0x560];
    int32_t m_maxClip;   // 0x1ac8
    uint8_t pad_1acc[0x10];
    int32_t m_minReq;    // 0x1adc
    uint8_t m_flag1ae0;  // 0x1ae0
};
}

extern "C" int Weapon_CheckOwner_14101DA20(WeaponAmmo*);
extern "C" int GetPrimaryAmmoCountUnchecked_14101DD30(WeaponAmmo*, int);

// @decomp va=0x14101e070 size=134 symbol=Server_WeaponHasAmmoForShot_14101E070 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Server_WeaponHasAmmoForShot_14101E070(WeaponAmmo* self)
{
    if (!self->m_enabled)
        return false;
    int req;
    if (self->m_flag1ae0 && self->m_override)
        req = 1;
    else
    {
        int minimum = self->m_minReq;
        req = 1;
        if (minimum >= 0)
            req = minimum;
    }
    if (self->m_maxClip > 0)
    {
        const int32_t clip = static_cast<const volatile WeaponAmmo*>(self)->m_clip;
        return static_cast<uint32_t>(clip) >= static_cast<uint32_t>(req);
    }
    int32_t slot = Weapon_CheckOwner_14101DA20(self);
    return static_cast<uint32_t>(GetPrimaryAmmoCountUnchecked_14101DD30(self, slot)) >= static_cast<uint32_t>(req);
}
