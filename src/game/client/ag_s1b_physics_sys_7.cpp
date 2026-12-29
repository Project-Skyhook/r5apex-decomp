// CPhysicsSystem::vfunc_7 releases active physics environment and clears state.
#include "tier0/platform.h"

namespace PhysicsSys7Impl
{
struct IPhysicsVtbl
{
    u8 m_pad00[0x48];
    void (*DestroyEnvironment)(void* self, void* env);
    u8 m_pad50[0x10];
    void (*Reset)(void* self);
};

struct IPhysics
{
    IPhysicsVtbl* vtbl;
};

extern "C" IPhysics* g_pPhysics_14D4D96E8;
extern "C" void* g_pPhysEnv_14D4D96F0;
extern "C" s32 g_nPhysState_1422DC040;
extern "C" u32 g_nPhysHandle_16571040C;
extern "C" u8 g_bPhysFlag_14D4DD016;
extern "C" void* g_pPhysCache_1417242E8;
extern "C" u8 g_PhysBuffer_165710480[0x800];

extern "C" void PhysHandle_Release_14045BF20(u32 handle, s64 arg1, s64 arg2);
extern "C" void PhysSubsys_Shutdown_140A88000();
extern "C" void PhysCache_Clear_140A844A0(void* cache);
extern "C" void* memset(void* dst, s32 val, size_t n);
} // namespace PhysicsSys7Impl

using namespace PhysicsSys7Impl;

// @decomp va=0x1407377a0 symbol=PhysicsSystem_Shutdown_1407377A0 status=cleaned name=CPhysicsSystem::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void PhysicsSystem_Shutdown_1407377A0()
{
    g_nPhysState_1422DC040 = 0;
    g_pPhysics_14D4D96E8->vtbl->DestroyEnvironment(g_pPhysics_14D4D96E8, g_pPhysEnv_14D4D96F0);
    g_pPhysEnv_14D4D96F0 = nullptr;
    g_pPhysics_14D4D96E8->vtbl->Reset(g_pPhysics_14D4D96E8);

    if (g_nPhysHandle_16571040C)
    {
        PhysHandle_Release_14045BF20(g_nPhysHandle_16571040C, 0, -1);
        g_nPhysHandle_16571040C = 0;
    }

    g_bPhysFlag_14D4DD016 = 0;
    PhysSubsys_Shutdown_140A88000();
    PhysCache_Clear_140A844A0(g_pPhysCache_1417242E8);
    memset(g_PhysBuffer_165710480, 0, sizeof(g_PhysBuffer_165710480));
}
