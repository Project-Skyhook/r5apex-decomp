// @decomp-flags /d2SSAOptimizer-
#include <cstring>
#include "game/client/entity_root_parent.h"

namespace
{
struct EHandle { u16 m_Index; u16 m_Serial; };
struct CPlayerOffsets { u8 m_pad00[0x3F0]; s32 m_iTeamNum; };
struct CTeamEnt { u8 m_pad00[0xA00]; s32 m_nScoreA00; s32 m_nScoreA04; u8 m_padA08[0x0C]; s32 m_iTeamNum; };
struct TeamOverrideEntry { s32 m_nScoreA; s32 m_nScoreB; u8 m_pad08[0x10]; };
extern "C"
{
    extern EHandle           g_LocalPlayerHandle_14172e9cc;
    extern s32               g_TeamCount_16447cb30;
    extern CTeamEnt**        g_TeamEnts_16447cb18;
    extern byte __ImageBase[];
    void Warning_140464C60(const char*, ...);
}

static FORCEINLINE CPlayerOffsets* GetLocalPlayer()
{
    u32 handle;
    std::memcpy(&handle, &g_LocalPlayerHandle_14172e9cc, sizeof(handle));
    if (handle == ~0u)
        return nullptr;
    const auto& slot = g_entList_141f33f58[static_cast<u16>(handle)];
    auto serial = static_cast<const volatile EHandle&>(g_LocalPlayerHandle_14172e9cc).m_Serial;
    if (slot.serial != serial)
        return nullptr;
    return reinterpret_cast<CPlayerOffsets*>(slot.ent);
}

template<bool Second>
static FORCEINLINE float GetEnemyScore()
{
    CPlayerOffsets* player = GetLocalPlayer();
    if (!player)
        return 0.0f;
    s32 team = player->m_iTeamNum;
    s32 enemyTeam;
    if (team == 2)
        enemyTeam = 3;
    else if (team == 3)
        enemyTeam = 2;
    else
    {
        Warning_140464C60("%s called for team #%d. Can only handle #%d and #%d.\n", "GetBinaryEnemyTeam", team, 2, 3);
        enemyTeam = 0;
    }
    CTeamEnt* found = nullptr;
    for (s32 i = 0; i < g_TeamCount_16447cb30; ++i)
    {
        if (g_TeamEnts_16447cb18[i]->m_iTeamNum == enemyTeam)
        {
            found = g_TeamEnts_16447cb18[i];
            break;
        }
    }
    s64 idx = found->m_iTeamNum;
    byte* base = __ImageBase;
    const auto* overrideScores = reinterpret_cast<const TeamOverrideEntry*>(base + 0x281a0f30);
    _ReadBarrier();
    const bool useOverride = static_cast<u32>(idx) <= 3 && base[0x28590b18 + idx];
    const int value = useOverride
        ? (Second ? overrideScores[idx].m_nScoreB : overrideScores[idx].m_nScoreA)
        : (Second ? found->m_nScoreA04 : found->m_nScoreA00);
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)));
}
}

// @decomp va=0x140905cd0 symbol=GetEnemyTeamScoreA_140905CD0 status=cleaned name=GetEnemyTeamScoreA subsys=client_entities
extern "C" DECOMP_NOINLINE float GetEnemyTeamScoreA_140905CD0()
{
    return GetEnemyScore<false>();
}

// @decomp va=0x140905df0 symbol=GetEnemyTeamScoreB_140905DF0 status=cleaned name=GetEnemyTeamScoreB subsys=client_entities
extern "C" DECOMP_NOINLINE float GetEnemyTeamScoreB_140905DF0()
{
    return GetEnemyScore<true>();
}
