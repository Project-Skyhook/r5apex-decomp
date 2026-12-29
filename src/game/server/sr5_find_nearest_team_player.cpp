#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" void sub_140D00790(void* ent);

extern "C" u8 g_Global_14D4EC368[];

struct CEntList_FN
{
    u8 _pad00[0x3C040];
    u8* m_pPlayers[128];
};

struct CGlobalVars_FN
{
    u8 _pad00[0x34];
    s32 maxClients;       // 0x34
    u8 _pad38[0x40];
    CEntList_FN* m_pList; // 0x78
};

struct CPlayer_FN
{
    u8 _pad00[0x230];
    u32 m_iEFlags;         // 0x230
    u8 _pad234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
    u8 _pad45C[0x138];
    s32 m_iTeamNum;        // 0x594
    u8 _pad598[0x5D68];
    s32 m_lifeState;       // 0x6300
};

// @decomp va=0x140e37320 symbol=FindNearestTeamPlayer status=cleaned name=sub_140e37320 subsys=server_and_world
extern "C" DECOMP_NOINLINE CPlayer_FN* FindNearestTeamPlayer(const Vector* pos, s32 team)
{
    CGlobalVars_FN* gpGlobals = *reinterpret_cast<CGlobalVars_FN**>(g_Global_14D4EC368);
    CPlayer_FN* best = nullptr;
    float bestDist = 999999.0f;
    CPlayer_FN* first = nullptr;
    s32 count = gpGlobals->maxClients;
    if (count < 1 || ((first = reinterpret_cast<CPlayer_FN*>(gpGlobals->m_pList->m_pPlayers[1])) != nullptr && first->m_lifeState != 2))
        best = first;

    for (s32 i = 1; i <= gpGlobals->maxClients; ++i)
    {
        if (i <= 0 || i > gpGlobals->maxClients || static_cast<s16>(i) == -1)
            continue;

        CPlayer_FN* ent = reinterpret_cast<CPlayer_FN*>(gpGlobals->m_pList->m_pPlayers[static_cast<s16>(i)]);
        if (!ent || ent->m_lifeState == 2 || ent->m_iTeamNum != team)
            continue;

        if (static_cast<u8>(ent->m_iEFlags >> 11) & 1)
        {
            sub_140D00790(ent);
            gpGlobals = *reinterpret_cast<CGlobalVars_FN**>(g_Global_14D4EC368);
        }

        float dx = ent->m_vecAbsOrigin.x - pos->x;
        float dy = ent->m_vecAbsOrigin.y - pos->y;
        float dz = ent->m_vecAbsOrigin.z - pos->z;
        float distSq = (dy * dy + dx * dx) + dz * dz;
        if (bestDist > distSq)
        {
            best = ent;
            bestDist = distSq;
        }
    }

    return best;
}
