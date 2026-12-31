#include "local_player_lookup.h"

namespace
{
struct TeamPlayer
{
    byte reserved[0x3f0];
    u32 team;
};

extern "C" bool IsFriendlyTeam_Client_14082D9C0(u32 localTeam, u32 requestedTeam);
extern "C" u8 g_AlternateFriendlyColor_141F2B1E0[];
extern "C" u8 g_FriendlyColor_141F117A0[];
extern "C" u8 g_AlternateEnemyColor_141F2F0A0[];
extern "C" u8 g_EnemyColor_1422B4C30[];
}

// @decomp va=0x14063e070 symbol=GetTeamColor_14063E070 status=cleaned name=GetTeamColor subsys=client_entities
extern "C" DECOMP_NOINLINE u8* GetTeamColor_14063E070(u32 team, bool alternate)
{
    u32 localTeam = 2;
    const auto* player = reinterpret_cast<TeamPlayer*>(ClientHandles::ResolveLocalByIndex(ClientHandles::g_LocalPlayer_14172E9CC));
    if (player)
        localTeam = player->team;
    if (IsFriendlyTeam_Client_14082D9C0(localTeam, team))
        return alternate ? g_AlternateFriendlyColor_141F2B1E0 : g_FriendlyColor_141F117A0;
    return alternate ? g_AlternateEnemyColor_141F2F0A0 : g_EnemyColor_1422B4C30;
}
