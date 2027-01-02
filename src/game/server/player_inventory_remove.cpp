#include "tier0/pointer_bits.h"
// Both inventory commands report the slot on a nonpositive removal count.
#include <intrin.h>

namespace
{
struct ModSlot
{
    char pad[3];
    unsigned char count;
};
struct ConsumableSlot
{
    unsigned char type;
    unsigned char count;
};
struct ChangeList
{
    char pad[64];
    short flags[65536];
};
struct Player
{
    char pad[0x58];
    short index;
    char data[0x5f2c - 0x5a];
    ModSlot mods[32];
    ConsumableSlot consumables[32];
};
}
struct Globals { char pad[0x78]; ChangeList* changes; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void InventoryError_1408DDB70(const char*, ...);

template<bool Mods>
static FORCEINLINE void RemoveInventory(Player* self, int slot, int count)
{
    Player* owner = PointerOps::ThroughSimd(self);
    const char* method = Mods ? "CPlayer::Script_ModInventory_Remove" : "CPlayer::Script_ConsumableInventory_Remove";
    if (slot >= 0 && slot <= 31)
    {
        if (count <= 0)
            return InventoryError_1408DDB70("%s: Remove count must be more than 0. Input was: %d", method, slot);

        int available = Mods ? self->mods[slot].count : self->consumables[slot].count;
        if (available < count)
            return InventoryError_1408DDB70("%s: Attempted to remove %d items from slot with %d count.", method, count, available);

        int remaining = available - count;
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[self->index], 0x200);
        if (Mods)
            owner->mods[slot].count = static_cast<unsigned char>(remaining);
        else
            owner->consumables[slot].count = static_cast<unsigned char>(remaining);
    }
    else if (Mods)
        InventoryError_1408DDB70("%s: Invalid inventory slot specified: %d", method, slot);
    else
        InventoryError_1408DDB70("%s: Invalid inventory slot specified: %d. Slot range is 0-%d", method, slot, 31);
}

// @decomp va=0x140dc71c0 symbol=ConsumableInventoryRemove_140DC71C0 status=cleaned name=sub_140dc71c0 subsys=server_and_world
extern "C" void ConsumableInventoryRemove_140DC71C0(Player* self, int slot, int count)
{
    RemoveInventory<false>(self, slot, count);
}

// @decomp va=0x140dc6930 symbol=ModInventoryRemove_140DC6930 status=cleaned name=sub_140dc6930 subsys=server_and_world
extern "C" void ModInventoryRemove_140DC6930(Player* self, int slot, int count)
{
    RemoveInventory<true>(self, slot, count);
}
