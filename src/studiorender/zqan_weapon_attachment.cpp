#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
struct Renderable { void** methods; };
struct Entity
{
    void** methods;
    byte pad[8];
    Renderable renderer;
    byte gap[0xe78 - 0x18];
    int attachment;
};
union Handle { unsigned h; struct { u16 index, serial; }; };
struct Inventory { byte pad[0x44]; Handle handle; };
struct Weapon { byte pad[0x2a80]; Renderable* model; };
struct Entry { Weapon* weapon; unsigned serial; byte pad[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);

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


// @decomp va=0x1407c5110 symbol=GetWeaponAttachment_1407C5110 status=cleaned name=GetWeaponAttachment subsys=animation
extern "C" DECOMP_NOINLINE bool GetWeaponAttachment_1407C5110(Entity* self, Vector* origin, Vector* angles)
{
    using GetInventory = Inventory* (*)(Entity*);
    using GetOffset = const Matrix* (*)(Renderable*);
    using GetAttachment = bool (*)(Renderable*, int, Matrix*);

    int index = self->attachment;
    if (index <= 0)
        return false;
    const Handle& key = reinterpret_cast<GetInventory>(self->methods[0x848 / 8])(self)->handle;
    Handle copy = {key.h};
    unsigned h = key.h;
    if (key.h == ~0u)
        return false;
    _ReadWriteBarrier();
    Entry& entry = g_Entities_141F33F58[h & 0xffff];
    if (entry.serial != copy.serial || !entry.weapon)
        return false;
    Renderable* model = entry.weapon->model;
    if (!model)
        return false;
    const Matrix* offset = reinterpret_cast<GetOffset>(model->methods[0x730 / 8])(model);
    if (!offset)
        return false;

    Matrix world;
    reinterpret_cast<GetAttachment>(self->renderer.methods[0xe0 / 8])(&self->renderer, index, &world);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(world.rows[0]);
    __m128 k = LoadRow(world.rows[2]);
    __m128 j = LoadRow(world.rows[1]);
    __m128 a = LoadRow(offset->rows[0]);
    __m128 b = LoadRow(offset->rows[1]);
    __m128 c = LoadRow(offset->rows[2]);
    __m128 x = MultiplyRow(i, a, b, c, mask);
    __m128 y = MultiplyRow(j, a, b, c, mask);
    __m128 z = MultiplyRow(k, a, b, c, mask);
    _mm_storeu_ps(world.rows[0], x);
    _mm_storeu_ps(world.rows[1], y);
    _mm_storeu_ps(world.rows[2], z);
    MatrixAngles_14042AAA0(&world, angles);
    origin->x = x.m128_f32[3];
    origin->y = y.m128_f32[3];
    origin->z = z.m128_f32[3];
    return true;
}
