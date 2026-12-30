// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct NetGlobals
{
    u8 pad_00[0x28];
    float time;
    u8 pad2C[0x10];
    s32 m_nGameMode;
};

struct TeamInfo
{
    u8 pad_00[0x51];
    u8 m_bFlag51;
    u8 pad_52[0xf98 - 0x52];
    s32 mode;
    u8 padF9C[0x1ac8 - 0xf9c];
};
static_assert(sizeof(TeamInfo) == 0x1ac8, "TeamInfo size");

extern "C" NetGlobals* g_pNetGlobals_14171F448;
extern "C" TeamInfo* g_pTeamInfo_16570C5C0;
extern "C" bool Teams_AreAllied_14082D9C0(s32 teamA, s32 teamB);

struct CollideVTable
{
    void* pad00[0x2c0 / 8];
    s32 (*GetTeam)(void*);
    void* pad2c8[(0x4b8 - 0x2c8) / 8];
    bool (*IsPlayer)(void*);
    bool (*IsDead)(void*);
};

struct CollideEnt
{
    CollideVTable* vtbl;
    u8 pad08[0x4d8 - 8];
    s32 field4D8;
    u32 contents;
    u8 pad4E0[0x730 - 0x4e0];
    u8 inactive;
    u8 pad731[0x9e8 - 0x731];
    u64 m_nCollideMask;
    u8 pad9F0[0x1790 - 0x9f0];
    float start;
    float end;
    u8 pad1798[0x19e8 - 0x1798];
    bool enabled;
    u8 pad19E9[0x1a34 - 0x19e9];
    s32 m_nTeamIdx;
};

struct CollisionRule
{
    u8 pad00[0x2488];
    bool sameTeam;
    bool enemyTeam;
    bool neutral;
    bool allowTimed;
};
}

// @decomp va=0x1407be670 symbol=Entity_ShouldCollide_1407BE670 status=cleaned name=Entity_ShouldCollide subsys=client_entities
extern "C" DECOMP_NOINLINE bool Entity_ShouldCollide_1407BE670(CollideEnt* self, CollideEnt* other, s32 group, u32 contentsMask)
{
    if (((group == 6 || group == 8) && other && !g_pTeamInfo_16570C5C0[self->m_nTeamIdx].m_bFlag51 &&
         (self->inactive ||
          (static_cast<u32>(g_pNetGlobals_14171F448->m_nGameMode - 1) <= 1u &&
           (self->vtbl->GetTeam(self) < 2 || Teams_AreAllied_14082D9C0(self->vtbl->GetTeam(self), other->vtbl->GetTeam(other)))) ||
          (other->vtbl->IsPlayer(other) && other->vtbl->IsDead(other)))) ||
        ((contentsMask & 0xeb0000u) && !(self->contents & contentsMask)))
        return false;
    if (self->field4D8 == 1 && !(contentsMask & (1u << 26)))
        return false;
    if (other && !(static_cast<volatile CollideEnt*>(other)->m_nCollideMask & self->m_nCollideMask))
        return false;
    return true;
}

// @decomp va=0x1407be7a0 symbol=MatchCollisionRule_1407BE7A0 status=cleaned name=MatchCollisionRule subsys=client_entities
extern "C" DECOMP_NOINLINE bool MatchCollisionRule_1407BE7A0(CollideEnt* a, CollideEnt* b, CollisionRule* rule, s32 mode)
{
    s32 ta = a->vtbl->GetTeam(a);
    s32 tb = b->vtbl->GetTeam(b);
    if ((u32)ta <= 1u)
    {
        if (!rule->neutral)
            return false;
    }
    else if (tb == ta)
    {
        if (!rule->sameTeam)
            return false;
    }
    else if (!rule->enemyTeam)
        return false;
    if (!(static_cast<volatile CollideEnt*>(b)->m_nCollideMask & a->m_nCollideMask))
    {
        if (a->inactive)
            return false;
        float time = g_pNetGlobals_14171F448->time;
        if (!(time >= a->start && time <= a->end))
            return false;
        if (rule->allowTimed)
            goto allow;
        return false;
    }
    {
        s32 teamMode = g_pTeamInfo_16570C5C0[a->m_nTeamIdx].mode;
        if (teamMode == 3 && mode != 3)
            return false;
        if (teamMode == 4 || mode == 4)
            goto allow;
        if (!a->enabled)
            return false;
        return teamMode == mode;
    }
allow:
    return true;
}

extern "C" u32 g_ModeOffset_142386418;

// @decomp va=0x1408564f0 symbol=CheckClientCollision_1408564F0 status=cleaned name=CheckClientCollision subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckClientCollision_1408564F0(CollideEnt* a, CollideEnt* b, CollisionRule* rule, s32 mode)
{
    auto* data = reinterpret_cast<u8*>(a);
    s32 team = *reinterpret_cast<s32*>(data + 0x3f0);
    s32 otherTeam = b->vtbl->GetTeam(b);
    if (!(static_cast<volatile CollideEnt*>(b)->m_nCollideMask & a->m_nCollideMask))
        return false;
    if (static_cast<u32>(team) <= 1u)
    {
        if (!rule->neutral)
            return false;
    }
    else if (otherTeam == team)
    {
        if (!rule->sameTeam)
            return false;
    }
    else if (!rule->enemyTeam)
        return false;
    if (!a->inactive)
    {
        float time = g_pNetGlobals_14171F448->time;
        if (time >= a->start && time <= a->end && !rule->allowTimed)
            return false;
    }
    u8* fields = *reinterpret_cast<u8**>(data + 0x2240);
    s32 teamMode = *reinterpret_cast<s32*>(fields + g_ModeOffset_142386418);
    if (teamMode == 3 && mode != 3)
        return false;
    if (teamMode != 4 && mode != 4 && teamMode != mode)
        return false;
    return true;
}
