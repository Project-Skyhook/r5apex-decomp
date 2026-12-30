// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct PlaneEnt
{
    u8 pad00[0x40c];
    volatile f32 m_flPlaneDist;
    u8 pad410[0x460];
    f32 m_planeX;
    u8 pad874[0xc];
    f32 m_planeY;
    u8 pad884[0xc];
    f32 m_planeZ;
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

extern "C" void CalcAbsOrigin_14061F810(PlaneEnt* self);
static FORCEINLINE bool CheckHalfSpace(PlaneEnt* ent, const Vector* pt, float zero)
{
    f32 dist = ent->m_flPlaneDist;
    if (dist != zero)
    {
        CalcAbsOrigin_14061F810(ent);
        f32 dot = ent->m_planeY * pt->y + ent->m_planeX * pt->x + ent->m_planeZ * pt->z;
        if (dot * dist > zero || dot * dot < dist * dist)
            return false;
    }
    return true;
}
}

// @decomp va=0x14084be90 symbol=PlaneQuery_Check_14084BE90 status=cleaned name=CheckPlane subsys=client_entities
extern "C" DECOMP_NOINLINE bool PlaneQuery_Check_14084BE90(PlaneQuery* self)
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
