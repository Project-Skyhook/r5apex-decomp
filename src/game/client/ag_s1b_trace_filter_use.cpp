// C_CTraceFilterUse::ShouldHitEntity implementation.
#include "tier0/platform.h"

namespace TraceFilterUseImpl
{
struct C_BaseEntityVtbl
{
    u8 m_pad00[0x3C8];
    bool (*ShouldIgnoreUse)(void* self);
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
};

struct C_CTraceFilterUse
{
    u8 m_pad00[0x10];
    void* m_pInnerFilter;  // +0x10
    void* m_pPassEntity;   // +0x18
    s32 m_nCollisionGroup; // +0x20
};

extern "C" bool BaseTraceFilter_ShouldHit_1408ADFF0(
    IHandleEntity* ent, void* inner, void* passEnt, s32 mask, s32 colGroup);
} // namespace TraceFilterUseImpl

using namespace TraceFilterUseImpl;

// @decomp va=0x1408ae0f0 symbol=TraceFilterUse_ShouldHitEntity_1408AE0F0 status=cleaned name=C_CTraceFilterUse::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TraceFilterUse_ShouldHitEntity_1408AE0F0(
    C_CTraceFilterUse* self, IHandleEntity* handleEnt, s32 contentsMask)
{
    C_BaseEntity* ent = handleEnt->vtbl->GetBaseEntity(handleEnt);
    if (!ent || ent->vtbl->ShouldIgnoreUse(ent))
        return false;

    return BaseTraceFilter_ShouldHit_1408ADFF0(
        handleEnt, self->m_pInnerFilter, self->m_pPassEntity, contentsMask, self->m_nCollisionGroup);
}
