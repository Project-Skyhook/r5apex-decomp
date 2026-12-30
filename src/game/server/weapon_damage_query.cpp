// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct CGlobalVars
{
    u8 pad[0x3c];
    s32 gameMode;
};
extern "C" CGlobalVars* gpGlobals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void WeaponStatsInit_140C5DD30(void*, void*);
extern "C" bool ApplyMods_140C76CE0(u32, void*, byte*, bool, bool, int);
extern "C" float CalcDamageCore_140C38490(s32 targetType, void* victim, void* def, void* stats, float dist);
}

// @decomp va=0x140c5dbc0 size=357 symbol=CalcWeaponDamage_140C5DBC0 status=cleaned name=sub_140c5dbc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float CalcWeaponDamage_140C5DBC0(u8* attacker, u8* victim, u8* weapon, float dist, s32 mods)
{
    if (!attacker)
    {
        DevWarning_8ddb70("CalcWeaponDamage: invalid attacker\n");
        return 0.0f;
    }
    if (!victim)
    {
        DevWarning_8ddb70("CalcWeaponDamage: invalid victim\n");
        return 0.0f;
    }
    u8* w = weapon ? static_cast<u8*>((*reinterpret_cast<void* (**)(u8*)>(*reinterpret_cast<u8**>(weapon) + 0x250))(weapon)) : nullptr;
    if (!w)
    {
        DevWarning_8ddb70("CalcWeaponDamage: invalid weapon\n");
        return 0.0f;
    }
    s32 attackerType = 0;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(attacker) + 0x2e8))(attacker))
        attackerType = 1;
    else if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(attacker) + 0x230))(attacker))
        attackerType = 2;
    void* def = *reinterpret_cast<void**>(w + 0x15a8);
    u8 stats[0x1150];
    WeaponStatsInit_140C5DD30(stats, w + 0x17e0);
    if (mods != 0)
    {
        s32 mode = gpGlobals_14D4EC368->gameMode;
        s32 combined = (*reinterpret_cast<s32*>(w + 0x157c) | *reinterpret_cast<s32*>(w + 0x1574) | mods);
        ApplyMods_140C76CE0(combined, def, stats, mode == 3, mode == 2, mods);
    }
    return CalcDamageCore_140C38490(attackerType, victim, def, stats, dist);
}
