// Server invalid map point.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };

static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<unsigned*>(&f) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool Valid_1401F9060(const Vector* pos)
{
    return Finite(pos->x) && Finite(pos->y) && Finite(pos->z);
}

extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140cb2420 symbol=InvalidMapPoint_140CB2420 status=cleaned name=InvalidMapPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InvalidMapPoint_140CB2420(const Vector* point)
{
    if (Valid_1401F9060(point) &&
        point->x >= -131072.0f && point->x <= 131072.0f &&
        point->y >= -131072.0f && point->y <= 131072.0f &&
        point->z >= -131072.0f && point->z <= 131072.0f)
        return false;
    Error_1408DDB70("Point (%.2f, %.2f, %.2f) is not a valid map coordinate", point->x, point->y, point->z);
    return true;
}
