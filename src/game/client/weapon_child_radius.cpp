#include "game/client/entity_root_parent.h"
#include "mathlib/vector.h"

namespace
{
template<typename T>
static FORCEINLINE T Field(u8* entity, int offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}
}

// @decomp va=0x1409ec5f0 size=303 symbol=ComputeChildRadius_1409EC5F0 status=cleaned subsys=weapons_and_combat
extern "C" float ComputeChildRadius_1409EC5F0(u8* self, const Vector& center)
{
    using GetOrigin = const Vector* (*)(u8*);
    Vector point = *(*reinterpret_cast<GetOrigin**>(self))[8](self);
    float x = point.x - center.x;
    float y = point.y - center.y;
    float z = point.z - center.z;
    float radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z))) + Field<float>(self, 0x49c);
    for (u8* child = ResolveClientHandle(Field<u32>(self, 0x80c)); child;
         child = ResolveClientHandle(Field<u32>(child, 0x810)))
    {
        if (child[0x484] || (u8(Field<u32>(child, 0x394) >> 7) & 1))
        {
            float childRadius = ComputeChildRadius_1409EC5F0(child, center);
            radius = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(radius), _mm_set_ss(childRadius)));
        }
    }
    return radius;
}
