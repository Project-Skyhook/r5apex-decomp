// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Exact Vec3-by-value client entity helpers (wave 6H, batch 2).
#include "tier0/platform.h"

struct Vec3_v2 { f32 x, y, z; };

struct Ent_858_v2
{
    DECOMP_NOINLINE Vec3_v2 CalcPos();
};

namespace
{
extern "C" {
    f32 sub_140856e50(void* self);
    void sub_140857980(Vec3_v2* out, void* self);
    Vec3_v2* sub_14085f130(void* p);
}

template <class T> static __forceinline T& F_v2(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }
} // namespace

// @decomp va=0x1408580b0 size=178 status=cleaned symbol=?CalcPos@Ent_858_v2@@QEAA?AUVec3_v2@@XZ
DECOMP_NOINLINE Vec3_v2 Ent_858_v2::CalcPos()
{
    u8* self = reinterpret_cast<u8*>(this);
    f32 frac = sub_140856e50(self);
    f32 inv = 1.0f - frac;
    Vec3_v2 base = F_v2<Vec3_v2>(self, 0x20BC);
    Vec3_v2 delta;
    sub_140857980(&delta, self);
    Vec3_v2 out;
    out.x = base.x * inv + F_v2<f32>(self, 0x20A4) + delta.x;
    out.y = base.y * inv + F_v2<f32>(self, 0x20A8) + delta.y;
    out.z = base.z + F_v2<f32>(self, 0x20AC) + delta.z;
    return out;
}

// @decomp va=0x140905170 size=88 status=cleaned symbol=GetEntPos_905170
extern "C" DECOMP_NOINLINE Vec3_v2 GetEntPos_905170(u8* ent)
{
    using FnPtr = void* (*)(void*);
    void* sub = reinterpret_cast<FnPtr>((*reinterpret_cast<void***>(ent))[0x550 / 8])(ent);
    if (!sub)
    {
        Vec3_v2 tmp;
        using FnVec = Vec3_v2* (*)(void*, Vec3_v2*);
        return *reinterpret_cast<FnVec>((*reinterpret_cast<void***>(ent))[0x648 / 8])(ent, &tmp);
    }
    return *sub_14085f130(sub);
}
