// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine particles: Vec3-by-value position calculation helper.
#include "tier0/platform.h"

struct Vec3_w4l { f32 x, y, z; };

struct Ent_be1_w4l
{
    DECOMP_NOINLINE Vec3_w4l CalcPos();
};

namespace
{
extern "C"
{
    f32 sub_140be0bc0(void* self);
    void sub_140be0c30(Vec3_w4l* out, void* self);
}

template <class T> static __forceinline T& F_w4l(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }
} // namespace

// @decomp va=0x140be1360 symbol=?CalcPos@Ent_be1_w4l@@QEAA?AUVec3_w4l@@XZ status=cleaned name=sub_140be1360 subsys=particles
DECOMP_NOINLINE Vec3_w4l Ent_be1_w4l::CalcPos()
{
    u8* self = reinterpret_cast<u8*>(this);
    f32 frac = sub_140be0bc0(self);
    f32 inv = 1.0f - frac;
    Vec3_w4l base = F_w4l<Vec3_w4l>(self, 0x6B8C);
    Vec3_w4l delta;
    sub_140be0c30(&delta, self);
    Vec3_w4l out;
    out.x = base.x * inv + F_w4l<f32>(self, 0x6B74) + delta.x;
    out.y = base.y * inv + F_w4l<f32>(self, 0x6B78) + delta.y;
    out.z = base.z + F_w4l<f32>(self, 0x6B7C) + delta.z;
    return out;
}
