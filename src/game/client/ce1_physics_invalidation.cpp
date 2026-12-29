#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    byte reserved[0x158];
    Vector3 origin;
    Vector3 angles;
    byte reserved170[0x41c - 0x170];
    Vector3 offset;
};

extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);

template<Vector3 ClientEntity::*Member, int Change>
FORCEINLINE void SetVector(ClientEntity* entity, const Vector3& value)
{
    Vector3& current = entity->*Member;
    if (value.x != current.x || value.y != current.y || value.z != current.z)
    {
        InvalidatePhysics_1407D7E40(entity, Change);
        current.x = value.x;
        current.y = value.y;
        current.z = value.z;
    }
}
}

// @decomp va=0x14061f270 symbol=SetOrigin_14061F270 status=matched name=sub_14061f270 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetOrigin_14061F270(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::origin, 1>(entity, value);
}

// @decomp va=0x14061f2e0 symbol=SetAngles_14061F2E0 status=matched name=sub_14061f2e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAngles_14061F2E0(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::angles, 2>(entity, value);
}

// @decomp va=0x14061f3e0 symbol=SetOffset_14061F3E0 status=matched name=sub_14061f3e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetOffset_14061F3E0(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::offset, 4>(entity, value);
}

