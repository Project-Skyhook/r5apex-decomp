#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct WeaponInventory
{
    byte pad[8];
    u32 handles[9];
    u32 secondaryHandles[6];
};

struct WeaponInfo
{
    byte pad[0x264];
    int category;
};

struct Character
{
    byte pad[0x1688];
    WeaponInventory inventory;
};
struct GameRules { byte reserved[0x3c]; int mode; };
struct Settings
{
    struct Methods
    {
        void* pad[0x2e0 / 8];
        const char* (*Get)(Settings*, const char*);
    }* methods;
};
extern "C" GameRules* globals_14D4EC368;
extern "C" Settings* settings_14D4EC388;
}

// @decomp va=0x140cd7a90 symbol=Player_FindFreeWeaponSlot_140CD7A90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 Player_FindFreeWeaponSlot_140CD7A90(Character* self, const WeaponInfo* info)
{
    auto occupied = [](u32 handle) {
        if (IndexOps::ThroughCarry(handle) == ~0u)
            return false;
        const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
        return slot.serial == (IndexOps::ThroughCarry(handle) >> 16) && slot.entity;
    };
    if (info->category == 2)
    {
        if (occupied(self->inventory.handles[4]))
            return 0xff;
        return 4;
    }

    int limit;
    if (globals_14D4EC368->mode == 3)
        limit = 2;
    else
    {
        Settings* settings = settings_14D4EC388;
        const char* enabled = settings->methods->Get(settings, "enable_three_weapons");
        limit = !enabled || *enabled == '1' ? 4 : 2;
    }
    for (int i = 0; i < limit; ++i)
    {
        if (!occupied(self->inventory.handles[i]))
            return u8(i);
    }
    return 0xff;
}
