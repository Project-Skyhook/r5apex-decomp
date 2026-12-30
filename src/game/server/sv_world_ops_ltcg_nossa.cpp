// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
// Server lag compensation wrapper entry point.

#include "mathlib/vector.h"

namespace LagCompensation
{

struct CBaseEntity
{
    u8 pad00[0x08];
    u32 m_hEnt; // +0x08
};

extern "C"
{
    extern u32 g_LagCompTarget_1427BCBAC;
    extern Vector g_Vec3Zero_167215060;
    void StartLagCompensationChecked_140DE4FE0(void* self, CBaseEntity* player, s32 flags, const Vector* pos, const Vector* ang, float t0);
}

// The checked entry point derives the time window from the player command.
static DECOMP_NOINLINE void StartLagCompInner_140DE4FE0(void* self, CBaseEntity* player, s32 flags, const Vector* pos, const Vector* ang, float t0, float, float)
{
    StartLagCompensationChecked_140DE4FE0(self, player, flags, pos, ang, t0);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void StartLagCompensationWithWindow(void* s, CBaseEntity* p, s32 f, const Vector* pos, const Vector* ang, float t0, float t1, float t2)
{
    StartLagCompInner_140DE4FE0(s, p, f, pos, ang, t0, t1, t2);
}

// @decomp va=0x140de4fa0 symbol=StartLagCompWrapper_140DE4FA0 status=cleaned name=sub_140de4fa0 subsys=server_and_world
// Records the optional lag-compensation target handle and forwards with zero vectors and floats.
extern "C" DECOMP_NOINLINE void StartLagCompWrapper_140DE4FA0(void* self, CBaseEntity* player, s32 flags, CBaseEntity* target)
{
    g_LagCompTarget_1427BCBAC = target ? target->m_hEnt : 0xffffffffu;
    StartLagCompInner_140DE4FE0(self, player, flags, &g_Vec3Zero_167215060, &g_Vec3Zero_167215060, 0.0f, 0.0f, 0.0f);
}

} // namespace LagCompensation
