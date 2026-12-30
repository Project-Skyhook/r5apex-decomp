// @decomp-ltcg
#include <intrin.h>
#include "mathlib/vmatrix.h"

namespace ScriptAngles
{
using Matrix = matrix3x4_t;
struct Entity { u8 pad[0x870]; Matrix transform; };
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void CalcAbsolutePosition_14061F810(Entity*);
extern "C" void MatrixInvert_14042B580(const Matrix&, Matrix&);
extern "C" void AngleMatrix_14042CFC0(const QAngle&, Matrix&);
extern "C" void MatrixAngles_14042AAA0(const Matrix&, QAngle&);
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

}
using namespace ScriptAngles;

// @decomp va=0x1408b1f30 symbol=WorldToLocalAngles_1408B1F30 status=cleaned name=WorldToLocalAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector WorldToLocalAngles_1408B1F30(Entity* entity, const Vector& angles)
{
    if (!entity)
    {
        Error_1408DDB70("No entity given\n");
        return angles;
    }
    struct Matrices { Matrix inverse, rotation; } matrices;
    CalcAbsolutePosition_14061F810(entity);
    MatrixInvert_14042B580(entity->transform, matrices.inverse);
    QAngle local = { angles.x, angles.y, angles.z };
    AngleMatrix_14042CFC0(local, matrices.rotation);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 j = LoadRow(matrices.inverse.m_flMatVal[1]);
    __m128 i = LoadRow(matrices.inverse.m_flMatVal[0]);
    __m128 k = LoadRow(matrices.inverse.m_flMatVal[2]);
    __m128 a = LoadRow(matrices.rotation.m_flMatVal[0]);
    __m128 c = LoadRow(matrices.rotation.m_flMatVal[2]);
    __m128 b = LoadRow(matrices.rotation.m_flMatVal[1]);
    _mm_storeu_ps(matrices.rotation.m_flMatVal[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(matrices.rotation.m_flMatVal[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(matrices.rotation.m_flMatVal[2], MultiplyRow(k, a, b, c, mask));
    MatrixAngles_14042AAA0(matrices.rotation, local);
    Vector result = { local.x, local.y, local.z };
    return result;
}
