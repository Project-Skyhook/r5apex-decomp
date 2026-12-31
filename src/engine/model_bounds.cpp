// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Model
{
    byte reserved[0x108];
    unsigned flags;
    byte padding[12];
    Vector mins, maxs;
    byte tail[0x30];
};

struct ModelLoader
{
    byte reserved[0x68];
    Model* loadedModels;
};

static_assert(sizeof(Model) == 0x160, "Loaded model stride");

static FORCEINLINE __m128 ScalarLane(__m128 value)
{
    return _mm_move_ss(_mm_setzero_ps(), value);
}
}

// @decomp va=0x140255d70 symbol=ExpandModelBounds_140255D70 status=cleaned name=CModelLoader::ExpandModelBounds subsys=engine_core
extern "C" DECOMP_NOINLINE void ExpandModelBounds_140255D70(ModelLoader* loader, u16 index,
                                                           const Vector* mins, const Vector* maxs)
{
    Model& m = loader->loadedModels[index];
    m.mins.x = m.mins.x < mins->x ? m.mins.x : mins->x;
    _mm_store_ss(&m.mins.y, _mm_min_ss(_mm_load_ss(&m.mins.y), _mm_set_ss(mins->y)));
    _mm_store_ss(&m.mins.z, _mm_min_ss(ScalarLane(_mm_load_ss(&m.mins.z)), ScalarLane(_mm_set_ss(mins->z))));

    m.maxs.x = m.maxs.x > maxs->x ? m.maxs.x : maxs->x;
    _mm_store_ss(&m.maxs.y, _mm_max_ss(_mm_load_ss(&m.maxs.y), _mm_set_ss(maxs->y)));
    _mm_store_ss(&m.maxs.z, _mm_max_ss(ScalarLane(_mm_load_ss(&m.maxs.z)), ScalarLane(_mm_set_ss(maxs->z))));
}
