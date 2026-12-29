// Server: validates entity handles and attaches an existing weapon.
#include "tier0/platform.h"
namespace {
struct Player { byte base[0x1688]; byte inventory[1]; };
struct WeaponEntity
{
    struct Methods { void* reserved[0x250 / 8]; byte* (*AsWeapon)(WeaponEntity*); }* methods;
};
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" int GetSlot_140CD7A90(void*, void*);
extern "C" void Attach_140CD9BD0(void*, void*, u8, void*, u8);
extern "C" void Equip_140FFD5C0(void*, void*);
}

// @decomp va=0x140dc5bc0 symbol=GiveExistingWeapon_140DC5BC0 status=cleaned name=GiveExistingWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE void GiveExistingWeapon_140DC5BC0(Player* pActor, WeaponEntity* pEnt)
{
    if (!pEnt)
    {
        ScriptError_1408DDB70("GiveExistingWeapon: invalid ent");
        return;
    }
    u8* pWeapon = pEnt->methods->AsWeapon(pEnt);
    if (!pWeapon)
    {
        ScriptError_1408DDB70("GiveExistingWeapon: invalid weapon ent");
        return;
    }
    s32 nSlot = GetSlot_140CD7A90(pActor, *(void**)(pWeapon + 0x15A8));
    if ((u8)nSlot == 0xFFu)
    {
        ScriptError_1408DDB70("GiveExistingWeapon: player does not have room in inventory for weapon '%s'", (const char*)(pWeapon + 0x15B0));
        return;
    }
    Attach_140CD9BD0(pActor, pActor->inventory, (u8)nSlot, pWeapon, 0);
    Equip_140FFD5C0(pWeapon, pActor);
}
