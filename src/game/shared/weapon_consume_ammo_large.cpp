// Source Engine: Consumes weapon magazine or reserve ammo on the client.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        unsigned index = handle & 0xFFFF;
        if (g_Entities_141F33F58[index].serial == (handle >> 16))
            return g_Entities_141F33F58[index].entity;
    }
    return nullptr;
}

struct Definition
{
    byte pad[0x268];
    int ammoType;
};

struct Weapon
{
    byte pad[0x1300];
    unsigned owner;
    byte pad2[0x1338 - 0x1304];
    unsigned clip;
    byte pad3[0x16B8 - 0x133C];
    Definition* definition;
    byte pad4[0x1B85 - 0x16C0];
    bool unlimited;
};
}

// @decomp va=0x140a5a790 symbol=Weapon_ConsumeAmmo_140A5A790 status=cleaned name=Weapon_ConsumeAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ConsumeAmmo_140A5A790(Weapon* self, int reserve, unsigned amount)
{
    if (!reserve)
    {
        if (!self->unlimited)
        {
            if (self->clip < amount)
                self->clip = 0;
            else
                self->clip -= amount;
        }
        return;
    }

    byte* player = Resolve(self->owner);
    auto& ammo = reinterpret_cast<unsigned*>(player + 0x1EC8)[self->definition->ammoType];
    int remaining = int(ammo - amount);
    unsigned count = remaining >= 0 ? remaining : 0;
    if (ammo != count)
    {
        unsigned maxAmmo = *reinterpret_cast<unsigned*>(player + 0x219C);
        ammo = count >= maxAmmo ? maxAmmo : count;
    }
}
