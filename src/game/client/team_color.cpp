#include "tier0/index_bits.h"
#include "game/client/local_player_handle.h"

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

static FORCEINLINE TeamPlayer* ResolveTeamPlayer(const ClientHandles::LocalPlayerHandle& handle)
{
    if (handle.value == ~0u)
        return nullptr;

    const unsigned index = IndexOps::ThroughCarry<unsigned>(handle.fields.index);
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[index];
    if (entry.serial == handle.fields.serial)
        return reinterpret_cast<TeamPlayer*>(entry.entity);
    return nullptr;
}
}

// @decomp va=0x14063e070 symbol=GetTeamColor_14063E070 status=cleaned name=GetTeamColor subsys=client_entities
extern "C" DECOMP_NOINLINE u8* GetTeamColor_14063E070(u32 team, bool alternate)
{
    u32 localTeam = 2;
    const auto* player = ResolveTeamPlayer(ClientHandles::g_LocalPlayer_14172E9CC);
    if (player)
        localTeam = player->team;
    if (IsFriendlyTeam_Client_14082D9C0(localTeam, team))
        return alternate ? g_AlternateFriendlyColor_141F2B1E0 : g_FriendlyColor_141F117A0;
    return alternate ? g_AlternateEnemyColor_141F2F0A0 : g_EnemyColor_1422B4C30;
}
