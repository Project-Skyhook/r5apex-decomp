#include "game/client/entity_root_parent.h"
#include "tier1/convar_ref.h"

namespace
{
struct Weapon
{
    byte base[8];
    u32 handle;
    byte pad[0x1b06 - 12];
    bool keepPrevious;
    byte padType[0x27e0 - 0x1b07];
    u32 type;
};

struct Inventory
{
    struct Methods
    {
        void* slots[151];
        bool (*IsLocal)(Inventory*);
        void* slots152[109];
        bool (*KeepPrevious)(Inventory*, u32);
    }* methods;
    byte pad[0xc0];
    u32 slot[2];
    bool dirty[2];
    byte pad2[0x16b8 - 0xd2];
    u32 weapons[15];
    byte pad3[0x173c - 0x16f4];
    int values[16];
    u32 active[2];
};
extern "C" ConsoleVariable::ConVar* g_SwitchSetting_14231D6F8;
extern "C" bool CombatChar_IsWeaponMode2(Weapon*);
extern "C" bool Weapon_IsCategory2(Weapon*);
extern "C" void SetWeaponTransition_1406814B0(Inventory*, int, int);

static FORCEINLINE Weapon* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    EntSlot& slot = g_entList_141f33f58[handle & 0xffff];
    return slot.serial == (handle >> 16) ? reinterpret_cast<Weapon*>(slot.ent) : nullptr;
}
}

// @decomp va=0x1407cec00 symbol=NotifyWeaponChange_1407CEC00 status=cleaned name=NotifyWeaponChange subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyWeaponChange_1407CEC00(Inventory* inv, u32 slot, Weapon* oldWeapon, Weapon* newWeapon)
{
    if (!oldWeapon || !newWeapon)
        return;
    if (Resolve(inv->active[slot]) == newWeapon && g_SwitchSetting_14231D6F8->value)
        return;
    inv->active[slot] = newWeapon->handle;
    if (oldWeapon->type - 1 <= 4 || newWeapon->type - 1 <= 4)
    {
        if (inv->methods->IsLocal(inv) && newWeapon->keepPrevious)
        {
            u64 invValue;
            _addcarry_u64(0, reinterpret_cast<u64>(inv), 0, &invValue);
            inv = reinterpret_cast<Inventory*>(invValue);
            inv->slot[slot] = oldWeapon->handle;
            inv->dirty[slot] = false;
        }
        return;
    }
    int transition;
    if (CombatChar_IsWeaponMode2(oldWeapon))
    {
        if (Weapon_IsCategory2(newWeapon))
            transition = 5;
        else
            transition = CombatChar_IsWeaponMode2(newWeapon) ? 3 : 4;
    }
    else if (Weapon_IsCategory2(oldWeapon))
    {
        if (CombatChar_IsWeaponMode2(newWeapon))
            transition = 8;
        else
            transition = Weapon_IsCategory2(newWeapon) ? 6 : 7;
    }
    else if (Weapon_IsCategory2(newWeapon))
        transition = 2;
    else
        transition = CombatChar_IsWeaponMode2(newWeapon) ? 1 : 0;

    if (inv->methods->IsLocal(inv))
        SetWeaponTransition_1406814B0(inv, slot == 0 ? 4 : 5, transition);
    if (inv->methods->KeepPrevious(inv, slot))
    {
        inv->slot[slot] = oldWeapon->handle;
        inv->dirty[slot] = false;
    }
}
