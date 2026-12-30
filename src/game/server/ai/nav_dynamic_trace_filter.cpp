#include <intrin.h>
#include "tier0/platform.h"

namespace TraceFilterNavDyn
{
struct Mover
{
    byte pad00[0x139c];
    u32 m_fFlags; // +0x139c
};

struct PhysicsObj;
struct PhysicsMethods
{
    void* reserved[0xb8 / 8];
    bool (*IsMoveable)(PhysicsObj*);
};
struct PhysicsObj { PhysicsMethods* methods; };

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x300];
    u8 m_MoveType;       // +0x308
    byte pad309[0xaf];
    PhysicsObj* m_pPhys; // +0x3b8
    byte pad3C0[0x1d4];
    u32 m_iTeamNum;      // +0x594
};

struct Filter
{
    byte pad00[0x10];
    void* m_pPassEnt;     // +0x10
    void* m_pPassEnt2;    // +0x18
    u32 m_nCollisionGrp;  // +0x20
    u32 m_pad24;
    u8 m_bCheckPhys;      // +0x28
    byte pad29[0x07];
    BaseEntity* m_pOwner; // +0x30
};

extern "C" bool IsFriendlyTeam_Impl(u32 teamA, u32 teamB);
extern "C" bool BaseTraceShouldHit_140C412D0(BaseEntity* ent, void* pass1, void* pass2, u32 contentsMask, u32 collisionGroup);

using GetMoverFn = Mover* (*)(BaseEntity*);
using BoolFn = bool (*)(BaseEntity*);
} // namespace TraceFilterNavDyn

// @decomp va=0x140cb7610 size=231 symbol=CTraceFilterNavDynamicOnly_ShouldHit_140CB7610 status=cleaned name=CTraceFilterNavDynamicOnly::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterNavDynamicOnly_ShouldHit_140CB7610(TraceFilterNavDyn::Filter* self, TraceFilterNavDyn::BaseEntity* ent, u32 contentsMask)
{
    using namespace TraceFilterNavDyn;
    if (!ent)
        return false;

    Mover* mover = reinterpret_cast<GetMoverFn>(ent->vtbl[0x278 / 8])(ent);
    if (mover && (mover->m_fFlags & 2))
        return true;

    if (self->m_bCheckPhys && ent->m_MoveType == 7)
    {
        if (ent->m_pPhys)
            ent->m_pPhys->methods->IsMoveable(ent->m_pPhys);
        return false;
    }

    u32 entTeam = ent->m_iTeamNum;
    u32 ownerTeam = self->m_pOwner->m_iTeamNum;
    _ReadBarrier();
    if (entTeam <= 1 || IsFriendlyTeam_Impl(entTeam, ownerTeam))
        return false;

    if (!reinterpret_cast<BoolFn>(ent->vtbl[0x2e8 / 8])(ent) && !reinterpret_cast<BoolFn>(ent->vtbl[0x230 / 8])(ent))
        return false;

    return BaseTraceShouldHit_140C412D0(ent, self->m_pPassEnt, self->m_pPassEnt2, contentsMask, self->m_nCollisionGrp);
}
