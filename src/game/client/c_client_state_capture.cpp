// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/client/entity_handle_lookup.h"

struct EntityState {
    f32 f00, f04;
    u32 f08, f0C, f10, f14, f18;
    f32 f1C, f20;
    u32 pad24;
    u64 q28, q30, q38, q40, q48, q50;
};
extern "C" {
    extern u32 g_Off_142386DD0, g_Off_142386C68, g_Off_142386FC0, g_Off_1423877F8, g_Off_142387810;
    extern u32 g_Off_142387F38, g_Off_142386A88, g_Off_1423880F8, g_Off_142387888, g_Off_142387FC0, g_Off_1423872C0;
}

namespace
{
struct WeaponDef
{
    byte pad_0000[0x691];
    byte m_bUseEnergy; // 0x691
};

struct EnergyInfo
{
    byte pad_0000[0x27c0];
    byte flagged;
    byte padding[3];
    float m_energyPerShot; // 0x27c4
    float m_energyMax;     // 0x27c8
    float nearValue;
    float farValue;
};

struct WeaponOwner
{
    byte pad_0000[0x1690];
    s32 m_ammoPool;      // 0x1690
    s32 m_ammoPoolCost;  // 0x1694
    byte pad_1698[0x44];
    u32 handles[6];
    byte pad_16f4[0x370];
    float m_curEnergy;       // 0x1a64
};

static_assert(offsetof(WeaponOwner, handles) == 0x16dc, "Weapon handles");
static_assert(offsetof(WeaponOwner, m_curEnergy) == 0x1a64, "Current energy");

struct ClientWeaponShots
{
    byte pad_0000[0x1334];
    u32 m_ammoInClip;    // 0x1334
    byte pad_1338[0x380];
    WeaponDef* m_weaponDef;  // 0x16b8
    byte pad_16c0[0x4ac];
    s32 m_ammoPerShot;   // 0x1b6c
    byte pad_1b70[0x30];
    float m_altChargeCost;   // 0x1ba0
    byte pad_1ba4[0x34];
    s32 m_fixedPoolCost; // 0x1bd8
    s32 m_bDynPoolCost;  // 0x1bdc
    byte pad_1be0[0x154];
    float m_chargeTime;      // 0x1d34
};
} // namespace

static FORCEINLINE EnergyInfo* Resolve(WeaponOwner* shooter, u32 index)
{
    if (index >= 6)
        return nullptr;
    u32 h = shooter->handles[index];
    if (h == ~0u)
        return nullptr;
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[static_cast<u16>(h)];
    return entry.serial == h >> 16 ? reinterpret_cast<EnergyInfo*>(entry.entity) : nullptr;
}

// @decomp va=0x140a5e580 linkage=internal symbol=ClientWep_FindFlaggedSlot_140A5E580 status=cleaned subsys=weapons_and_combat
static DECOMP_NOINLINE EnergyInfo* ClientWep_FindFlaggedSlot_140A5E580(WeaponOwner* shooter)
{
    for (s32 i = 0; i < 6; ++i)
    {
        EnergyInfo* weapon = Resolve(shooter, i);
        if (weapon && weapon->flagged)
            return weapon;
    }
    return nullptr;
}

extern "C" float Weapon_GetChargeFraction_140A50AA0(const ClientWeaponShots* self);

// @decomp va=0x140a5c3c0 size=245 symbol=Weapon_GetRemainingShots_140A5C3C0 status=cleaned name=Weapon_GetRemainingShots subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetRemainingShots_140A5C3C0(
    const ClientWeaponShots* self,
    WeaponOwner* shooter)
{
    if (self->m_weaponDef->m_bUseEnergy)
    {
        EnergyInfo* energy = ClientWep_FindFlaggedSlot_140A5E580(shooter);
        if (energy && energy->m_energyMax > 0.0f)
            return static_cast<s32>(shooter->m_curEnergy / energy->m_energyPerShot);
    }

    if (self->m_altChargeCost == 0.0f && self->m_chargeTime != 0.0f)
    {
        int cost = self->m_fixedPoolCost;
        if (!cost)
        {
            if (self->m_bDynPoolCost)
            {
                cost = shooter->m_ammoPoolCost;
                if (cost)
                    return shooter->m_ammoPool / cost;
            }
            goto complete;
        }
        return shooter->m_ammoPool / cost;
    }

    if (self->m_ammoPerShot != 0)
        return static_cast<s32>(static_cast<float>(self->m_ammoInClip) / static_cast<float>(self->m_ammoPerShot));
    return 0;
complete:
    return static_cast<s32>(1.0f - Weapon_GetChargeFraction_140A50AA0(self));
}

// @decomp va=0x14080b320 status=cleaned subsys=client_entities symbol=CaptureClientEntityState_14080B320
extern "C" DECOMP_NOINLINE void CaptureClientEntityState_14080B320(WeaponOwner* owner, const u8* entity, EntityState* out)
{
    const EnergyInfo* weapon = ClientWep_FindFlaggedSlot_140A5E580(owner);
    const auto addr = _mm_cvtsi64_si128(reinterpret_cast<s64>(entity));
    entity = reinterpret_cast<const u8*>(_mm_cvtsi128_si64(addr));
    float x, y, near, far;
    if (weapon)
    {
        far = weapon->farValue;
        near = weapon->nearValue;
        y = weapon->m_energyPerShot;
        x = weapon->m_energyMax;
    }
    else
    {
        x = y = 0.0f;
        near = far = 10.0f;
    }
    out->f00 = x;
    out->f04 = y;
    out->f1C = near;
    out->f20 = far;
    _ReadWriteBarrier();
    out->f08 = *reinterpret_cast<const u32*>(entity + g_Off_142386DD0);
    out->f0C = *reinterpret_cast<const u32*>(entity + g_Off_142386C68);
    out->f10 = *reinterpret_cast<const u32*>(entity + g_Off_142386FC0);
    out->f18 = *reinterpret_cast<const u32*>(entity + g_Off_1423877F8);
    out->f14 = *reinterpret_cast<const u32*>(entity + g_Off_142387810);
    out->q28 = *reinterpret_cast<const u64*>(entity + g_Off_142387F38);
    out->q30 = *reinterpret_cast<const u64*>(entity + g_Off_142386A88);
    out->q38 = *reinterpret_cast<const u64*>(entity + g_Off_1423880F8);
    out->q40 = *reinterpret_cast<const u64*>(entity + g_Off_142387888);
    out->q48 = *reinterpret_cast<const u64*>(entity + g_Off_142387FC0);
    out->q50 = *reinterpret_cast<const u64*>(entity + g_Off_1423872C0);
}
