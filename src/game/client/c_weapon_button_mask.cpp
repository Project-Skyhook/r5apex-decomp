// @decomp-flags /d2SSAOptimizer-
#include "game/client/entity_root_parent.h"
#include "tier0/pointer_bits.h"

namespace
{
static FORCEINLINE u8* FindWeapon(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    EntSlot* slot = PointerOps::ThroughSimd(&g_entList_141f33f58[u16(handle)]);
    return slot->serial == (handle >> 16) ? slot->ent : nullptr;
}

struct Inventory
{
    u8 reserved[0x2c];
    u32 slots[6];
    u32 activeWeapon;
};
extern "C" const u32 g_SlotButtons_14131AC80[6];

static FORCEINLINE u8* GetItem(Inventory* inventory, int index)
{
    if (unsigned(index) >= 6)
        return nullptr;
    return PointerOps::ThroughSimd(FindWeapon(inventory->slots[index]));
}
}

// @decomp va=0x1409dd880 size=181 symbol=GetWeaponButtonMask status=cleaned name=GetWeaponButtonMask subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 GetWeaponButtonMask(u8* self)
{
    Inventory* inventory = reinterpret_cast<Inventory*>(self + 0x16b0);
    u32 buttons = 0x40000;
    u8* weapon = FindWeapon(*reinterpret_cast<u32*>(self + 0x16f4));
    if (weapon && weapon[0x1a2c])
    {
        int type = *reinterpret_cast<int*>(weapon + 0x1344);
        switch (type)
        {
        case 2:
        case 4:
        case 11:
            break;
        default:
            buttons |= 1;
        }
    }
    for (size_t i = 0; i < 6; ++i)
    {
        u8* item = GetItem(inventory, int(i));
        if (!item)
            continue;
        u32 state = *reinterpret_cast<u32*>(item + 0x27e0);
        if (state - 4 <= 1)
            buttons |= g_SlotButtons_14131AC80[i];
    }
    return buttons;
}
