// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/atan2_turns.h"
#include "mathlib/vmatrix.h"

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    return MathLib::Atan2Turns(input);
}

namespace
{
static FORCEINLINE __m128 AtanPair(float y, float x)
{
    float arguments[4] = { y, y, x, x };
    return Atan2Turns_1402FE780(arguments);
}

static FORCEINLINE float Degrees(__m128 turns)
{
    return _mm_cvtss_f32(turns) * 6.2831854820251465f * 57.2957763671875f;
}

}

static DECOMP_NOINLINE void MatrixToAngles_14042AAA0(const matrix3x4_t* matrix, Vector* anglesInput)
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

namespace
{
struct Entity;
extern "C" bool GetLocalAttachment_140CC8510(Entity*, int, matrix3x4_t*);
}

// @decomp va=0x140cc84b0 size=90 symbol=GetLocalAttachmentPose_140CC84B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetLocalAttachmentPose_140CC84B0(Entity* entity, int index, Vector* origin, Vector* angles)
{
    matrix3x4_t matrix;
    const bool found = GetLocalAttachment_140CC8510(entity, index, &matrix);
    MatrixToAngles_14042AAA0(&matrix, angles);
    origin->x = matrix.m_flMatVal[0][3];
    origin->y = matrix.m_flMatVal[1][3];
    origin->z = matrix.m_flMatVal[2][3];
    return found;
}
