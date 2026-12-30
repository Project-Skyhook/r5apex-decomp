// @decomp-flags /d2SSAOptimizer-
#include "game/client/entity_root_parent.h"

namespace
{
struct WeaponData
{
    u8 pad00[0x691];
    u8 m_bFlag691;
};

struct Weapon
{
    u8 pad00[0x16B8];
    WeaponData* m_pData;
};

struct WeaponHandle
{
    u32 m_Index;
    bool IsValid() const { return m_Index != 0xFFFFFFFFu; }
    u16 GetEntryIndex() const { return static_cast<u16>(m_Index); }
    s32 GetSerialNumber() const { return static_cast<s32>(m_Index >> 16); }
};

struct WeaponOwner
{
    u8 pad00[0x16DC];
    WeaponHandle m_hSlots[6];
    WeaponHandle m_hActive;
};

static FORCEINLINE void* GetWeapon(WeaponHandle h)
{
    if (!h.IsValid())
        return nullptr;
    const auto& entry = g_entList_141f33f58[h.GetEntryIndex()];
    if (entry.serial == h.GetSerialNumber())
        return entry.ent;
    return nullptr;
}

static FORCEINLINE void* GetWeaponInSlot(WeaponOwner* self, u32 i)
{
    if (i >= 6)
        return nullptr;
    return GetWeapon(self->m_hSlots[i]);
}
}

// @decomp va=0x14086c610 status=cleaned name=HasWeaponFlag subsys=client_entities symbol=HasWeaponFlag_14086C610
extern "C" DECOMP_NOINLINE bool HasWeaponFlag_14086C610(WeaponOwner* self)
{
    Weapon* active = static_cast<Weapon*>(GetWeapon(self->m_hActive));
    if (active && active->m_pData->m_bFlag691)
        return true;
    for (s32 i = 0; i < 6; ++i)
    {
        Weapon* slot = static_cast<Weapon*>(GetWeaponInSlot(self, static_cast<u32>(i)));
        if (slot && slot->m_pData->m_bFlag691)
            return true;
    }
    return false;
}
