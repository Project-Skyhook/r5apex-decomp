// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

extern "C" void TransformBounds_14028F080(const void* xform, __m128* outMins, __m128* outMaxs);
extern "C" bool CheckEntKindGL1(void* self);
extern "C" void UpdateAbsPosition_140D00790(void* entity);

namespace
{
union Point
{
    struct { Vector xyz; float w; };
    __m128 value;
};

struct CollisionEntity
{
    u8 _pad0[560];
    u32 m_iEFlags;         // 560 (0x230)
    u8 _pad234[1024 - 564];
    u8 m_rgflCoordinateFrame[0x50]; // 1024 (64 * 16)
    Vector m_vecAbsOrigin; // 1104 (69 * 16)
};

struct CollisionProperty
{
    u8 _pad0[0x08];
    CollisionEntity* m_pOuter;   // 0x08
    Vector m_vecMins;      // 0x10
    Vector m_vecMaxs;      // 0x1C
};
}

// @decomp va=0x140b73620 symbol=CCollisionProperty_WorldSpaceAABB status=cleaned name=CCollisionProperty::WorldSpaceAABB subsys=particles
extern "C" DECOMP_NOINLINE void CCollisionProperty_WorldSpaceAABB(CollisionProperty* self, __m128* bounds)
{
    Point temp;
    temp.xyz = self->m_vecMins;
    temp.w = 1.0f;
    *reinterpret_cast<Point*>(bounds) = temp;
    temp.xyz = self->m_vecMaxs;
    temp.w = 1.0f;
    *reinterpret_cast<Point*>(bounds + 1) = temp;

    bool isRotated = CheckEntKindGL1(self);
    CollisionEntity* ent = self->m_pOuter;
    if (isRotated)
    {
        if (static_cast<byte>(ent->m_iEFlags >> 11) & 1)
            UpdateAbsPosition_140D00790(ent);
        TransformBounds_14028F080(ent->m_rgflCoordinateFrame, &bounds[0], &bounds[1]);
    }
    else
    {
        if (static_cast<byte>(ent->m_iEFlags >> 11) & 1)
            UpdateAbsPosition_140D00790(ent);
        const Vector& pos = ent->m_vecAbsOrigin;
        __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&pos)));
        __m128 origin = _mm_movelh_ps(xy, _mm_load_ss(&pos.z));
        bounds[0] = _mm_add_ps(_mm_loadu_ps(reinterpret_cast<float*>(bounds)), origin);
        bounds[1] = _mm_add_ps(_mm_loadu_ps(reinterpret_cast<float*>(bounds + 1)), origin);
    }
}
