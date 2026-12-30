// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "mathlib/vmatrix.h"

namespace
{
struct CBaseEntity;
struct EntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    byte pad[36];
};

extern "C" EntInfo g_EntList_14241F1A8[];
extern "C" void GetAttachAngles_140CC95D0(CBaseEntity*, Vector*, float);
extern "C" void AngleVectors_14042AE00(const Vector*, Vector*, Vector*);
extern "C" matrix3x4_t* EntityToWorld_140D01240(CBaseEntity*, matrix3x4_t*);
extern "C" void SetLocalVel_140D025E0(CBaseEntity*, const Vector*);
}

// @decomp va=0x140cc8fc0 size=270 symbol=Entity_UpdateAttachVel_140CC8FC0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_UpdateAttachVel_140CC8FC0(CBaseEntity* self)
{
    if (!(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xdbc) & 0x1000))
        return;
    Vector ang;
    GetAttachAngles_140CC95D0(self, &ang, 0.0f);
    Vector fwd;
    AngleVectors_14042AE00(&ang, reinterpret_cast<Vector*>(reinterpret_cast<u8*>(self) + 0xe74), &fwd);
    const u32& h = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x310);
    if (h == 0xffffffffu)
        return;
    EntInfo* info = &g_EntList_14241F1A8[h & 0xffffu];
    if (info->m_SerialNumber != (h >> 16) || !info->m_pEntity)
        return;
    matrix3x4_t xform;
    matrix3x4_t* __restrict m = EntityToWorld_140D01240(self, &xform);
    float fy = fwd.y;
    float fx = fwd.x;
    float fz = fwd.z;
    fwd.x = fy * m->m_flMatVal[1][0] + fx * m->m_flMatVal[0][0] + fz * m->m_flMatVal[2][0];
    fwd.y = fx * m->m_flMatVal[0][1] + fy * m->m_flMatVal[1][1] + fz * m->m_flMatVal[2][1];
    fwd.z = fx * m->m_flMatVal[0][2] + fy * m->m_flMatVal[1][2] + fz * m->m_flMatVal[2][2];
    SetLocalVel_140D025E0(self, &fwd);
}
