// Server AI weapon modifier apply and clear helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace AIWeaponModifier
{
struct Weapon
{
    byte pad[0x123c];
    int ammo;
    byte pad2[0x197f - 0x1240];
    byte enabled;
    byte pad3[4];
    float scale;
    byte pad4[0x199d - 0x1988];
    byte allowEmpty;
};
struct Entry { Weapon* weapon; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Inventory { byte pad[0x44]; unsigned active; };
struct Motor { byte pad[0xc0]; float scale; };
struct NPC
{
    void** methods;
    byte pad[0x50];
    short index;
    byte pad2[0x5c48 - 0x5a];
    Motor* motor;
    byte pad3[0x64a8 - 0x5c50];
    u32 flags;
};
struct Changes { byte pad[0x40]; short words[65536]; };
struct Globals { byte pad[0x78]; Changes* changes; };
extern Globals* globals_14D4EC368;

static FORCEINLINE void Set(NPC* self, bool enable)
{
    using GetInventory = Inventory* (*)(NPC*);
    auto inventory = reinterpret_cast<GetInventory>(self->methods[331])(self);
    unsigned value = inventory->active;
    if (value == ~0u)
        return;
    auto& entry = entries_14241F1A8[static_cast<u16>(value)];
    if (entry.serial != value >> 16)
        return;
    auto weapon = entry.weapon;
    if (!weapon || !weapon->enabled || (!weapon->allowEmpty && weapon->ammo <= 0))
        return;

    u32 flags = enable ? self->flags | (1u << 12) : self->flags & ~(1u << 12);
    if (self->flags != flags)
    {
        if (self->index != -1)
            _InterlockedOr16(&globals_14D4EC368->changes->words[self->index], 0x200);
        self->flags = flags;
    }
    self->motor->scale = enable ? weapon->scale : 1.0f;
}
}
using namespace AIWeaponModifier;

// @decomp va=0x140ed2a60 symbol=AI_ApplyWeaponModifier_140ED2A60 status=cleaned name=AI_ApplyWeaponModifier subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ApplyWeaponModifier_140ED2A60(NPC* self)
{
    Set(self, true);
}

// @decomp va=0x140ed2b20 symbol=AI_ClearWeaponModifier_140ED2B20 status=cleaned name=AI_ClearWeaponModifier subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearWeaponModifier_140ED2B20(NPC* self)
{
    Set(self, false);
}
