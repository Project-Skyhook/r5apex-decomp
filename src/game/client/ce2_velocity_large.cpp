// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RecvProxy_VelocityX, RecvProxy_VelocityY, RecvProxy_VelocityZ.
// ---------------------------------------------------------------------------

namespace
{
struct Velocity
{
    float x, y, z;
};

struct VelocityEntity
{
    byte pad[0x41C];
    Velocity velocity;
};

struct VelocityProxyData
{
    byte pad[0x20];
    float value;
};

extern "C" void InvalidatePhysics_1407D7E40(VelocityEntity*, int);

FORCEINLINE void SetVelocity(VelocityEntity* self, const Velocity& value)
{
    if (value.x != self->velocity.x || value.y != self->velocity.y || value.z != self->velocity.z)
    {
        InvalidatePhysics_1407D7E40(self, 4);
        self->velocity.x = value.x;
        self->velocity.y = value.y;
        self->velocity.z = value.z;
    }
}
}

// @decomp va=0x140678590 symbol=RecvProxy_VelocityX status=cleaned name=RecvProxy_VelocityX subsys=client_entities
extern "C" void RecvProxy_VelocityX(const VelocityProxyData* data, VelocityEntity* self, void*)
{
    Velocity value = self->velocity;
    if (value.x != data->value)
    {
        value.x = data->value;
        SetVelocity(self, value);
    }
}

// @decomp va=0x140678640 symbol=RecvProxy_VelocityY status=cleaned name=RecvProxy_VelocityY subsys=client_entities
extern "C" void RecvProxy_VelocityY(const VelocityProxyData* data, VelocityEntity* self, void*)
{
    Velocity value = self->velocity;
    if (value.y != data->value)
    {
        value.y = data->value;
        SetVelocity(self, value);
    }
}

// @decomp va=0x1406786f0 symbol=RecvProxy_VelocityZ status=cleaned name=RecvProxy_VelocityZ subsys=client_entities
extern "C" void RecvProxy_VelocityZ(const VelocityProxyData* data, VelocityEntity* self, void*)
{
    Velocity value = self->velocity;
    if (value.z != data->value)
    {
        value.z = data->value;
        SetVelocity(self, value);
    }
}
