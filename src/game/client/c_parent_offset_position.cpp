// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "game/client/entity_root_parent.h"
#include "mathlib/vector.h"

extern "C" void Update_14061F810(u8*);

// @decomp va=0x1407d49d0 symbol=GetParentOffsetPosition_1407D49D0 status=cleaned name=GetParentOffsetPosition subsys=animation
extern "C" DECOMP_NOINLINE Vector* GetParentOffsetPosition_1407D49D0(u8* self, Vector* result)
{
    float x, y, z;
    if (ResolveClientHandle<false>(*reinterpret_cast<u32*>(self + 0x118)))
    {
        Update_14061F810(self);
        float height = *reinterpret_cast<float*>(self + 0xc0);
        x = height * *reinterpret_cast<float*>(self + 0x878);
        y = height * *reinterpret_cast<float*>(self + 0x888);
        z = height * *reinterpret_cast<float*>(self + 0x898);
    }
    else
    {
        x = *reinterpret_cast<float*>(self + 0xb8);
        y = *reinterpret_cast<float*>(self + 0xbc);
        z = *reinterpret_cast<float*>(self + 0xc0);
    }
    using Query = bool (*)(u8*);
    using Get = const Vector* (*)(u8*);
    (*reinterpret_cast<Query**>(self))[0x4b8 / 8](self);
    const Vector* origin = (*reinterpret_cast<Get**>(self))[0x40 / 8](self);
    x += origin->x;
    y += origin->y;
    z += origin->z;
    result->x = x;
    result = reinterpret_cast<Vector*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(result))));
    result->y = y;
    result->z = z;
    return result;
}
