// Secondary animation slot update routine
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad[0x1344];
    int type;
    byte pad2[0x19f5 - 0x1348];
    bool active;
    byte pad3[0x27e0 - 0x19f6];
    unsigned category;
};
struct Inventory
{
    void* methods;
    u32 weapons[9];
    u32 reserve[6];
    u32 slots[2];
};
struct Owner
{
    struct Methods
    {
        void* slots[259];
        bool (*SetSlot)(Owner*, unsigned, Weapon*);
        bool (*CanEquip)(Owner*, Weapon*, bool);
        void* more[4];
        Inventory* (*GetInventory)(Owner*);
    }* methods;
    byte pad[0x1701 - 8];
    byte slot;
};
struct Entry { Weapon* entity; u32 serial; byte pad[20]; };
extern "C" Entry g_Entries_141F33F58[];

static FORCEINLINE Weapon* Resolve(u32 h)
{
    if (h != ~0u)
    {
        Entry& entry = g_Entries_141F33F58[u16(h)];
        if (entry.serial == h >> 16)
            return entry.entity;
    }
    return nullptr;
}
}

extern "C" int FindSlot_1407D0740(Inventory*, Weapon*);

// @decomp va=0x1407ce760 symbol=UpdateSecondary_1407CE760 status=cleaned name=UpdateSecondary subsys=animation
extern "C" DECOMP_NOINLINE void UpdateSecondary_1407CE760(Owner* self, Weapon* weapon)
{
    Inventory* inventory = self->methods->GetInventory(self);
    if (byte(self->slot - 5) <= 3)
        self->slot = 0xfd;
    else
    {
        Weapon* other = Resolve(inventory->slots[1]);
        if (other && other->category - 1 > 4 && byte(FindSlot_1407D0740(inventory, other) - 5) <= 3)
            self->slot = 0xfd;
    }
    int slot;
    for (intptr_t i = 0; i < 9; ++i)
    {
        Weapon* item = unsigned(i) < 9 ? Resolve(inventory->weapons[int(i)]) : nullptr;
        if (weapon == item)
        {
            slot = int(i);
            goto found;
        }
    }
    slot = -1;
found:
    if (byte(slot) < 4 && unsigned(slot + 5) < 9)
    {
        Weapon* paired = Resolve(inventory->weapons[intptr_t(slot) + 5]);
        if (paired)
            self->methods->SetSlot(self, 1, paired);
    }
}
