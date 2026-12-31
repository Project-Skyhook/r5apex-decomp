// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "game/server/player_lookup.h"

namespace
{
struct SearchFilter
{
    using VisitFn = bool (*)(SearchFilter*, u8*);
    VisitFn* vtbl;
    u8* m_pEntity;
    float m_flDistSq;
    s32 m_nTeam;
    Vector* m_pOrigin;
};

extern "C"
{
extern SearchFilter::VisitFn g_vtbl_SearchFilter_14150BE58[];
extern u8** g_pEntList_1657894A8;
extern s32 g_nEntListCount_1657894C0;
void CalcAbsOrigin_140D00790(u8*);
u8* Entity_ValidateAI_140CB2310(u8*);
}
}

// @decomp va=0x140cb5be0 size=314 status=cleaned symbol=VisitAIQueryEntities_140CB5BE0 name=VisitAIQueryEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void VisitAIQueryEntities_140CB5BE0(u8* entity, float radius)
{
    u8* ent = Entity_ValidateAI_140CB2310(entity);
    if (!ent)
        return;
    SearchFilter filter;
    filter.vtbl = g_vtbl_SearchFilter_14150BE58;
    filter.m_pEntity = ent;
    filter.m_flDistSq = radius * radius;
    filter.m_nTeam = *reinterpret_cast<s32*>(ent + 0x594);
    if (u8(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(ent);
    filter.m_pOrigin = reinterpret_cast<Vector*>(ent + 0x450);

    s32 count = g_nEntListCount_1657894C0;
    u8** current = count > 0 ? g_pEntList_1657894A8 : nullptr;
    s32 i = 0;
    if (count > 0)
    {
        do
        {
            u8* item = *current;
            if (!(item[0x230] & 1) && !item[0x499])
            {
                if (!filter.vtbl[0](&filter, item))
                    break;
            }
            count = g_nEntListCount_1657894C0;
            ++i;
            ++current;
        } while (i < count);
    }

    for (s32 i = 1; i <= ServerPlayers::gpGlobals_14D4EC368->maxClients; ++i)
    {
        u8* pl = ServerPlayers::GetPlayerByIndex(i);
        if (!pl)
            continue;
        if (*reinterpret_cast<s32*>(pl + 0x6300) == 2)
            continue;
        if (*reinterpret_cast<u32*>(pl + 0x230) & 1)
            continue;
        if (!pl[0x6E39])
            continue;
        if (!filter.vtbl[0](&filter, pl))
            break;
    }
}
