// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct CBaseEnt
{
    u8 pad00[0x594];
    s32 m_iTeamNum;
    u8 pad598[0x102c - 0x598];
    s32 m_nFilterTeam;
    u8 pad1030[0x6300 - 0x1030];
    s32 m_nState6300;
};

struct CGlobalVars
{
    u8 pad00[0x34];
    s32 maxClients;
    u8 pad38[0x40];
    u8* pEdicts;
};

struct BitMask128
{
    u64 bits[2];
};

struct CEngineServerVtbl
{
    u8 pad00[0x3c0];
    const BitMask128* (*GetDefaultMask)(void*);
};

struct CEngineServer
{
    CEngineServerVtbl* vtable;
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern CEngineServer* g_pEngineServer_14D4EC388;
}
}

// @decomp va=0x140c03190 size=190 symbol=PlayerTasklist_GetRecipientMask status=cleaned name=CPlayerTasklist::GetRecipientMask subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayerTasklist_GetRecipientMask(CBaseEnt* self, BitMask128* out)
{
    if (self->m_nFilterTeam == -1)
    {
        *out = *g_pEngineServer_14D4EC388->vtable->GetDefaultMask(g_pEngineServer_14D4EC388);
        return;
    }
    memset(out, 0, sizeof(*out));
    for (u32 i = 0; static_cast<s32>(i) < gpGlobals_14D4EC368->maxClients; i++)
    {
        s32 entIdx = i + 1;
        if (entIdx > 0 && static_cast<s32>(i) < gpGlobals_14D4EC368->maxClients && static_cast<s16>(entIdx) != -1)
        {
            CBaseEnt* player = *reinterpret_cast<CBaseEnt**>(
                gpGlobals_14D4EC368->pEdicts + static_cast<s64>(static_cast<s16>(entIdx)) * 8 + 0x3c040);
            if (player && player->m_nState6300 != 2 && player->m_iTeamNum == self->m_nFilterTeam)
                out->bits[i >> 6] |= (1ull << (i & 63));
        }
    }
}
