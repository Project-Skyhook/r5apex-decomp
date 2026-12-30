#include "tier0/platform.h"

extern "C" u64 g_ClientTeams_142302FC0[];
extern "C" u8* g_Global_142319848;
extern "C" bool TeamCheck_14082D8A0(u32 teamA, u32 teamB);

static FORCEINLINE bool IsTeamBitSet(u64* bits, u32 team)
{
    if (team > 0x7Fu)
        return false;
    return (bits[team >> 6] >> (team & 0x3F)) & 1;
}

// @decomp va=0x14082d9c0 symbol=IsFriendlyTeam_Client status=cleaned name=IsFriendlyTeam_Client subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsFriendlyTeam_Client(u32 teamA, u32 teamB)
{
    if (!TeamCheck_14082D8A0(teamA, teamB))
    {
        if (IsTeamBitSet(&g_ClientTeams_142302FC0[4], teamA) && IsTeamBitSet(&g_ClientTeams_142302FC0[4], teamB))
            return true;
        if (teamA == teamB)
            return teamA != 0 || *reinterpret_cast<s32*>(g_Global_142319848 + 108) != 0;
        if (teamA > 1 && teamB > 1)
            return true;
    }
    return false;
}
