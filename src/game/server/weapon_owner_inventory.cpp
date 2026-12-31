// @decomp-flags /d2SSAOptimizer-
#include "game/server/entity_handle_cast.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Player
{
    struct Methods
    {
        void* reserved[0x2e8 / 8];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte reserved[0x6578 - 8];
    const void* inventory;
};
struct Weapon
{
    byte reserved[0x11f0];
    u32 owner;
};
}

// @decomp va=0x1410193e0 size=98 symbol=GetWeaponOwnerWithInventory_1410193E0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Player* GetWeaponOwnerWithInventory_1410193E0(const Weapon* self)
{
    Player* owner = ServerHandles::ResolveEntity<Player>(self->owner);
    if (!owner)
        return nullptr;
    auto* methods = PointerOps::ThroughCarry(owner)->methods;
    _ReadWriteBarrier();
    if (!methods->IsPlayer(owner))
        return nullptr;
    if (!owner->inventory)
        owner = nullptr;
    return PointerOps::ThroughCarry(owner);
}
