// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// CHLClient entity-list query helpers (LTCG).
#include "tier0/platform.h"

namespace
{
struct GlobalVars_cl
{
    u8 pad00[0x34];
    s32 m_maxClients;
};

struct EntInfo_cl
{
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0C[0x14];
};

struct PlayerSub_cl
{
    u8 pad00[0x2220];
    void* m_pObj2220;
};

struct PlayerSubWithIdx_cl
{
    u8 pad00[0x38];
    s32 m_nIdx38;
    u8 pad3C[0x2220 - 0x3C];
    void* m_pObj2220;
};

struct PlayerVtbl_cl
{
    u8 pad00[0x550];
    PlayerSub_cl* (*GetSub)(void* self);
};
struct Player_cl { PlayerVtbl_cl* vtbl; };

struct EntVtbl_cl
{
    u8 pad00[0x30];
    Player_cl* (*GetPlayer)(void* self);
};
struct Ent_cl { EntVtbl_cl* vtbl; };

extern "C" {
    extern GlobalVars_cl* g_pGlobals_cl;
    extern EntInfo_cl g_EntList_cl[0x4000];
    extern void* g_pCacheMgr_cl;
    extern const char* g_strSink_cl(s32 idx);
    extern DECOMP_NOINLINE const char* GetCachedStr_14068db80(void* unused, s32 idx)
    {
        (void)unused;
        return g_strSink_cl(idx);
    }
}

static __forceinline Ent_cl* GetClientEntity_cl(s32 i)
{
    if (i >= 1 && i <= g_pGlobals_cl->m_maxClients)
    {
        s64 idx = static_cast<s64>(i);
        if (idx <= -2)
            return static_cast<Ent_cl*>(g_EntList_cl[0x3FFF - idx].m_pEntity);
        else if (idx >= 0)
            return static_cast<Ent_cl*>(g_EntList_cl[idx].m_pEntity);
    }
    return nullptr;
}
} // namespace

// @decomp va=0x1405c1fd0 size=217 status=cleaned symbol=CHLClient_GetAllSubObjects
extern "C" DECOMP_NOINLINE void CHLClient_GetAllSubObjects(void* /*self*/, s32* outCount, void** outList)
{
    *outCount = 0;
    for (s32 i = 1; i <= g_pGlobals_cl->m_maxClients; ++i)
    {
        Ent_cl* e = GetClientEntity_cl(i);
        if (e)
        {
            Player_cl* p = e->vtbl->GetPlayer(e);
            if (p)
            {
                PlayerSub_cl* s = p->vtbl->GetSub(p);
                if (s && s->m_pObj2220)
                {
                    outList[(*outCount)++] = s->m_pObj2220;
                }
            }
        }
    }
}

// @decomp va=0x1405c2180 size=225 status=cleaned symbol=CHLClient_FindSubObjectName
extern "C" DECOMP_NOINLINE const char* CHLClient_FindSubObjectName(void* /*self*/, void* target)
{
    for (s32 i = 1; i <= g_pGlobals_cl->m_maxClients; ++i)
    {
        Ent_cl* e = GetClientEntity_cl(i);
        if (e)
        {
            Player_cl* p = e->vtbl->GetPlayer(e);
            if (p)
            {
                PlayerSubWithIdx_cl* s = reinterpret_cast<PlayerSubWithIdx_cl*>(p->vtbl->GetSub(p));
                if (s && s->m_pObj2220 == target)
                {
                    if (g_pCacheMgr_cl)
                        return GetCachedStr_14068db80(g_pCacheMgr_cl, s->m_nIdx38);
                    return "";
                }
            }
        }
    }
    return nullptr;
}
