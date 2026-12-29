#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: GetEntityAxes.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    byte reserved[0x870];
    float orientation[3][4];
};

extern "C" void ComputeOrigin_14061F810(ClientEntity*);

FORCEINLINE void GetColumn(const ClientEntity* entity, Vector3* out, int column)
{
    out->x = entity->orientation[0][column];
    out->y = entity->orientation[1][column];
    out->z = entity->orientation[2][column];
}
}

// @decomp va=0x140617b60 symbol=GetEntityAxes_140617B60 status=cleaned name=GetEntityAxes subsys=client_entities
extern "C" DECOMP_NOINLINE void GetEntityAxes_140617B60(ClientEntity* entity, Vector3* forward, Vector3* right, Vector3* up)
{
    ComputeOrigin_14061F810(entity);
    if (forward)
        GetColumn(entity, forward, 0);

    if (right)
    {
        GetColumn(entity, right, 1);
        right->x *= -1.0f;
        right->y *= -1.0f;
        right->z *= -1.0f;
    }

    if (up)
        GetColumn(entity, up, 2);
}

