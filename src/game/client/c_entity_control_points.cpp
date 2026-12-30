// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <cmath>

namespace
{
struct Entity
{
    byte reserved[0xb2c];
    bool valid[4];
    Vector points[4];
    byte gap[0xe34 - 0xb60];
    u32 mask;
};
extern "C" bool UpdatePoint_1406C5700(Entity*, int, Vector*);

static FORCEINLINE bool Close(const Vector& a, const Vector& b)
{
    if (float(fabs(double(a.x - b.x))) > 0.1f)
        return false;
    if (float(fabs(double(a.y - b.y))) > 0.1f)
        return false;
    return float(fabs(double(a.z - b.z))) <= 0.1f;
}
}

// @decomp va=0x1406c4a70 symbol=RefreshEntityPoint_1406C4A70 status=cleaned name=RefreshEntityPoint subsys=client_entities
extern "C" DECOMP_NOINLINE bool RefreshEntityPoint_1406C4A70(Entity* self, int index)
{
    if (!(self->mask & (1u << index)))
        return false;
    bool valid = self->valid[index];
    Vector& point = self->points[index];
    Vector previous = point;
    self->valid[index] = UpdatePoint_1406C5700(self, index, &point);
    if (!valid && !self->valid[index])
        return true;
    if (Close(previous, point))
        return false;
    return true;
}
