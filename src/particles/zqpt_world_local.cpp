// Particles: transforms a world-space point into entity-local coordinates.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte reserved[0x230];
    u32 flags;
    byte pad234[0x1cc];
    float matrix[3][4];
    byte pad430[32];
    Vector origin, angles;
};
extern "C" Vector g_ZeroAngles_167215070;
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE void Update(Entity* self)
{
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
}
}

// @decomp va=0x140b38680 symbol=WorldToLocal_140B38680 status=cleaned name=WorldToLocal subsys=particles
extern "C" DECOMP_NOINLINE void WorldToLocal_140B38680(Entity* self, const Vector* in, Vector* out)
{
    Update(self);
    if (g_ZeroAngles_167215070.x == self->angles.x &&
        g_ZeroAngles_167215070.y == self->angles.y &&
        g_ZeroAngles_167215070.z == self->angles.z)
    {
        Update(self);
        out->x = in->x - self->origin.x;
        out->y = in->y - self->origin.y;
        out->z = in->z - self->origin.z;
        return;
    }

    Update(self);
    Vector delta;
    delta.x = in->x - self->matrix[0][3];
    delta.y = in->y - self->matrix[1][3];
    delta.z = in->z - self->matrix[2][3];
    out->x = delta.x * self->matrix[0][0] + delta.y * self->matrix[1][0] + delta.z * self->matrix[2][0];
    out->y = delta.x * self->matrix[0][1] + delta.y * self->matrix[1][1] + delta.z * self->matrix[2][1];
    out->z = delta.x * self->matrix[0][2] + delta.y * self->matrix[1][2] + delta.z * self->matrix[2][2];
}

