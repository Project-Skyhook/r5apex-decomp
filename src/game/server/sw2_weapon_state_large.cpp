// Server reset weapon state.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    byte pad[0x58];
    short index;
    byte reserved[0x1224 - 0x5a];
    int clip, stockpile, state;
    byte reserved2[0x1ac8 - 0x1230];
    int initialClip, initialStockpile;
    byte reserved3[0x1b08 - 0x1ad0];
    int initialState;

    FORCEINLINE void Changed();
};

struct Slot
{
    Weapon* weapon;
    unsigned serial;
    byte reserved[36];
};

struct Globals
{
    byte reserved[0x78];
    short* flags;
};

struct Character
{
    byte reserved[0x1690];
    unsigned weapons[9];
    unsigned offhands[6];
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" Slot g_Entities_14241F1A8[];

FORCEINLINE void Weapon::Changed()
{
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

static FORCEINLINE void Reset(unsigned handle)
{
    if (handle == 0xffffffff)
        return;
    Slot& slot = g_Entities_14241F1A8[static_cast<u16>(handle)];
    if (slot.serial != handle >> 16)
        return;
    Weapon* w = slot.weapon;
    if (!w)
        return;
    int stockpile = w->initialStockpile <= 0 ? 0 : w->initialStockpile;
    if (w->stockpile != stockpile)
    {
        w->Changed();
        w->stockpile = stockpile;
    }
    int clip = w->initialClip > 0 ? w->initialClip : 0;
    if (w->clip != clip)
    {
        w->Changed();
        w->clip = clip;
    }
    if (w->state != w->initialState)
    {
        w->Changed();
        w->state = w->initialState;
    }
}
}

// @decomp va=0x140cdba20 symbol=ResetWeaponState_140CDBA20 status=cleaned name=ResetWeaponState subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetWeaponState_140CDBA20(Character* player)
{
    for (int i = 0; i < 9; ++i)
        Reset(player->weapons[i]);
    for (int i = 0; i < 6; ++i)
        Reset(player->offhands[i]);
}
