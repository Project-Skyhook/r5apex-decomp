// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct Matrix { float rows[3][4]; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Update_140D00790(u8*);
extern "C" void Invert_14042B580(const Matrix*, Matrix*);
}

// @decomp va=0x140c45c50 size=273 symbol=WorldToLocalPosition_140C45C50 status=cleaned name=WorldToLocalPosition subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector WorldToLocalPosition_140C45C50(u8* entity, const Vector* point)
{
    if (!entity)
    {
        Warning_1408DDB70("No entity given\n");
        return *point;
    }
    if (static_cast<byte>(*reinterpret_cast<const u32*>(entity + 0x230) >> 11) & 1)
        Update_140D00790(entity);
    Matrix inverse;
    Invert_14042B580(reinterpret_cast<const Matrix*>(entity + 0x400), &inverse);
    Vector result;
    result.x = inverse.rows[0][0] * point->x + inverse.rows[0][1] * point->y + inverse.rows[0][2] * point->z + inverse.rows[0][3];
    result.y = inverse.rows[1][0] * point->x + inverse.rows[1][1] * point->y + inverse.rows[1][2] * point->z + inverse.rows[1][3];
    result.z = inverse.rows[2][0] * point->x + inverse.rows[2][1] * point->y + inverse.rows[2][2] * point->z + inverse.rows[2][3];
    return result;
}
