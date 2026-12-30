#include "game/server/entity_handle_lookup.h"

namespace
{
struct WeaponInventory
{
    byte pad[8];
    u32 handles[9];
    u32 secondaryHandles[6];
};

struct WeaponInfo
{
    byte pad[0x264];
    int category;
};

struct Weapon
{
    byte pad[0x1238];
    s8 canSelect;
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
        void* pad2f0[(0xa40 - 0x2f0) / 8];
        void (*SetSlot)(Character*, int, Weapon*);
        void* padA48[2];
        WeaponInventory* (*GetInventory)(Character*);
        void* padA60[(0xb68 - 0xa60) / 8];
        void (*ClearPending)(Character*, s8*);
    }* methods;
    byte pad[0x1688 - 8];
    WeaponInventory inventory;
    u32 current[4];
    u32 previous[4];
    s8 activeSlots[2];
    s8 pendingSlots[2];
};

static_assert(offsetof(Character, inventory) == 0x1688, "Weapon inventory offset");
static_assert(offsetof(Character, pendingSlots) == 0x16ee, "Pending weapon slots");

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

extern "C" bool HandleList_Contains_140B51F80(WeaponInventory*, Weapon*);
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
            auto weapon = ResolveWeapon(player->inventory.handles[index]);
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

// @decomp va=0x140b539d0 symbol=CombatChar_RestoreWeaponSlot status=cleaned name=CombatChar_RestoreWeaponSlot subsys=particles
extern "C" void CombatChar_RestoreWeaponSlot(Character* self, int slot)
{
    if (u32(slot) < 2)
    {
        Weapon* weapon = CombatChar_GetActiveWeapon_140B537C0(self, slot);
        if (!weapon)
        {
            weapon = ResolveWeapon(self->previous[slot]);
            if (!weapon || !weapon->canSelect || ResolveWeapon(self->current[slot]) == weapon)
                goto empty;
        }
        if (!HandleList_Contains_140B51F80(&self->inventory, weapon) ||
            IsSelected_140B52D20(&self->inventory, weapon))
            goto empty;
        self->methods->SetSlot(self, slot, weapon);
        goto clearPending;
    }

empty:
    self->methods->SetSlot(self, slot, nullptr);

clearPending:
    // The caller supplies a valid pending slot for the final notification.
    auto* base = &self->pendingSlots;
    s8* pending = &(*base)[slot];
    if (*pending != -1)
    {
        auto* owner = reinterpret_cast<Character*>(reinterpret_cast<byte*>(base) - offsetof(Character, pendingSlots));
        owner->methods->ClearPending(owner, pending);
        *pending = -1;
    }
}

namespace
{
struct GameRules { byte reserved[0x3c]; int mode; };
struct Settings
{
    struct Methods
    {
        void* pad[0x2e0 / 8];
        const char* (*Get)(Settings*, const char*);
    }* methods;
};
extern "C" GameRules* globals_14D4EC368;
extern "C" Settings* settings_14D4EC388;
extern "C" u32 classOffset_1423880E0;
extern "C" Weapon* SelectedWeapon_140BF2550(Character*, int);
}

// @decomp va=0x140cd9350 size=383 symbol=FindWeaponAtCapacity_140CD9350 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Weapon* FindWeaponAtCapacity_140CD9350(Character* self)
{
    int limit;
    if (globals_14D4EC368->mode == 3)
        limit = 2;
    else
    {
        Settings* settings = settings_14D4EC388;
        const char* enabled = settings->methods->Get(settings, "enable_three_weapons");
        limit = !enabled || *enabled == '1' ? 4 : 2;
    }
    const byte* data = *reinterpret_cast<byte**>(reinterpret_cast<byte*>(self) + 0x5f08);
    const int type = *reinterpret_cast<const int*>(data + classOffset_1423880E0);
    if (type == 1 || type == 3)
        limit = 1;
    int count = 0;
    for (s64 i = 0; i < 9; ++i)
    {
        _ReadBarrier();
        if (u32(i) < 9)
        {
            Weapon* weapon = ResolveWeapon(self->inventory.handles[s32(i)]);
            if (weapon && u32(weapon->mode) - 1u > 4 && weapon->info->category != 2)
                ++count;
        }
    }
    if (count < limit)
        return nullptr;
    if (Weapon* selected = SelectedWeapon_140BF2550(self, 0))
        return selected;
    Weapon* best = nullptr;
    for (s64 i = 0; i < 9; ++i)
    {
        _ReadBarrier();
        if (u32(i) < 9)
        {
            const u32 handle = self->inventory.handles[s32(i)];
            Weapon* weapon = nullptr;
            if (handle != ~0u)
            {
                const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
                if (slot.serial == handle >> 16)
                    weapon = reinterpret_cast<Weapon*>(slot.entity);
            }
            if (weapon && u32(weapon->mode) - 1u > 4 && weapon->info->category != 2 && weapon->canSelect)
                best = weapon;
        }
    }
    return best;
}
