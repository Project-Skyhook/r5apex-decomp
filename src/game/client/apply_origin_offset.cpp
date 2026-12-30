#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[8];
        const Vector* (*GetOrigin)(Entity*);
    }* vtbl;
};
extern "C" void ApplyPosition_1407382C0(Entity*, const Vector*, void*);
}

// @decomp va=0x140738250 symbol=ApplyOriginOffset_140738250 status=cleaned name=ApplyOriginOffset subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyOriginOffset_140738250(Entity* self, const Vector* offset, void* data)
{
    const Vector* origin = self->vtbl->GetOrigin(self);
    Vector pos;
    offset = PointerOps::ThroughSimd(offset);
    float x = origin->x + offset->x;
    float y = origin->y + offset->y;
    pos.x = x;
    float z = PointerOps::ThroughCarry(origin)->z + offset->z;
    pos.y = y;
    pos.z = z;
    ApplyPosition_1407382C0(self, &pos, data);
}
