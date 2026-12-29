#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: ApplyVelocityProxy.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ProxyData
{
    byte reserved[0x20];
    Vector3 value;
};

struct ClientEntity
{
    byte reserved[0x41c];
    Vector3 velocity;
};

extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);
}

// @decomp va=0x14060a010 symbol=ApplyVelocityProxy_14060A010 status=cleaned name=ApplyVelocityProxy subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyVelocityProxy_14060A010(const ProxyData* data, ClientEntity* entity)
{
    const float z = data->value.z;
    const float y = data->value.y;
    const float x = data->value.x;

    if (x != entity->velocity.x || y != entity->velocity.y || z != entity->velocity.z)
    {
        InvalidatePhysics_1407D7E40(entity, 4);
        entity->velocity.x = x;
        entity->velocity.y = y;
        entity->velocity.z = z;
    }
}

