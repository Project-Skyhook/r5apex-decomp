#include "mathlib/vector.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Rotation
{
    float real;
    Vector imag;
};
extern "C" float DirectionInTurns_1402FE780(const __m128*);

FORCEINLINE float AngleInTurns(float y, float x)
{
    __m128 args = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return DirectionInTurns_1402FE780(&args);
}
}

// @decomp va=0x140f730d0 symbol=SignedAxisAngle_140F730D0 status=cleaned name=SignedAxisAngle subsys=particles
extern "C" DECOMP_NOINLINE float SignedAxisAngle_140F730D0(const Rotation* q, const Vector* axis)
{
    const Vector& v = q->imag;
    float dot = v.y * axis->y + v.x * axis->x + v.z * axis->z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x * v.x + v.y * v.y + v.z * v.z)));
    float turns = dot >= 0.0f ? AngleInTurns(length, q->real) : AngleInTurns(length, -q->real);
    float angle = turns * 6.2831854820251465f;
    angle += angle;
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    return -angle;
}
