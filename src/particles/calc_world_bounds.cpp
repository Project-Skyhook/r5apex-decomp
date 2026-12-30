#include <intrin.h>
#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" void sub_140B743B0(void* colProp, Vector* outMins, Vector* outMaxs);
extern "C" void sub_140D00790(void* ent);

struct CBaseEntity
{
    u8 _pad00[0x230];
    u32 m_iEFlags;         // 0x230
    u8 _pad234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
};

struct CCollisionProperty
{
    u8 _pad00[0x08];
    CBaseEntity* m_pOuter; // 0x08
    u8 _pad10[0x20];
    u8 m_bDirty;                // 0x30
    u8 _pad31[0x27];
    Vector m_vecRelMins;        // 0x58
    Vector m_vecRelMaxs;        // 0x64
};

#pragma float_control(precise, on, push)
// @decomp-flags /d2SSAOptimizer-
// @decomp va=0x140b74c30 symbol=CCollisionProperty_CalcWorldBounds status=cleaned name=sub_140b74c30 subsys=particles
extern "C" DECOMP_NOINLINE void CCollisionProperty_CalcWorldBounds(
    CCollisionProperty* self,
    Vector* outMins,
    Vector* outMaxs)
{
    CBaseEntity* ent = self->m_pOuter;
    if (static_cast<u8>(ent->m_iEFlags >> 11) & 1)
        sub_140D00790(ent);

    if (self->m_bDirty)
    {
        self->m_bDirty = 0;
        sub_140B743B0(self, outMins, outMaxs);
        self->m_vecRelMins.x = outMins->x - ent->m_vecAbsOrigin.x;
        self->m_vecRelMins.y = outMins->y - ent->m_vecAbsOrigin.y;
        self->m_vecRelMins.z = outMins->z - ent->m_vecAbsOrigin.z;
        self->m_vecRelMaxs.x = outMaxs->x - ent->m_vecAbsOrigin.x;
        self->m_vecRelMaxs.y = outMaxs->y - ent->m_vecAbsOrigin.y;
        self->m_vecRelMaxs.z = outMaxs->z - ent->m_vecAbsOrigin.z;
    }
    else
    {
        const float originMins = ent->m_vecAbsOrigin.x;
        _ReadWriteBarrier();
        outMins->x = originMins + self->m_vecRelMins.x;
        const float minY = self->m_vecRelMins.y;
        _ReadWriteBarrier();
        outMins->y = minY + ent->m_vecAbsOrigin.y;
        outMins->z = self->m_vecRelMins.z + ent->m_vecAbsOrigin.z;
        outMaxs->x = _mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&ent->m_vecAbsOrigin.x), _mm_load_ss(&self->m_vecRelMaxs.x)));
        outMaxs->y = self->m_vecRelMaxs.y + ent->m_vecAbsOrigin.y;
        outMaxs->z = self->m_vecRelMaxs.z + ent->m_vecAbsOrigin.z;
    }
}
#pragma float_control(pop)
