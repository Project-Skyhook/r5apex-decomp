// @decomp-flags /d2SSAOptimizer-
// Source Engine: Queries and validates the resolved owning entity of a server weapon.
#include "tier0/platform.h"

namespace WeaponOwner
{
struct Entity;
struct Entry
{
    Entity* entity;
    u32 serial;
    u8 reserved[36];
};
static_assert(sizeof(Entry) == 48, "Entity list entry size");
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}

struct Methods
{
    void* pad[93];
    bool (*isPlayer)(Entity*);
};
struct Entity { Methods* methods; };
static FORCEINLINE Entity* Owner(u8* weapon)
{
    return Resolve(*reinterpret_cast<u32*>(weapon + 0x11f0));
}
}
using namespace WeaponOwner;

// @decomp va=0x14101da20 symbol=Weapon_CheckOwner status=cleaned name=Weapon_CheckOwner subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Weapon_CheckOwner(u8* weapon)
{
    if (!weapon[0x1b00])
        return 0;
    Entity* owner = Owner(weapon);
    if (owner && owner->methods->isPlayer(owner))
        return 1;
    return 0;
}
