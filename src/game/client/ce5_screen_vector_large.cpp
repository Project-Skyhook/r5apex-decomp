#include "game/shared/script_vector_getters.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetPanelSize, GetPanelPosition.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptNumeric;

struct Rect
{
    byte padding[0x20];
    __m128 bounds;
};
struct Panel
{
    void* reserved;
    Rect* rect;
    byte padding[24];
};

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);

template<int Mask>
static FORCEINLINE int GetScreenVector(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int count;
    if (panel)
    {
        __m128 scale = _mm_unpacklo_ps(_mm_set_ss(1920.f), _mm_set_ss(1080.f));
        __m128 value = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(panel->rect->bounds), Mask));
        value = _mm_mul_ps(scale, value);
        ScriptVector::VectorValue vector = {0x40000, value.m128_f32[0], value.m128_f32[1], value.m128_f32[2]};
        PushValue(vm, reinterpret_cast<const Value&>(vector));
        count = 1;
    }
    else
        count = -1;
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return count;
}
}

// @decomp va=0x1407a5810 symbol=GetPanelSize_1407A5810 status=cleaned name=GetPanelSize subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPanelSize_1407A5810(VM* vm)
{
    return GetScreenVector<0xee>(vm);
}

// @decomp va=0x1407a5900 symbol=GetPanelPosition_1407A5900 status=cleaned name=GetPanelPosition subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPanelPosition_1407A5900(VM* vm)
{
    return GetScreenVector<0x44>(vm);
}
