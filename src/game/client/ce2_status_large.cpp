// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: HasPassive, GetPlayerStat, C_Player::SetSafeHealthFrac.
// ---------------------------------------------------------------------------

struct PlayerStatus
{
    byte pad[0x38];
    int index;
    byte pad2[0x2328 - 0x3c];
    u64 passives[2];
    byte pad3[0x3bdc - 0x2338];
    float safeHealthFrac;
};

struct PlayerStatTable
{
    byte pad[0x1410];
    int stats[14][129];
};

extern "C"
{
    void ScriptError_1408DDB70(const char*, ...);
    extern bool g_useLocalStats_167F507EC;
    extern int g_localStats_1641FF7F0[14][129];
    extern PlayerStatTable *g_playerStats_14D414740;
}

// @decomp va=0x14066f9a0 symbol=HasPassive_14066F9A0 status=cleaned name=HasPassive subsys=client_entities
extern "C" bool HasPassive_14066F9A0(PlayerStatus *player, int passive)
{
    if (passive < 0 || passive >= 128)
    {
        ScriptError_1408DDB70("Passive %d out of max range [0-%d)\n", passive, 128);
        return false;
    }
    return (player->passives[u64(unsigned(passive)) >> 6] & (1ull << (passive & 63))) != 0;
}

// @decomp va=0x14067e540 symbol=GetPlayerStat_14067E540 status=cleaned name=GetPlayerStat subsys=client_entities
extern "C" int GetPlayerStat_14067E540(PlayerStatus *player, int stat)
{
    if (stat < 0 || stat >= 14)
    {
        ScriptError_1408DDB70("Stat index %i is invalid", stat);
        return 0;
    }
    int client = player->index;
    return g_useLocalStats_167F507EC ? g_localStats_1641FF7F0[stat][client]
                                    : g_playerStats_14D414740->stats[stat][client];
}

// @decomp va=0x14067e5a0 symbol=SetSafeHealthFrac_14067E5A0 status=cleaned name=C_Player::SetSafeHealthFrac subsys=client_entities
extern "C" void SetSafeHealthFrac_14067E5A0(PlayerStatus *player, float fraction)
{
    if (fraction <= 0.0f)
        ScriptError_1408DDB70("Safe health fraction must be greater than zero.");
    player->safeHealthFrac = fraction;
}
