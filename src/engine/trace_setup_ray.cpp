// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cmath>

namespace
{
struct Ray {
    __m128 start;
    __m128 delta;
    __m128 startOffset;
    float extents[4];
    float axis[3];
};
struct Bounds {
    float mins[4];
    float maxs[4];
};
struct TraceSetup {
    struct Methods {
        void* reserved[6];
        void (*Setup)(TraceSetup*, const Bounds*, void*);
    }* methods;
};

static DECOMP_NOINLINE void ComputeRayBounds_140220E00(const Ray* ray, Bounds* out)
{
    __m128 extent;
    const float z = std::fabs(ray->axis[2]);
    if (z == 1.0f)
    {
        const float horizontal = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(1.0f - z*z)));
        const float radius = z * ray->extents[0] + horizontal * ray->extents[2];
        const float height = z * ray->extents[2] + horizontal * ray->extents[0];
        extent = _mm_set_ps(0.0f, height, radius, radius);
    }
    else
        extent = _mm_loadu_ps(ray->extents);
    const __m128 zero = _mm_setzero_ps();
    _mm_storeu_ps(out->mins, _mm_sub_ps(_mm_add_ps(_mm_min_ps(ray->delta,zero), ray->start),extent));
    _mm_storeu_ps(out->maxs, _mm_add_ps(_mm_add_ps(_mm_max_ps(ray->delta,zero), ray->start),extent));
}
}

// @decomp va=0x140220f80 symbol=CEngineTrace_SetupLeafAndEntityListRay status=cleaned name=CEngineTrace::SetupLeafAndEntityListRay subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineTrace_SetupLeafAndEntityListRay(TraceSetup* self, const Ray* ray, void* traceData)
{
    Bounds bounds;
    ComputeRayBounds_140220E00(ray, &bounds);
    self->methods->Setup(self, &bounds, traceData);
}
