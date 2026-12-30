// @decomp-ltcg

#include "tier0/platform.h"

namespace PhysicsNPCSolver
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern void* g_pEngineServer_14D4EC388;
    extern s16 g_CreateEntIdx_141725748;
    extern void* g_pSolverMgr_14D4EA6B0;
    extern Vector g_Vec3Zero_167215060;
    extern Vector g_AngZero_167215070;
    void* GetEntFactoryDict_140E36520();
    void __ext_DispatchSpawn_140D37B30(CBaseEntity* ent);
    void SetAbsOrigin_140D01340(CBaseEntity* ent, const Vector* pos);
    void SetAbsAngles_140D018F0(CBaseEntity* ent, const Vector* ang);
    void InitPhysicsSolver_140D899D0(CBaseEntity* solver);
    void EntSetNextThink_140B5CEC0(CBaseEntity* ent, float time, const char* ctx);
}

extern "C" DECOMP_NOINLINE void PhysicsSolverSpawn_140D37B30(void*, CBaseEntity* ent)
{
    __ext_DispatchSpawn_140D37B30(ent);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void PhysicsSolverDispatchSpawn(void* u, CBaseEntity* e)
{
    PhysicsSolverSpawn_140D37B30(u, e);
}

static __forceinline CBaseEntity* CreateEntByName(const char* name)
{
    void* dict = GetEntFactoryDict_140E36520();
    u8* net = reinterpret_cast<u8* (*)(void*, const char*)>((*reinterpret_cast<void***>(dict))[1])(dict, name);
    g_CreateEntIdx_141725748 = -1;
    return net ? *reinterpret_cast<CBaseEntity**>(net + 8) : nullptr;
}

// @decomp va=0x140d8a230 symbol=CreatePhysicsNPCSolver_140D8A230 status=cleaned name=sub_140d8a230 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreatePhysicsNPCSolver_140D8A230(CBaseEntity* entA, CBaseEntity* entB, void*, float duration)
{
    void* mgr = g_pSolverMgr_14D4EA6B0;
    if (reinterpret_cast<bool (*)(void*, CBaseEntity*, CBaseEntity*)>((*reinterpret_cast<void***>(mgr))[0x18 / 8])(mgr, entA, entB))
        return nullptr;
    CBaseEntity* solver = CreateEntByName("physics_npc_solver");
    if (solver)
    {
        SetAbsOrigin_140D01340(solver, &g_Vec3Zero_167215060);
        SetAbsAngles_140D018F0(solver, &g_AngZero_167215070);
        reinterpret_cast<void (*)(CBaseEntity*, CBaseEntity*)>(solver->vftable[0x98 / 8])(solver, nullptr);
        PhysicsSolverSpawn_140D37B30(nullptr, solver);
    }
    else
    {
        void* eng = g_pEngineServer_14D4EC388;
        reinterpret_cast<void (*)(void*)>((*reinterpret_cast<void***>(eng))[0xa8 / 8])(eng);
        solver = nullptr;
    }
    u8* s = reinterpret_cast<u8*>(solver);
    *reinterpret_cast<u32*>(s + 0xb20) = entA ? entA->m_hEnt : 0xffffffffu;
    *reinterpret_cast<u32*>(s + 0xb24) = entB ? entB->m_hEnt : 0xffffffffu;
    *reinterpret_cast<volatile float*>(s + 0xb30) = duration;
    *reinterpret_cast<u64*>(s + 0xb28) = 0;
    s[0xb38] = 1;
    InitPhysicsSolver_140D899D0(solver);
    float next = gpGlobals_14D4EC368->m_flCurTime + *reinterpret_cast<float*>(s + 0xb30);
    *reinterpret_cast<float*>(s + 0xb34) = next;
    EntSetNextThink_140B5CEC0(solver, next, nullptr);
    return solver;
}
}
