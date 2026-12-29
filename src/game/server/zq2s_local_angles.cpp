// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptAngles
{
struct Vector { float x, y, z; Vector(float x, float y, float z) : x(x), y(y), z(z) {} };
struct QAngle { float x, y, z; };
struct Matrix { float row[3][4]; };
struct Entity { u8 pad[0x230]; u32 flags; u8 gap[0x1cc]; Matrix transform; };
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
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

// @decomp va=0x140c45d70 symbol=WorldToLocalAngles_140C45D70 status=cleaned name=WorldToLocalAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector WorldToLocalAngles_140C45D70(Entity* entity, const Vector& angles)
{
    if (!entity)
    {
        Error_1408DDB70("No entity given\n");
        return angles;
    }
    struct Matrices { Matrix inverse, rotation; } matrices;
    if (byte(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    MatrixInvert_14042B580(entity->transform, matrices.inverse);
    QAngle local = { angles.x, angles.y, angles.z };
    AngleMatrix_14042CFC0(local, matrices.rotation);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 j = LoadRow(matrices.inverse.row[1]);
    __m128 i = LoadRow(matrices.inverse.row[0]);
    __m128 k = LoadRow(matrices.inverse.row[2]);
    __m128 a = LoadRow(matrices.rotation.row[0]);
    __m128 c = LoadRow(matrices.rotation.row[2]);
    __m128 b = LoadRow(matrices.rotation.row[1]);
    _mm_storeu_ps(matrices.rotation.row[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(matrices.rotation.row[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(matrices.rotation.row[2], MultiplyRow(k, a, b, c, mask));
    MatrixAngles_14042AAA0(matrices.rotation, local);
    Vector result = { local.x, local.y, local.z };
    return result;
}
