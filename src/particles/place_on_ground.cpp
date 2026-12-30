// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>

namespace
{
struct ParticleSystem { u8 pad[0x1a0]; void*** query; };
extern "C" ParticleSystem* g_ParticleSystem_14D4E6D68;
using FindCollisionGroup = int (*)(void*, const char*);

struct PlaceOnGround
{
    u8 reserved[0x75];
    bool includeWater;
    u8 reserved76[0xa];
    char collisionGroup[0x80];
    s32 refCP1;
    s32 refCP2;
    float blendDistance;
    float groundOffset;
    s32 lerpCP;
    int collisionGroupId;
    u32 collisionMask;
    bool blendControlPoints;
    bool applyOffset;
};
}

// @decomp va=0x140adc810 symbol=PlaceOnGround_Init_140ADC810 status=cleaned name=C_OP_MovementPlaceOnGround::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void PlaceOnGround_Init_140ADC810(PlaceOnGround* self)
{
    auto query = g_ParticleSystem_14D4E6D68->query;
    self->collisionGroupId = reinterpret_cast<FindCollisionGroup>((*query)[20])(query, self->collisionGroup);
    self->collisionMask = !self->includeWater ? 0x640400b : 0x640403b;

    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<PlaceOnGround*>(address);
    self->blendControlPoints = (self->refCP1 > -1 || self->refCP2 > -1 || self->lerpCP > -1) &&
                               self->blendDistance > 0.0f;
    _ReadWriteBarrier();
    self->applyOffset = self->lerpCP > -1 || self->groundOffset > 0.0f;
}
