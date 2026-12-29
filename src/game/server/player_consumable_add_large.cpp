// Server CPlayer consumable inventory add script helper.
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
    short flags[1];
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
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" void InventoryError_1408DDB70(const char*, ...);

// @decomp va=0x140dc7100 symbol=ConsumableInventoryAdd_140DC7100 status=cleaned name=ConsumableInventoryAdd subsys=server_and_world
extern "C" void ConsumableInventoryAdd_140DC7100(Player* self, int type, int slot)
{
    const char* method = "CPlayer::Script_ConsumableInventory_Add";
    if (slot >= 32)
        return InventoryError_1408DDB70("%s: Invalid inventory slot specified: %d. Slot range is 0-%d", method, slot, 31);
    if (slot < 0)
    {
        for (long long i = 0; i < 32; ++i)
        {
            if (!self->consumables[(int)i].count)
            {
                slot = (int)i;
                break;
            }
        }
    }
    if (self->index != -1)
        _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[self->index], 0x200);

    ConsumableSlot& entry = self->consumables[slot];
    if (entry.count)
    {
        if (entry.type != type)
            return InventoryError_1408DDB70("%s: Attempted to add different consumables to the same slot: Slot: %d, Type: %d", method, slot, type);
        ++entry.count;
    }
    else
    {
        entry.type = (unsigned char)type;
        entry.count = 1;
    }
}
