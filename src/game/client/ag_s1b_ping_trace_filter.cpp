// C_PingTraceFilter::ShouldHitEntity implementation.
#include "tier0/platform.h"

namespace PingTraceFilterImpl
{
struct C_BaseEntityVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeamNumber)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
};

struct IHandleEntityVtbl
{
    u8 m_pad00[0x30];
    C_BaseEntity* (*GetBaseEntity)(void* self);
};

struct IHandleEntity
{
    IHandleEntityVtbl* vtbl;
    s32 m_nEntIndex; // +0x08
};

struct IEntityListVtbl
{
    u8 m_pad00[0x28];
    IHandleEntity* (*GetHandleEntity)(void* self, const s32* index);
};

struct IEntityList
{
    IEntityListVtbl* vtbl;
};

struct C_PingTraceFilter
{
    u8 m_pad00[0x10];
    void* m_pInnerFilter;  // +0x10
    void* m_pPassEntity;   // +0x18
    s32 m_nCollisionGroup; // +0x20
    u8 m_pad24[0x04];
    s32 m_nTeam;           // +0x28
};

extern "C" IEntityList g_EntityList_1421B3FA8;
extern "C" bool BaseTraceFilter_ShouldHit_1408ADFF0(
    IHandleEntity* ent, void* inner, void* passEnt, s32 mask, s32 colGroup);
extern "C" bool TeamIsFriendly_14082D9C0(s32 teamA, s32 teamB);
} // namespace PingTraceFilterImpl

using namespace PingTraceFilterImpl;

// @decomp va=0x1408b5fb0 symbol=PingTraceFilter_ShouldHitEntity_1408B5FB0 status=cleaned name=C_PingTraceFilter::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool PingTraceFilter_ShouldHitEntity_1408B5FB0(
    C_PingTraceFilter* self, IHandleEntity* handleEnt, s32 contentsMask)
{
    if (!BaseTraceFilter_ShouldHit_1408ADFF0(handleEnt, self->m_pInnerFilter, self->m_pPassEntity, contentsMask, self->m_nCollisionGroup))
        return false;

    s32 idx = handleEnt->m_nEntIndex;
    IHandleEntity* found = g_EntityList_1421B3FA8.vtbl->GetHandleEntity(&g_EntityList_1421B3FA8, &idx);
    C_BaseEntity* ent = found ? found->vtbl->GetBaseEntity(found) : nullptr;
    s32 team = ent->vtbl->GetTeamNumber(ent);
    return !TeamIsFriendly_14082D9C0(team, self->m_nTeam);
}
