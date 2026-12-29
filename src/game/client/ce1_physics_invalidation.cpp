#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: SetOrigin, SetAngles, SetVelocity, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    struct Methods
    {
        void* reserved[101];
        void (*Update)(ClientEntity*);
    }* methods;
    byte reserved08[0x150];
    Vector3 origin;
    Vector3 angles;
    byte reserved170[0x3ec - 0x170];
    unsigned flags;
    byte reserved3F0[0x41c - 0x3f0];
    Vector3 velocity;
    Vector3 networkAngles;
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

// @decomp va=0x14061f270 symbol=SetOrigin_14061F270 status=cleaned name=SetOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE void SetOrigin_14061F270(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::origin, 1>(entity, value);
}

// @decomp va=0x14061f2e0 symbol=SetAngles_14061F2E0 status=cleaned name=SetAngles subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAngles_14061F2E0(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::angles, 2>(entity, value);
}

// @decomp va=0x14061f3e0 symbol=SetVelocity_14061F3E0 status=cleaned name=SetVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE void SetVelocity_14061F3E0(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::velocity, 4>(entity, value);
}



// @decomp va=0x14061f450 symbol=SetTransforms_14061F450 status=cleaned name=SetTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void SetTransforms_14061F450(ClientEntity* entity, const Vector3* origin,
    const Vector3* networkAngles, const Vector3* velocity)
{
    unsigned flags = entity->flags;
    if (origin)
    {
        SetOrigin_14061F270(entity, *origin);
        flags |= 8;
    }
    if (networkAngles)
    {
        flags |= 8;
        entity->networkAngles.x = networkAngles->x;
        entity->networkAngles.y = networkAngles->y;
        entity->networkAngles.z = networkAngles->z;
    }
    if (velocity)
    {
        SetVelocity_14061F3E0(entity, *velocity);
        flags |= 8;
    }
    if (flags != entity->flags)
    {
        entity->flags = flags;
        entity->methods->Update(entity);
    }
}

