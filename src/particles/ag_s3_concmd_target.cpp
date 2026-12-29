// Console command handler operating on local player and target entity index.
#include "tier0/platform.h"

struct EntInfoSlot
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u8 pad_0c[0x30 - 0x0c];
};
static_assert(sizeof(EntInfoSlot) == 0x30, "EntInfoSlot size");

struct PlayerObj
{
    u8 pad_00[0x6300];
    s32 m_nState;           // +0x6300
};

struct NetClientList
{
    u8 pad_00[0x3c040];
    PlayerObj* m_Players[1];
};

struct NetGlobals
{
    u8 pad_00[0x34];
    s32 m_nMaxClients;      // +0x34
    u8 pad_38[0x78 - 0x38];
    NetClientList* m_pClients; // +0x78
};

struct CCommand
{
    u8 pad_00[0x04];
    s32 m_nArgc;            // +0x04
    u8 pad_08[0x410 - 0x08];
    const char* m_ppArgv[64]; // +0x410
};

extern "C" s32 g_nLocalPlayerSlot_14D4ECBF4;
extern "C" NetGlobals* g_pNetGlobals_14D4EC368;
extern "C" EntInfoSlot g_EntList_14241F1A8[];
extern "C" const char g_EmptyStr_141324120[];
extern "C" s32 atoi_1411ADD80(const char* s);
extern "C" bool Player_HasTarget_140BF45D0(PlayerObj* player);
extern "C" void Player_ClearTarget_140BF3F80(PlayerObj* player);
extern "C" void Player_SetTarget_140BF3490(PlayerObj* player, void* ent);
extern "C" void Player_OnTargetChanged_140BF4380(PlayerObj* player);

static FORCEINLINE PlayerObj* GetPlayer(s32 index)
{
    if (index > 0)
    {
        PlayerObj* p = nullptr;
        NetGlobals* g = g_pNetGlobals_14D4EC368;
        if (index <= g->m_nMaxClients)
        {
            s16 idx = static_cast<s16>(index);
            if (idx == -1)
                return nullptr;
            p = g->m_pClients->m_Players[idx];
            if (!p || p->m_nState == 2)
                return nullptr;
        }
        return p;
    }
    return nullptr;
}

static FORCEINLINE const char* GetArg(const CCommand* args, s32 idx)
{
    if (idx >= args->m_nArgc)
        return g_EmptyStr_141324120;
    return args->m_ppArgv[idx];
}

// @decomp va=0x140bacc50 symbol=ConCmd_SetTarget_140BACC50 status=cleaned name=ConCmd_SetTarget subsys=particles
extern "C" DECOMP_NOINLINE void ConCmd_SetTarget_140BACC50(const CCommand* args)
{
    PlayerObj* player = GetPlayer(g_nLocalPlayerSlot_14D4ECBF4 + 1);
    s32 entIdx = atoi_1411ADD80(GetArg(args, 1));
    bool hasTarget = Player_HasTarget_140BF45D0(player);
    if (entIdx <= 0)
    {
        if (hasTarget)
            Player_ClearTarget_140BF3F80(player);
    }
    else if (!hasTarget)
    {
        EntInfoSlot* slot = &g_EntList_14241F1A8[static_cast<s64>(entIdx)];
        if (slot && slot->m_pEntity)
        {
            Player_SetTarget_140BF3490(player, slot->m_pEntity);
            Player_OnTargetChanged_140BF4380(player);
        }
    }
}
