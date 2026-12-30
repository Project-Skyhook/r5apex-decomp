// @decomp-flags /fp:precise
#include "mathlib/vector.h"

#include <math.h>
#include <intrin.h>

namespace
{
struct ModelInfo
{
    struct Methods
    {
        void* reserved[8];
        void (*GetBounds)(ModelInfo*, void*, Vector&, Vector&);
    }* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D413E20;
}

// @decomp va=0x1407431e0 symbol=ComputeModelRadiusBounds_1407431E0 status=cleaned name=ComputeModelRadiusBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void ComputeModelRadiusBounds_1407431E0(u8* self, u8* entity)
{
    Vector mins, maxs;
    auto* methods = g_ModelInfo_14D413E20->methods;
    using GetModel = void* (*)(void*);
    void* model = (*reinterpret_cast<GetModel**>(entity + 0x10))[11](entity + 0x10);
    methods->GetBounds(g_ModelInfo_14D413E20, model, mins, maxs);
    float x = (maxs.x - mins.x) * 0.5f;
    float y = (maxs.y - mins.y) * 0.5f;
    float z = (maxs.z - mins.z) * 0.5f;
    float radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y * y + x * x + z * z)));
    Vector& lower = *reinterpret_cast<Vector*>(self + 0xbb0);
    Vector& upper = *reinterpret_cast<Vector*>(self + 0xbbc);
    lower.x = -radius;
    lower.y = -radius;
    lower.z = -radius;
    upper.x = radius;
    upper.y = radius;
    upper.z = radius;
}
