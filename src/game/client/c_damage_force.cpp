#include <intrin.h>
// @decomp-flags /fp:precise
#include "mathlib/vector.h"

struct DamageForce
{
    float length;
    Vector direction;
};

extern "C" Vector g_ZeroVector_167215060;

// @decomp va=0x14084c080 symbol=InitDamageForce_14084C080 status=cleaned name=InitDamageForce subsys=client_entities
extern "C" DECOMP_NOINLINE void InitDamageForce_14084C080(DamageForce* out)
{
    const Vector& v = g_ZeroVector_167215060;
    const float squared = v.x * v.x + v.y * v.y + v.z * v.z;
    if (squared == 0.0f)
    {
        out->length = 0.0f;
        out->direction.x = v.x;
        out->direction.y = v.y;
        out->direction.z = v.z;
        return;
    }
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    out->length = length;
    const float scale = 1.0f / length;
    const Vector dir = { v.x * scale, v.y * scale, v.z * scale };
    u64 outValue;
    _addcarry_u64(0, reinterpret_cast<u64>(out), 0, &outValue);
    out = reinterpret_cast<DamageForce*>(outValue);
    out->direction.x = dir.x;
    out->direction.y = dir.y;
    out->direction.z = dir.z;
}
