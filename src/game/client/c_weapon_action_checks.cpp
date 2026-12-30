#include <intrin.h>
#include "tier0/platform.h"

namespace WeaponActionChecks
{
struct Weapon
{
    byte pad[0x1300];
    unsigned owner;
    byte reserved[0x169c - 0x1304];
    int projectileModel;
    int name;
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[20];
};
struct Names
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual const char* Get(int) = 0;
};
extern "C" Entry g_EntityList_141F33F58[];
extern "C" Names* g_Names_14D415010;
extern "C" bool Weapon_CheckSystemActive_w3i(Weapon*);
extern "C" void DevWarning_8ddb70(const char*, ...);
}
using namespace WeaponActionChecks;

static FORCEINLINE bool IsAssigned(u32 handle)
{
    return u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))) != ~0u;
}

// @decomp va=0x140a51cd0 size=199 symbol=ProjectileScriptErrorChecks_140A51CD0 status=cleaned name=C_WeaponX::ProjectileScriptErrorChecks subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ProjectileScriptErrorChecks_140A51CD0(Weapon* weapon, const char* method)
{
    unsigned owner = weapon->owner;
    bool valid = false;
    if (IsAssigned(owner))
    {
        const Entry* slot = &g_EntityList_141F33F58[u16(owner)];
        u64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(slot)));
        const Entry* entry = reinterpret_cast<const Entry*>(address);
        valid = entry->serial == owner >> 16 && entry->entity;
    }
    if (!valid)
    {
        DevWarning_8ddb70("Called %s() on a weapon that has no owner", method);
        return false;
    }
    if (!weapon->projectileModel)
    {
        int id = weapon->name;
        const char* label = id == 0xffff || id == 0xff ? "" : g_Names_14D415010->Get(id);
        DevWarning_8ddb70("Called %s() on weapon \"%s\" with no projectile model\n", method, label);
        return false;
    }
    if (!Weapon_CheckSystemActive_w3i(weapon))
    {
        DevWarning_8ddb70("Called %s() when ShouldPredictProjectiles() is false", method);
        return false;
    }
    return true;
}

extern "C" u8* FindParentInterface_1407DBCC0();
extern "C" bool CheckWeaponState_140A4F8C0(u8*, u8*, u8*);

// @decomp va=0x140a4fdf0 size=167 symbol=Weapon_CheckActionState_140A4FDF0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CheckActionState_140A4FDF0(u8* self)
{
    u8 firstState[0x80];
    u8 secondState[0x50];
    if (!self[0x25b0])
        return false;
    u8* player = FindParentInterface_1407DBCC0();
    if (!player)
        return false;
    u32 primary = *reinterpret_cast<u32*>(player + 0x3dc);
    if (primary == ~0u)
        return false;
    const Entry& first = g_EntityList_141F33F58[u16(primary)];
    if (first.serial != primary >> 16 || !first.entity)
        return false;
    u32 owner = *reinterpret_cast<u32*>(player + 0x2a38);
    if (IsAssigned(owner))
    {
        Entry* entry = &g_EntityList_141F33F58[u16(owner)];
        if (entry->serial == owner >> 16 && entry->entity)
            return false;
    }
    if (self[0x2a16] && CheckWeaponState_140A4F8C0(self, firstState, secondState))
        return true;
    return false;
}
