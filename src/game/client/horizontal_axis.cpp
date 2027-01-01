// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

extern "C" float g_Epsilon_163FEA524;

// @decomp va=0x140818280 symbol=BuildHorizontalAxis_140818280 status=cleaned name=BuildHorizontalAxis subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildHorizontalAxis_140818280(const Vector* a, const Vector* b, Vector* out)
{
    union { float y; u32 yBits; };
    y = b->z * a->y - a->z * b->y;
    union { float x; u32 xBits; };
    x = -(a->z * b->x - b->z * a->x);
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + 0.0f)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(g_Epsilon_163FEA524)));
    unsigned __int64 outValue;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(out), 0, &outValue);
    out = reinterpret_cast<Vector*>(outValue);
    out->x = x * scale;
    out->y = y * scale;
    out->z = 0.0f * scale;
}
