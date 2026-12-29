// Server world: computes forward, right, and up basis vectors for a server entity.
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ServerEntity
{
    byte reserved[0x230];
    u32 flags;
    byte pad[0x400 - 0x234];
    float orientation[3][4];
};

extern "C" void ComputeOrigin_140D00790(ServerEntity*);

FORCEINLINE void GetColumn(const ServerEntity* entity, Vector3* out, int column)
{
    out->x = entity->orientation[0][column];
    out->y = entity->orientation[1][column];
    out->z = entity->orientation[2][column];
}
}

// @decomp va=0x140cfc630 symbol=GetEntityAxes_140CFC630 status=cleaned name=GetEntityAxes subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetEntityAxes_140CFC630(ServerEntity* entity, Vector3* forward, Vector3* right, Vector3* up)
{
    if (u8(entity->flags >> 11) & 1)
        ComputeOrigin_140D00790(entity);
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
