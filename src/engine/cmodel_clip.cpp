// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct BspNode { s32 planeIdx; u32 firstChild; };
struct BspPlane { f32 nx, ny, nz, dist; };
struct TraceRay { Vector start, delta; f32 bestFrac; };
extern "C" BspNode* g_pBspNodes_14B37D980;
extern "C" BspPlane* g_pBspPlanes_14B37DA08;
extern "C" u8* g_pBspLeaves_14B37D9E8;
extern "C" void CM_LeafClip_14020C800(u8* leaf, f32 t0, f32 t1, TraceRay* ray);

static FORCEINLINE int PlaneSide(f32 x)
{
    return _mm_movemask_ps(_mm_cmplt_ss(_mm_set_ss(x), _mm_setzero_ps()));
}
}

// @decomp va=0x14020cbc0 symbol=CM_RecursiveClip status=cleaned name=sub_14020cbc0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CM_RecursiveClip(u32 nodeIdx, f32 t0, f32 t1, TraceRay* ray)
{
    while (true)
    {
        BspNode* node = &g_pBspNodes_14B37D980[nodeIdx];
        if (node->planeIdx == -1)
        {
            CM_LeafClip_14020C800(g_pBspLeaves_14B37D9E8 + (u64)node->firstChild * 32, t0, t1, ray);
            return;
        }

        const BspPlane* p = &g_pBspPlanes_14B37DA08[(u32)node->planeIdx];
        const float dx = p->nx * ray->delta.x;
        const float dy = p->ny * ray->delta.y;
        const float sx = p->nx * ray->start.x;
        const float sy = p->ny * ray->start.y;
        const f32 dDelta = dx + dy + p->nz * ray->delta.z;
        const f32 dStart = (sx + sy + p->nz * ray->start.z) - p->dist;
        const f32 dist0 = dDelta * t0 + dStart;
        const int side0 = PlaneSide(dist0);
        const f32 dist1 = dDelta * t1 + dStart;
        const int side1 = PlaneSide(dist1);
        if (side1 == side0)
        {
            nodeIdx = node->firstChild + side0;
            continue;
        }

        const f32 mid = t0 - dist0 / dDelta;
        CM_RecursiveClip(node->firstChild + side0, t0, mid, ray);

        t1 = ray->bestFrac;
        if (mid >= t1)
            return;
        t0 = mid;
        nodeIdx = node->firstChild + side1;
    }
}