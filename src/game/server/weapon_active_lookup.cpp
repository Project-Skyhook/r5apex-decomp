#include "game/server/entity_handle_lookup.h"

namespace
{
struct WeaponInventory
{
    byte pad[8];
    u32 handles[9];
};

struct WeaponInfo
{
    byte pad[0x264];
    int category;
};

struct Weapon
{
    byte pad[0x1238];
    bool canSelect;
    byte pad1239[0x15a8 - 0x1239];
    WeaponInfo* info;
    byte pad15b0[0x2750 - 0x15b0];
    int mode;
};

struct Character
{
    struct Methods
    {
        void* pad[0x2e8 / 8];
        bool (*IsPlayer)(Character*);
        void* pad2f0[(0xa58 - 0x2f0) / 8];
        WeaponInventory* (*GetInventory)(Character*);
    }* methods;
    byte pad[0x1690 - 8];
    u32 handles[9];
    byte pad16b4[0x16ec - 0x16b4];
    s8 activeSlots[2];
};

static FORCEINLINE Weapon* ResolveWeapon(const u32& ref)
{
    u32 handle = ref;
    if (handle != ~0u)
    {
        if (ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16))
            return reinterpret_cast<Weapon*>(ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].entity);
    }
    return nullptr;
}

extern "C" bool IsSelected_140B52D20(WeaponInventory*, Weapon*);
}

// @decomp va=0x140b537c0 symbol=CombatChar_GetActiveWeapon_140B537C0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE Weapon* CombatChar_GetActiveWeapon_140B537C0(Character* self, int slot)
{
    if (self->methods->IsPlayer(self))
    {
        Character* player = self->methods->IsPlayer(self) ? self : nullptr;
        const s8 index = player->activeSlots[slot];
        if (index != -1 && u8(index) < 9)
        {
            auto weapon = ResolveWeapon(player->handles[index]);
            _ReadBarrier();
            if (weapon && weapon->canSelect)
                return weapon;
        }
    }
    if (slot == 1)
        return nullptr;
    Weapon* best = nullptr;
    {
        auto inventory = self->methods->GetInventory(self);
        for (s64 i = 0; i < 9; ++i)
        {
            _ReadBarrier();
            if (u32(i) < 9)
            {
                Weapon* weapon = ResolveWeapon(inventory->handles[s32(i)]);
                if (weapon && u32(weapon->mode) - 1u > 4 &&
                    weapon->info->category != 2 && weapon->canSelect &&
                    !IsSelected_140B52D20(inventory, weapon))
                    best = weapon;
            }
        }
    }
    return best;
}
