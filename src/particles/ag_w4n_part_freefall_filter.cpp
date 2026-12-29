// Source Engine particles: server FreefallTraceFilter::ShouldHitEntity.
#include "tier0/platform.h"

namespace AgW4nPartFreefall
{
struct CBaseEntityVtbl
{
    u8 m_pad00[0x2E8];
    bool (*IsPlayer)(void* self);
};

struct CBaseEntity
{
    CBaseEntityVtbl* vtbl;
};

struct FreefallTraceFilter
{
    u8 m_pad00[0xD0];
    void* m_pOwner; // +0xD0
};

extern "C" bool Entity_ShouldIgnore_140BABC00(void* owner, CBaseEntity* ent);
extern "C" bool ConeFilter_ShouldHitEntity_140C410C0(FreefallTraceFilter* self, CBaseEntity* ent, s32 mask);
} // namespace AgW4nPartFreefall

using namespace AgW4nPartFreefall;

#include <intrin.h>

static FORCEINLINE CBaseEntity* GetBase(CBaseEntity* p)
{
    return reinterpret_cast<CBaseEntity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

// @decomp va=0x140bff400 size=116 status=cleaned symbol=FreefallTraceFilter_ShouldHitEntity_140BFF400 name=FreefallTraceFilter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE bool FreefallTraceFilter_ShouldHitEntity_140BFF400(
    FreefallTraceFilter* self, CBaseEntity* ent, s32 contentsMask)
{
    if (!ent || !ent->vtbl->IsPlayer(ent))
    {
        _ReadWriteBarrier();
        if (!ent || Entity_ShouldIgnore_140BABC00(self->m_pOwner, ent))
            return ConeFilter_ShouldHitEntity_140C410C0(self, ent, contentsMask);
    }
    return false;
}
