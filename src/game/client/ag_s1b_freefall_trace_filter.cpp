// FreefallTraceFilter_Client::ShouldHitEntity implementation.
#include "tier0/platform.h"

namespace FreefallTraceFilterImpl
{
struct C_BaseEntityVtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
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

struct FreefallTraceFilter
{
    u8 m_pad00[0xD0];
    void* m_pOwner; // +0xD0
};

extern "C" bool Entity_ShouldIgnore_140824810(void* owner, C_BaseEntity* ent);
extern "C" bool ConeFilter_ShouldHitEntity_1408AE210(FreefallTraceFilter* self, IHandleEntity* ent, s32 mask);
} // namespace FreefallTraceFilterImpl

using namespace FreefallTraceFilterImpl;

// @decomp va=0x140871fd0 symbol=FreefallTraceFilter_ShouldHitEntity_140871FD0 status=cleaned name=FreefallTraceFilter_Client::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FreefallTraceFilter_ShouldHitEntity_140871FD0(
    FreefallTraceFilter* self, IHandleEntity* handleEnt, s32 contentsMask)
{
    C_BaseEntity* ent = handleEnt->vtbl->GetBaseEntity(handleEnt);
    if (!ent || !ent->vtbl->IsPlayer(ent))
    {
        C_BaseEntity* ent2 = handleEnt->vtbl->GetBaseEntity(handleEnt);
        if (!ent2 || Entity_ShouldIgnore_140824810(self->m_pOwner, ent2))
            return ConeFilter_ShouldHitEntity_1408AE210(self, handleEnt, contentsMask);
    }
    return false;
}
