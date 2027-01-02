#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Vector { float x, y, z; };
}

// @decomp va=0x1406c4910 symbol=C_RopeKeyframe_vfunc_83 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_RopeKeyframe_vfunc_83(u8* self, s32 end, Vector* out)
{
    const s32 count = *reinterpret_cast<s32*>(self + 0xB80);
    if (static_cast<u32>(end) - 1 > 1 || count < 2)
        return false;
    Vector* pts = *reinterpret_cast<Vector**>(self + 0xB78);
    if (end == 1)
    {
        memcpy(&out->x, &pts[0].x, sizeof(float));
        memcpy(&out->y, &pts[0].y, sizeof(float));
        _mm_store_ss(&out->z, _mm_load_ss(&pts[0].z));
        return true;
    }
    const Vector& last = pts[count - 1];
    memcpy(&out->x, &last.x, sizeof(float));
    memcpy(&out->y, &last.y, sizeof(float));
    _mm_store_ss(&out->z, _mm_load_ss(&last.z));
    return true;
}
