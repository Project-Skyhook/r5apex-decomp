#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct Collision
{
    byte reserved[16];
    Vector mins, maxs;
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte reserved[0x328 - 0x234];
    Collision collision;
    byte pad2[0x400 - 0x350];
    float matrix[3][4];
    byte pad3[0x20];
    Vector origin;
};
extern "C" bool IsRotated_140B75320(Collision*);
extern "C" void UpdateTransform_140D00790(Entity*);
extern "C" void TransformAABB_14042F4C0(const float (*)[4], const Vector&, const Vector&, Vector&, Vector&);

static FORCEINLINE void CheckTransform(Entity* entity)
{
    if (byte(entity->flags >> 11) & 1)
        UpdateTransform_140D00790(entity);
}

template<bool Upper>
static FORCEINLINE Vector* GetBoundsCorner(Entity* self, Vector* __restrict out)
{
    Collision* collision = &self->collision;
    const Vector& mins = collision->mins;
    const Vector& maxs = collision->maxs;
    if (IsRotated_140B75320(collision))
    {
        Vector world_mins, world_maxs;
        CheckTransform(self);
        TransformAABB_14042F4C0(self->matrix, mins, maxs, world_mins, world_maxs);
        unsigned flags;
        _addcarry_u32(0, PointerOps::ThroughCarry(self)->flags, 0, &flags);
        if (byte(flags >> 11) & 1)
            UpdateTransform_140D00790(self);
        *out = (Upper ? world_maxs : world_mins).Sub(self->origin);
    }
    else
        *out = Upper ? maxs : mins;
    return out;
}
}

// @decomp va=0x140b61fd0 symbol=GetBoundsMins_140B61FD0 status=cleaned name=GetBoundsMins subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetBoundsMins_140B61FD0(Entity* self, Vector* __restrict out)
{
    return GetBoundsCorner<false>(self, out);
}

// @decomp va=0x140b620c0 symbol=GetBoundsMaxs_140B620C0 status=cleaned name=GetBoundsMaxs subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetBoundsMaxs_140B620C0(Entity* self, Vector* __restrict out)
{
    return GetBoundsCorner<true>(self, out);
}
