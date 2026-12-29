// Particles: computes a world-space transform matrix for an entity attachment point.
#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
struct Entity { void** methods; };
extern "C" bool GetTransform_140B45DD0(Entity*, int, float, Vector*, Vector*, Matrix*);
extern "C" void AngleMatrix_14042CFC0(Vector*, Matrix*);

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

// @decomp va=0x140b45760 symbol=BuildAttachmentTransform_140B45760 status=cleaned name=BuildAttachmentTransform subsys=particles
extern "C" DECOMP_NOINLINE void BuildAttachmentTransform_140B45760(Entity* self, int index, Vector* origin, Vector* angles, Matrix* output)
{
    using Check = bool (*)(Entity*);
    if (reinterpret_cast<Check>(self->methods[0x2e8 / 8])(self))
    {
        angles->x = 0;
        angles->z = 0;
    }

    Matrix local;
    if (!GetTransform_140B45DD0(self, index, 0.f, nullptr, nullptr, &local))
    {
        memset(&local, 0, sizeof(local));
        local.rows[0][0] = 1;
        local.rows[1][1] = 1;
        local.rows[2][2] = 1;
    }

    Matrix world;
    AngleMatrix_14042CFC0(angles, &world);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    world.rows[0][3] = origin->x;
    world.rows[1][3] = origin->y;
    world.rows[2][3] = origin->z;

    __m128 a = LoadRow(local.rows[0]);
    __m128 b = LoadRow(local.rows[1]);
    __m128 c = LoadRow(local.rows[2]);
    __m128 i = LoadRow(world.rows[0]);
    __m128 k = LoadRow(world.rows[2]);
    __m128 j = LoadRow(world.rows[1]);
    _mm_storeu_ps(output->rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(output->rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(output->rows[2], MultiplyRow(k, a, b, c, mask));
}
