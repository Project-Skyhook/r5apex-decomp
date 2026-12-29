#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct ClientEntity
{
    byte reserved[0x164];
    float angles[3];
};

extern "C" float Mod_141201D94(float, float);
extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);
}

// @decomp va=0x14061f350 symbol=SetAngleComponent_14061F350 status=matched name=sub_14061f350 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAngleComponent_14061F350(ClientEntity* entity, int axis, float value)
{
    float angle = Mod_141201D94(value, 360.0f);
    if (angle > 180.0f)
        angle += -360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;

    if (entity->angles[axis] != angle)
    {
        InvalidatePhysics_1407D7E40(entity, 2);
        entity->angles[axis] = angle;
    }
}
