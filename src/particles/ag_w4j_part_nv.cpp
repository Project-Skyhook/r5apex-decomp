// @decomp-flags /fp:precise
// Source Engine particles: networked Vec3 setter.
#include "tier0/platform.h"

namespace
{
struct Vec3_nv
{
    f32 x, y, z;
};
} // namespace

// @decomp va=0x140b38860 symbol=SetNetVec3_140B38860 status=cleaned name=sub_140b38860 subsys=particles
extern "C" DECOMP_NOINLINE void SetNetVec3_140B38860(u8* self, const Vec3_nv* val)
{
    Vec3_nv* dst = reinterpret_cast<Vec3_nv*>(self + 0x3cc);
    if (val->x != dst->x || val->y != dst->y || val->z != dst->z)
    {
        u8* owner = reinterpret_cast<u8*>(dst) - 0x3cc;
        typedef void (__fastcall* ChangedFn)(u8*, Vec3_nv*);
        reinterpret_cast<ChangedFn>((*reinterpret_cast<void***>(owner))[0x728 / 8])(owner, dst);
        dst->x = val->x;
        dst->y = val->y;
        dst->z = val->z;
    }
}
