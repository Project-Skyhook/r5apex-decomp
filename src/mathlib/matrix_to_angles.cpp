// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/atan2_turns.h"
#include "mathlib/vmatrix.h"
#include <math.h>

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    return MathLib::Atan2Turns(input);
}

namespace
{
static FORCEINLINE __m128 AtanPair(float y, float x)
{
    __m128 arguments = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return Atan2Turns_1402FE780(reinterpret_cast<const float*>(&arguments));
}

static FORCEINLINE float Degrees(__m128 turns)
{
    return _mm_cvtss_f32(turns) * 6.2831854820251465f * 57.2957763671875f;
}

static FORCEINLINE float Abs(float value)
{
    return static_cast<float>(fabs(static_cast<double>(value)));
}
}

// @decomp va=0x14042aaa0 symbol=MatrixToAngles_14042AAA0 status=cleaned name=MatrixToAngles subsys=rendering
extern "C" DECOMP_NOINLINE void MatrixToAngles_14042AAA0(const matrix3x4_t* matrix, Vector* anglesInput)
{
    u64 anglesBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(anglesInput)));
    Vector* angles = reinterpret_cast<Vector*>(anglesBits);
    const float fx = matrix->m_flMatVal[0][0];
    const float fy = matrix->m_flMatVal[1][0];
    const float lx = matrix->m_flMatVal[0][1];
    const float lz = matrix->m_flMatVal[2][1];
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fy * fy + fx * fx)));
    const float fz = matrix->m_flMatVal[2][0];
    const float uz = matrix->m_flMatVal[2][2];
    if (horizontal > 0.001f)
    {
        angles->y = Degrees(AtanPair(fy, fx));
        angles->x = Degrees(AtanPair(-fz, horizontal));
        angles->z = Degrees(AtanPair(lz, uz));
    }
    else
    {
        angles->y = Degrees(AtanPair(-lx, matrix->m_flMatVal[1][1]));
        angles->x = Degrees(AtanPair(-fz, horizontal));
        angles->z = 0.0f;
    }
}
