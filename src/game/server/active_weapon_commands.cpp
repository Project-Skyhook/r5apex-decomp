#include "game/server/entity_slot_handle.h"

namespace
{
struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    u8 gap[0x78 - 0x38];
    u8* edicts;
};
struct Player
{
    u8 reserved[0x16cc];
    ServerHandles::SlotHandle active;
    u8 gap[0x6300 - 0x16d0];
    int state;
};
struct Weapon
{
    u8 reserved[0x58];
    short index;
    u8 gap[0x122c - 0x5a];
    int value;
    u8 pad[0x1b08 - 0x1230];
    int target;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" int g_Client_14D4ECBF4;
extern "C" int GetWeaponValue_14101DA20(Weapon*);
extern "C" void ApplyWeaponValue_14101DA80(Weapon*, int, bool);
extern "C" void ResetWeaponValue_14101DB20(Weapon*, int);

static FORCEINLINE Player* Client(int index, Globals* globals)
{
    Player* player = nullptr;
    if (index <= globals->maxPlayers)
    {
        if (short(index) == -1)
            return nullptr;
        player = reinterpret_cast<Player**>(globals->edicts + 0x3c040)[short(index)];
        if (!player || player->state == 2)
            return nullptr;
    }
    _ReadBarrier();
    return player;
}

static FORCEINLINE Weapon* ActiveWeapon(Globals*& globals)
{
    int index = g_Client_14D4ECBF4 + 1;
    _ReadBarrier();
    if (index <= 0)
        return nullptr;
    globals = g_Globals_14D4EC368;
    Player* player = Client(index, globals);
    if (!player)
        return nullptr;
    return reinterpret_cast<Weapon*>(player->active.Resolve());
}
}

// @decomp va=0x140d8f4f0 size=249 symbol=ResetActiveWeaponValue_140D8F4F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetActiveWeaponValue_140D8F4F0()
{
    Globals* globals;
    Weapon* weapon = ActiveWeapon(globals);
    if (weapon)
    {
        if (weapon->value != weapon->target)
        {
            if (weapon->index != -1)
                _InterlockedOr16(reinterpret_cast<short*>(globals->edicts + 0x40) + weapon->index, 0x200);
            weapon->value = weapon->target;
        }
        ResetWeaponValue_14101DB20(weapon, GetWeaponValue_14101DA20(weapon));
    }
}

// @decomp va=0x140d8f5f0 size=178 symbol=ApplyActiveWeaponValue_140D8F5F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyActiveWeaponValue_140D8F5F0()
{
    Globals* globals;
    Weapon* weapon = ActiveWeapon(globals);
    if (weapon)
        ApplyWeaponValue_14101DA80(weapon, GetWeaponValue_14101DA20(weapon), false);
}
