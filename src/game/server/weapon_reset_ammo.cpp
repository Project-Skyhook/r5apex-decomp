#include "tier0/platform.h"

namespace
{
struct NetworkCounter
{
    int value;
    FORCEINLINE void Clear()
    {
        if (value)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x94;
            using Notify = void (*)(u8*, void*);
            reinterpret_cast<Notify>(**reinterpret_cast<void***>(owner))(owner, &value);
            value = 0;
        }
    }
};
struct Weapon
{
    uint8_t pad_0000[0x1258];
    void** m_pMgr;      // 0x1258
    uint8_t pad_1260[0x36];
    uint8_t m_b1296;    // 0x1296
    uint8_t pad_1297[0x8];
    uint8_t m_b129f;    // 0x129f
    uint8_t pad_12a0[0x4c];
    NetworkCounter counter;    // 0x12ec
    uint8_t pad_12f0[0x7d8];
    int32_t m_maxClip;  // 0x1ac8
    uint8_t pad_1acc[0x1bc];
    uint8_t m_b1c88;    // 0x1c88
};

extern "C" int Weapon_CheckOwner(Weapon*);
extern "C" int CWeaponX_GetPrimaryAmmoCountUnchecked_w3f(Weapon*, int);
extern "C" int AdjustAmmo_14101CCA0(Weapon*, int);
extern "C" void ConsumeWeaponAmmo_14101DC30(Weapon*, int, u32);
}

// @decomp va=0x141013d00 size=185 symbol=Weapon_ResetAndUpdateAmmo_141013D00 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ResetAndUpdateAmmo_141013D00(Weapon* self)
{
    self->counter.Clear();
    u8 next = self->m_b1296 & (self->m_b129f == 0);
    if (self->m_b1296 != next)
    {
        using Notify = void (*)(void*, void*);
        reinterpret_cast<Notify>(self->m_pMgr[0])(&self->m_pMgr, &self->m_b1296);
        self->m_b1296 = next;
    }
    if (self->m_maxClip > 0 && !self->m_b1c88)
    {
        int32_t slot = Weapon_CheckOwner(self);
        int32_t ammo = CWeaponX_GetPrimaryAmmoCountUnchecked_w3f(self, slot);
        u32 val = AdjustAmmo_14101CCA0(self, ammo);
        ConsumeWeaponAmmo_14101DC30(self, Weapon_CheckOwner(self), val);
    }
}
