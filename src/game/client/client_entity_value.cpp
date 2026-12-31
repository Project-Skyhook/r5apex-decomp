// @decomp-flags /fp:precise
#include "tier0/index_bits.h"

namespace
{
struct ClientEntity
{
    byte pad00[0xc4];
    float interpolatedValue;
    byte padC8[0xa28 - 0xc8];
    u32 flags;
    byte padA2C[2];
    bool enabled;
};
extern "C" void* GetEntityState_1405A7500(ClientEntity*);
extern "C" float EvaluateEntityValue_1407C3970(ClientEntity*, float);
extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);
}

// @decomp va=0x1405f5440 symbol=UpdateEntityValue_1405F5440 status=cleaned name=UpdateEntityValue subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEntityValue_1405F5440(ClientEntity* self, float input)
{
    if (!self->enabled)
        return;
    const unsigned shifted = IndexOps::ThroughCarry<unsigned>(self->flags >> 5);
    if (!(shifted & 1u))
        return;
    if (!GetEntityState_1405A7500(self))
        return;
    float updated = EvaluateEntityValue_1407C3970(self, input);
    if (self->interpolatedValue != updated)
    {
        self->interpolatedValue = updated;
        InvalidatePhysics_1407D7E40(self, 8);
    }
}
