// @decomp-ltcg
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct GeometryOffset
{
    u8 pad_00[0x80];
    Vector translation;
};

struct OffsetGeometry
{
    u8 pad_00[0xc0];
    GeometryOffset* offset;
};

struct OffsetBody
{
    u8 pad_00[0xd0];
    OffsetGeometry** shapes;
    u32 count;
};
}

extern "C" const Vector g_DefaultGeometryOffset_167215060;

// @decomp va=0x140a88530 size=136 symbol=GetInverseGeometryOffset_140A88530 status=cleaned name=sub_140a88530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* GetInverseGeometryOffset_140A88530(Vector* __restrict output, const OffsetBody* body)
{
    if (body->count)
    {
        if (const auto* offset = body->shapes[0]->offset)
        {
            Vector inverse;
            inverse.x = 0.f - offset->translation.x;
            inverse.y = 0.f - offset->translation.y;
            inverse.z = 0.f - offset->translation.z;
            *output = inverse;
            return output;
        }
    }

    const Vector defaultOffset = g_DefaultGeometryOffset_167215060;
    *output = defaultOffset;
    return output;
}
