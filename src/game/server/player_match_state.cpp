#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    byte pad[0x40];
    int tick;
    byte gap[0x78 - 0x44];
    short* flags;
};

extern "C" ServerGlobals* g_server_14D4EC368;

struct MatchMetrics
{
    int shotsFired;
    int shotsHit;
    int level;
    int matches;
    int wins;
    int winsWithFriends;
    int timesJumpmaster;
    int winsAsJumpmaster;
    int damage;
    int damageTaken;
    int kills;
    int teamworkKills;
    int timesRevivedAlly;
};

struct Player
{
    byte pad[0x58];
    short edict;
    byte gap[0x62a8 - 0x5a];
    bool m_isValidChaseObserverTarget;
    byte gap2[0x6910 - 0x62a9];
    bool m_highSpeedViewmodelAnims;
    byte gap3[0x6d48 - 0x6911];
    u32 m_viewConeParity;
    int m_lastViewConeParityTick;
    byte gap4[0x6d64 - 0x6d50];
    Vector m_viewConeRelativeAngleMin;
    Vector m_viewConeRelativeAngleMax;
    byte gap5[0x6d94 - 0x6d7c];
    MatchMetrics m_matchMetrics;
    byte gap6[0x78f4 - 0x6dc8];
    bool m_sendMovementCallbacks;
    bool m_sendInputCallbacks;
};

extern "C" void UpdateViewCone_140DC5410(Player*);
}

// @decomp va=0x140dd4b30 size=105 symbol=AdvanceViewConeParity_140DD4B30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void AdvanceViewConeParity_140DD4B30(Player* player)
{
    ServerGlobals* globals = g_server_14D4EC368;
    if (player->m_lastViewConeParityTick < globals->tick)
    {
        u32 parity = (player->m_viewConeParity + 1) & 15;
        if (player->m_viewConeParity != parity)
        {
            if (player->edict != -1)
            {
                _InterlockedOr16(globals->flags + player->edict + 32, 0x200);
                globals = g_server_14D4EC368;
            }
            player->m_viewConeParity = parity;
        }
        player->m_lastViewConeParityTick = globals->tick;
        UpdateViewCone_140DC5410(player);
    }
}

// @decomp va=0x140dd4d00 size=13 symbol=SetViewConeMinPitch_140DD4D00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetViewConeMinPitch_140DD4D00(Player* player, float angle)
{
    player->m_viewConeRelativeAngleMin.x = angle;
    AdvanceViewConeParity_140DD4B30(player);
}

// @decomp va=0x140dd4d10 size=13 symbol=SetViewConeMaxPitch_140DD4D10 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetViewConeMaxPitch_140DD4D10(Player* player, float angle)
{
    player->m_viewConeRelativeAngleMax.x = angle;
    AdvanceViewConeParity_140DD4B30(player);
}

// @decomp va=0x140dd4d20 size=13 symbol=SetViewConeMinYaw_140DD4D20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetViewConeMinYaw_140DD4D20(Player* player, float angle)
{
    player->m_viewConeRelativeAngleMin.y = angle;
    AdvanceViewConeParity_140DD4B30(player);
}

// @decomp va=0x140dd4d30 size=13 symbol=SetViewConeMaxYaw_140DD4D30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetViewConeMaxYaw_140DD4D30(Player* player, float angle)
{
    player->m_viewConeRelativeAngleMax.y = angle;
    AdvanceViewConeParity_140DD4B30(player);
}

// @decomp va=0x140d89520 size=7 symbol=SetSendMovementCallbacks_140D89520 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSendMovementCallbacks_140D89520(Player* player, bool enabled)
{
    player->m_sendMovementCallbacks = enabled;
}

// @decomp va=0x140d89530 size=7 symbol=SetSendInputCallbacks_140D89530 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSendInputCallbacks_140D89530(Player* player, bool enabled)
{
    player->m_sendInputCallbacks = enabled;
}

// @decomp va=0x140dd63c0 size=7 symbol=SetIsValidChaseObserverTarget_140DD63C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIsValidChaseObserverTarget_140DD63C0(Player* player, bool enabled)
{
    player->m_isValidChaseObserverTarget = enabled;
}

// @decomp va=0x140d88f90 size=8 symbol=HighSpeedViewmodelAnims_140D88F90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HighSpeedViewmodelAnims_140D88F90(const Player* player)
{
    return player->m_highSpeedViewmodelAnims;
}

// @decomp va=0x140dddc60 size=7 symbol=SetMatchLevel_140DDDC60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMatchLevel_140DDDC60(Player* player, int level)
{
    player->m_matchMetrics.level = level;
}

// @decomp va=0x140dddc70 size=7 symbol=SetMatchRevives_140DDDC70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMatchRevives_140DDDC70(Player* player, int timesRevivedAlly)
{
    player->m_matchMetrics.timesRevivedAlly = timesRevivedAlly;
}

// @decomp va=0x140dddc80 size=14 symbol=SetMatchShots_140DDDC80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMatchShots_140DDDC80(Player* player, int shotsFired, int shotsHit)
{
    player->m_matchMetrics.shotsFired = shotsFired;
    player->m_matchMetrics.shotsHit = shotsHit;
}

// @decomp va=0x140dddc90 size=14 symbol=SetMatchKills_140DDDC90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMatchKills_140DDDC90(Player* player, int kills, int teamworkKills)
{
    player->m_matchMetrics.kills = kills;
    player->m_matchMetrics.teamworkKills = teamworkKills;
}

// @decomp va=0x140dddca0 size=14 symbol=SetMatchDamage_140DDDCA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMatchDamage_140DDDCA0(Player* player, int damage, int damageTaken)
{
    player->m_matchMetrics.damage = damage;
    player->m_matchMetrics.damageTaken = damageTaken;
}

// @decomp va=0x140dddc30 size=41 symbol=SetMatchHistory_140DDDC30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMatchHistory_140DDDC30(Player* player, int matches, int wins, int friends, int jumpmaster, int jumpmasterWins)
{
    MatchMetrics& stats = player->m_matchMetrics;
    stats.matches = matches;
    stats.wins = wins;
    stats.winsWithFriends = friends;
    stats.timesJumpmaster = jumpmaster;
    stats.winsAsJumpmaster = jumpmasterWins;
}
