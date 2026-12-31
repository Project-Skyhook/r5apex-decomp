#include "game/server/weapon_clip_network.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Player
{
    byte reserved[0x58];
    s16 m_edictIndex;
    byte pad5a[0x1688 - 0x5a];
    u8 m_slotMgr[0x50];
    u8 m_slotFlags[8];
};

struct Weapon
{
    byte reserved[0x2948];
    u16 m_itemId;
};

struct ItemInfo
{
    u8  pad_00[0x264];
    s32 category; // +0x264
};

struct ItemTableEntry
{
    u64       pad_00;
    u64       pad_08;
    ItemInfo* info; // +0x10
};

extern "C"
{
extern ItemTableEntry* g_pItemTable_142391238;
s32 FindWeaponSlot_140B545F0(u8* slotMgr, const Weapon* item);
Weapon* GetOffhandBySlot_140B53440(Player* self, s32 slot);
void SwitchOffhand_140B53AF0(Player* self, s32 slot);
Weapon* GetWeaponBySlot_140B53310(Player* self, u32 slot);
bool CanEquip_140B522D0(Player* self, Weapon* item, bool flag);
Weapon* ParticleEnt_FindWeaponCategory2_140B548E0(Player* self);
bool HasWeaponAmmo_14101DFA0(Weapon* item);
Weapon* EntInv_FindBestWeapon_140B536C0(Player* self, s32 idx);
void SetSlotWeapon_140B524D0(Player* self, s32 slot, Weapon* item);
bool Fallback_141007AD0(Weapon* item, bool force);
}
}

// @decomp va=0x140be3ca0 size=367 symbol=SwapSlotWeapon_140BE3CA0 status=cleaned name=SwapSlotWeapon subsys=particles
extern "C" DECOMP_NOINLINE void SwapSlotWeapon_140BE3CA0(Player* self, Weapon* newItem)
{
    s32 slot = FindWeaponSlot_140B545F0(self->m_slotMgr, newItem);
    if (GetOffhandBySlot_140B53440(self, slot))
    {
        SwitchOffhand_140B53AF0(self, slot);
        return;
    }

    Weapon* cur = GetWeaponBySlot_140B53310(self, slot);
    constexpr u8 emptySlot = 0xff;
    const volatile u8 emptySlotFlag = emptySlot;
    if (self->m_slotFlags[slot] != emptySlot)
    {
        NetworkScript::MarkNetworkChange(reinterpret_cast<const u8*>(&PointerOps::ThroughSimd(self)->m_edictIndex));
        self->m_slotFlags[slot] = emptySlot;
    }

    Weapon* chosen = nullptr;
    if (cur && CanEquip_140B522D0(self, cur, g_pItemTable_142391238[cur->m_itemId].info->category == 2))
    {
        chosen = cur;
    }
    else if (slot == 0)
    {
        if (g_pItemTable_142391238[newItem->m_itemId].info->category == 2)
            chosen = ParticleEnt_FindWeaponCategory2_140B548E0(self);
        if (!chosen || !HasWeaponAmmo_14101DFA0(chosen))
            chosen = EntInv_FindBestWeapon_140B536C0(self, 0);

        if (chosen && !CanEquip_140B522D0(self, chosen, false))
            chosen = nullptr;
    }

    SetSlotWeapon_140B524D0(self, slot, chosen);
    if (chosen)
        Fallback_141007AD0(chosen, false);
}
