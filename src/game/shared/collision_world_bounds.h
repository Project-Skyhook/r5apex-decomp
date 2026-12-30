#pragma once
#include "mathlib/vector.h"
#include <intrin.h>

namespace CollisionBounds
{
union Point
{
    struct { Vector xyz; float w; };
    __m128 value;
};

template<class Entity>
struct CollisionProperty
{
    u8 _pad0[0x08];
    Entity* m_pOuter;   // 0x08
    Vector m_vecMins;      // 0x10
    Vector m_vecMaxs;      // 0x1C
};

template<class Entity>
static FORCEINLINE void LoadLocalBounds(const CollisionProperty<Entity>* self, __m128* bounds)
{
    Point temp;
    temp.xyz = self->m_vecMins;
    temp.w = 1.0f;
    *reinterpret_cast<Point*>(bounds) = temp;
    temp.xyz = self->m_vecMaxs;
    temp.w = 1.0f;
    *reinterpret_cast<Point*>(bounds + 1) = temp;
}

static FORCEINLINE void TranslateBounds(__m128* bounds, const Vector& pos)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&pos)));
    __m128 origin = _mm_movelh_ps(xy, _mm_load_ss(&pos.z));
    bounds[0] = _mm_add_ps(_mm_loadu_ps(reinterpret_cast<float*>(bounds)), origin);
    bounds[1] = _mm_add_ps(_mm_loadu_ps(reinterpret_cast<float*>(bounds + 1)), origin);
}
}
