// Client entity exact-matched zero-call leaf helpers.
#include "tier0/platform.h"

namespace
{
struct UserCmd_le
{
    s32 m_nCommandNumber;
    u8 pad04[0x27C];
};
static_assert(sizeof(UserCmd_le) == 0x280, "UserCmd size");

struct PerUser_7054b0_le
{
    u8 pad00[0xF8];
    UserCmd_le* m_pCmds;
    u8 pad100[0xD30];
};
static_assert(sizeof(PerUser_7054b0_le) == 0xE30, "PerUser size");

struct Pair_71b5e0_le
{
    s32 m_nVal;
    s32 m_nKey;
};

struct PairStore_71b5e0_le
{
    s32 pad00;
    s32 m_nCount;
    s32 pad08;
    Pair_71b5e0_le m_arr[64];
};

struct Player_8056d0_le
{
    u8 pad00[0x2240];
    u8* m_pData2240;
};

struct Move_8056d0_le
{
    u8 pad00[0x08];
    Player_8056d0_le* m_pPlayer;
};

extern "C" {
    extern PairStore_71b5e0_le g_Pairs_71b5e0_le;
    extern u32 g_nDuckA_8056d0_le;
    extern u32 g_nDuckB_8056d0_le;
    extern u32 g_nStandA_8056d0_le;
    extern u32 g_nStandB_8056d0_le;
}
} // namespace

// @decomp va=0x1407054b0 size=78 status=cleaned symbol=CInput_GetUserCmd
extern "C" DECOMP_NOINLINE UserCmd_le* CInput_GetUserCmd(PerUser_7054b0_le* self, s32 slot, s32 seq)
{
    PerUser_7054b0_le* user = (slot == -1) ? self : &self[slot];
    UserCmd_le* cmd = &user->m_pCmds[seq % 750];
    if (cmd->m_nCommandNumber != seq)
        return nullptr;
    return cmd;
}

// @decomp va=0x14071b5e0 size=99 status=cleaned symbol=UpdateMaxPair_71b5e0
extern "C" DECOMP_NOINLINE void UpdateMaxPair_71b5e0(s32* pKey, s32 val)
{
    for (s32 i = 0; i < g_Pairs_71b5e0_le.m_nCount; ++i)
    {
        if (g_Pairs_71b5e0_le.m_arr[i].m_nKey == *pKey)
        {
            g_Pairs_71b5e0_le.m_arr[i].m_nVal = (g_Pairs_71b5e0_le.m_arr[i].m_nVal > val) ? g_Pairs_71b5e0_le.m_arr[i].m_nVal : val;
            return;
        }
    }
    g_Pairs_71b5e0_le.m_arr[g_Pairs_71b5e0_le.m_nCount].m_nKey = *pKey;
    g_Pairs_71b5e0_le.m_arr[g_Pairs_71b5e0_le.m_nCount].m_nVal = val;
    ++g_Pairs_71b5e0_le.m_nCount;
}

// @decomp va=0x1408056d0 size=53 status=cleaned symbol=GetPlayerViewOffset_8056d0
extern "C" DECOMP_NOINLINE void* GetPlayerViewOffset_8056d0(Move_8056d0_le* self, bool ducked)
{
    u8* d = self->m_pPlayer->m_pData2240;
    return ducked ? (d + g_nDuckA_8056d0_le + g_nDuckB_8056d0_le) : (d + g_nStandA_8056d0_le + g_nStandB_8056d0_le);
}
