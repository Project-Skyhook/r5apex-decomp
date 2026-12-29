// Exact Vec3-by-value client entity helpers (wave 6H, batch 3).
#include "tier0/platform.h"

struct Vec3_v3b { f32 x, y, z; };

struct Ent_5f5_v3b
{
    DECOMP_NOINLINE Vec3_v3b GetCenter();
};

namespace
{
template <class T> static __forceinline T& F_v3b(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }
} // namespace

// @decomp va=0x1405f55f0 size=93 status=cleaned symbol=?GetCenter@Ent_5f5_v3b@@QEAA?AUVec3_v3b@@XZ
DECOMP_NOINLINE Vec3_v3b Ent_5f5_v3b::GetCenter()
{
    u8* self = reinterpret_cast<u8*>(this);
    u8* sub = self + 0x10;
    using Fn = const Vec3_v3b* (*)(void*);
    const Vec3_v3b* p = reinterpret_cast<Fn>((*reinterpret_cast<void***>(sub))[0x10 / 8])(sub);
    Vec3_v3b out;
    out.x = F_v3b<f32>(self, 0xB8) + p->x;
    out.y = F_v3b<f32>(self, 0xBC) + p->y;
    out.z = F_v3b<f32>(self, 0xC0) + p->z;
    return out;
}
