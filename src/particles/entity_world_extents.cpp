#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

extern "C" bool Coll_IsOriented_140b75320(void*);
extern "C" void Entity_CalcAbsTransform_140d00790(void*);
extern "C" void TransformAABB_14042f4c0(void*, const Vector*, const Vector*, Vector*, Vector*);

// @decomp va=0x140b621b0 symbol=Entity_GetWorldExtents_140B621B0 status=cleaned name=GetWorldExtents subsys=particles
extern "C" DECOMP_NOINLINE Vector* Entity_GetWorldExtents_140B621B0(u8* self, Vector* out)
{
    u8* coll = self + 0x328;
    Vector* mins = reinterpret_cast<Vector*>(coll + 0x10);
    Vector* maxs = reinterpret_cast<Vector*>(coll + 0x1c);
    Vector size;
    if (Coll_IsOriented_140b75320(coll))
    {
        if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            Entity_CalcAbsTransform_140d00790(self);
        Vector wMins, wMaxs;
        TransformAABB_14042f4c0(self + 0x400, mins, maxs, &wMins, &wMaxs);
        size.x = wMaxs.x - wMins.x;
        size.y = wMaxs.y - wMins.y;
        size.z = wMaxs.z - wMins.z;
    }
    else
    {
        size.x = maxs->x - mins->x;
        size.y = PointerOps::ThroughSimd(maxs)->y - PointerOps::ThroughSimd(mins)->y;
        size.z = maxs->z - PointerOps::ThroughCarry(mins)->z;
    }
    Vector result = {size.x, size.y, size.z};
    *out = result;
    return out;
}
