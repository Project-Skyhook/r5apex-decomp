// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct PlaneEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;
    u8 pad234[0x1CC];
    f32 m_planeX;
    u8 pad404[0x0C];
    f32 m_planeY;
    u8 pad414[0x0C];
    f32 m_planeZ;
    u8 pad424[0x18C];
    volatile f32 m_flPlaneDist;
};

// Position bits are copied as one pair of floats and a final component.
struct PointBits { double xy; int z; };

struct PlaneQuery
{
    u8 pad00[0x10];
    PointBits position;
    Vector normal;
    u8 pad2c[0x34];
    PlaneEnt* m_pEnt;
};

extern "C" void CalcAbsOrigin_140D00790(PlaneEnt* self);
static FORCEINLINE bool CheckHalfSpace(PlaneEnt* ent, const Vector* pt, float zero)
{
    f32 dist = ent->m_flPlaneDist;
    if (dist != zero)
    {
        if (static_cast<u8>(ent->m_iEFlags >> 11) & 1u)
            CalcAbsOrigin_140D00790(ent);
        f32 dot = ent->m_planeY * pt->y + ent->m_planeX * pt->x + ent->m_planeZ * pt->z;
        if (dot * dist > zero || dot * dot < dist * dist)
            return false;
    }
    return true;
}
}

// @decomp va=0x140bcb8c0 symbol=PlaneQuery_Check_140BCB8C0 status=cleaned name=sub_140bcb8c0 subsys=particles
extern "C" DECOMP_NOINLINE bool PlaneQuery_Check_140BCB8C0(PlaneQuery* self)
{
    PlaneEnt* ent = self->m_pEnt;
    volatile PointBits point;
    const float zero = _mm_cvtss_f32(_mm_setzero_ps());
    const double xy = self->position.xy;
    const int z = self->position.z;
    _ReadWriteBarrier();
    point.xy = xy;
    point.z = z;
    return CheckHalfSpace(ent, &self->normal, zero);
}
