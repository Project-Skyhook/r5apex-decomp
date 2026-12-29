// Shared weapons: queries weapon state through the owning entity.
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte reserved[0xc8];
    unsigned flags;
    byte padding[0x11f0 - 0xcc];
    unsigned owner;
};

struct Entity
{
    struct Methods
    {
        void* reserved[218];
        bool (*QueryState)(Entity*, bool);

    }* methods;
};

struct Entry
{
    Entity* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" bool QueryEntityState_140B5A030(Weapon*, bool);
}

// @decomp va=0x140f93930 symbol=QueryWeaponState_140F93930 status=cleaned name=QueryWeaponState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool QueryWeaponState_140F93930(Weapon* model, bool allowLead)
{
    if (byte(model->flags >> 11) & 1)
        return false;
    unsigned handle = model->owner;
    if (handle != 0xffffffff)
    {
        const Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
        {
            Entity* owner = entry.entity;
            if (owner)
                return owner->methods->QueryState(owner, allowLead);
        }
    }
    return QueryEntityState_140B5A030(model, allowLead);
}
