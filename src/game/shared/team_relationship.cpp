#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct TeamRules
{
    u8  pad_00[0x20];
    u64 allyMask[2];  // +0x20
    u64 enemyMask[2]; // +0x30
};

struct GameModeFlag
{
    u8 pad_00[0x19];
    u8 ffa; // +0x19
};

extern "C" TeamRules       g_TeamRules_142302FC0;
extern "C" GameModeFlag*   g_pGameMode_141720698;

struct ServerTeamRules
{
    u8  pad_00[0x8028];
    u64 allyMask[2];  // +0x8028
    u64 enemyMask[2]; // +0x8038
};

struct ServerGameModeFlag
{
    u8 pad_00[0x8022];
    u8 ffa; // +0x8022
};

extern "C" ServerTeamRules       g_TeamRules_142364ea0;
extern "C" ServerGameModeFlag*   g_pGameMode_141724338;

static FORCEINLINE bool HasTeamBit(const u64* bits, u32 team)
{
    if (static_cast<u32>(team) > 0x7f)
        return false;
    return (bits[size_t(team) >> 6] >> (team & 63)) & 1;
}
}

template<class Rules, class Mode>
static FORCEINLINE bool CheckTeams(u32 t1, u32 t2, const Rules& rules, Mode* const& gameMode)
{
    if (HasTeamBit(rules.enemyMask, t1) || HasTeamBit(rules.enemyMask, t2))
        goto endTest;
    if (HasTeamBit(rules.allyMask, t1) && HasTeamBit(rules.allyMask, t2))
        return false;
    {
        u8 ffa = gameMode->ffa;
        if (ffa && (t1 == 0x66 || t2 == 0x66))
            goto endTest;
        if (t1 == t2 || static_cast<u32>(t1) <= 1 || static_cast<u32>(t2) <= 1)
            return false;
        if (!ffa)
            goto endTest;
        const bool c1 = s32(t1) < 2 ? false : s32(t1) < 0x65;
        const bool c2 = s32(t2) < 2 ? false : s32(t2) < 0x65;
        if (c1)
        {
            if (c2 || t2 == 0x65)
                return false;
        }
        else
        {
            if (c2 && t1 == 0x65)
            {
                _ReadBarrier();
                return false;
            }
        }
    }
endTest:
    return true;
}

// @decomp va=0x14082d8a0 symbol=IsEnemyTeam_14082D8A0 status=cleaned name=IsEnemyTeam subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsEnemyTeam_14082D8A0(u32 t1, u32 t2)
{
    return CheckTeams(t1, t2, g_TeamRules_142302FC0, g_pGameMode_141720698);
}

// @decomp va=0x140bb6920 symbol=IsEnemyTeam_140BB6920 status=cleaned name=IsEnemyTeam subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsEnemyTeam_140BB6920(u32 t1, u32 t2)
{
    return CheckTeams(t1, t2, g_TeamRules_142364ea0, g_pGameMode_141724338);
}
