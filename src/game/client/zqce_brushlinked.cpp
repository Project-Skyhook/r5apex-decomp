// Unregisters child entities in a brush group, converting their transforms back to world space.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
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
struct Effect
{
    byte pad[0x7a0];
    byte flags;
    byte pad2[15];
    int index;
};
struct Record
{
    byte pad[32];
    Effect* effect;
};
struct Effects
{
    Record* entries;
    s64 capacity, grow;
    int count;
};
extern "C" void Remove_14090D200(Effects*, int);
extern "C" void Stop_140B18DF0(Effect*, bool, bool, bool, bool);
struct Entity
{
    byte pad[0x830];
    Effects effects;
    byte gap[0x870 - 0x850];
    Matrix transform;
};
struct LinkedEntity : Entity
{
    byte reserved[0xa09 - sizeof(Entity)];
    bool active;
    byte fields[14];
    int group;
};
struct EntityList
{
    LinkedEntity** entities;
    s64 allocation, grow;
    int count;
};
extern "C" EntityList g_Entities_16434DC08;
extern "C" void ComputeOrigin_14061F810(Entity*);
extern "C" void Invert_14042B470(const Matrix*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void SetParent_14061AE90(Entity*, Entity*, int, int);
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector*);
extern "C" void SetAngles_14061ECA0(Entity*, const Vector*);

}

// @decomp va=0x1406441a0 symbol=Unregister_1406441A0 status=cleaned name=UnregisterBrush subsys=client_entities
extern "C" DECOMP_NOINLINE void Unregister_1406441A0(int group, Entity* parent)
{
    auto& list = g_Entities_16434DC08;
    s64 count = list.count;
    if (count <= 0) return;
    for (s64 index = 0; index < count; ++index)
    {
        auto* child = list.entities[index];
        if (child->group != group)
            continue;
        ComputeOrigin_14061F810(parent);
        ComputeOrigin_14061F810(child);
        Vector origin, angles;
        Matrix inverse;
        alignas(16) Matrix relative;
        Invert_14042B470(&parent->transform, &inverse);
        __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
        __m128 i = LoadRow(inverse.rows[0]);
        __m128 j = LoadRow(inverse.rows[1]);
        __m128 k = LoadRow(inverse.rows[2]);
        __m128 b = LoadRow(child->transform.rows[1]);
        __m128 a = LoadRow(child->transform.rows[0]);
        __m128 c = LoadRow(child->transform.rows[2]);
        __m128 row0 = MultiplyRow(i, a, b, c, mask);
        _mm_store_ps(relative.rows[0], row0);
        __m128 row1 = MultiplyRow(j, a, b, c, mask);
        _mm_store_ps(relative.rows[1], row1);
        __m128 row2 = MultiplyRow(k, a, b, c, mask);
        _mm_store_ps(relative.rows[2], row2);
        MatrixAngles_14042AAA0(&relative, &angles);
        
        origin.x = _mm_cvtss_f32(_mm_shuffle_ps(row0, row0, 255));
        origin.y = _mm_cvtss_f32(_mm_shuffle_ps(row1, row1, 255));
        origin.z = _mm_cvtss_f32(_mm_shuffle_ps(row2, row2, 255));
        const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(child));
        SetParent_14061AE90(reinterpret_cast<Entity*>(_mm_cvtsi128_si64(address)), nullptr, 0, 0);
        SetOrigin_14061E9A0(child, &origin);
        SetAngles_14061ECA0(child, &angles);
        if (child->active)
        {
            for (int i = child->effects.count - 1; i >= 0; --i)
            {
                auto* effect = child->effects.entries[i].effect;
                Remove_14090D200(&child->effects, i);
                effect->index = -1;
                Stop_140B18DF0(effect, false, true, false, false);
                effect->flags |= 0x20;
            }
            child->active = false;
        }
    }
}
