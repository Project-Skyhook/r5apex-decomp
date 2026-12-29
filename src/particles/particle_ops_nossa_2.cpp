// @decomp-flags /fp:fast /d2SSAOptimizer-
// Particles/spatial pool: Midpoint query helper.
#include "tier0/platform.h"

namespace AgNm1ParticlesNoSSA
{
struct Vec3B8
{
    float x, y, z;
};
} // namespace AgNm1ParticlesNoSSA

extern "C" u32 Pool_QuerySegment_140f4c0c0(
    void* a, void* b, void* c, void* d, u32 e, void* f, void* g, u64 z,
    AgNm1ParticlesNoSSA::Vec3B8* outA, AgNm1ParticlesNoSSA::Vec3B8* outB);

// @decomp va=0x140f4c390 symbol=Pool_QueryMidpoint_140F4C390 status=cleaned name=sub_140f4c390 subsys=particles
extern "C" DECOMP_NOINLINE u32 Pool_QueryMidpoint_140F4C390(
    void* a, void* b, void* c, void* d, u32 e, void* f, void* g, AgNm1ParticlesNoSSA::Vec3B8* outMid)
{
    struct Vec4Local { float x, y, z, w; };
    Vec4Local p[2];
    u32 hr = Pool_QuerySegment_140f4c0c0(a, b, c, d, e, f, g, 0,
        reinterpret_cast<AgNm1ParticlesNoSSA::Vec3B8*>(&p[0]),
        reinterpret_cast<AgNm1ParticlesNoSSA::Vec3B8*>(&p[1]));
    if (static_cast<u8>(hr >> 31))
        return 0x80000008u;
    outMid->x = (p[0].x + p[1].x) * 0.5f;
    outMid->y = (p[0].y + p[1].y) * 0.5f;
    outMid->z = (p[0].z + p[1].z) * 0.5f;
    return 0x40000000u;
}
