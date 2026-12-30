// @decomp-flags /fp:precise
#include "game/server/entity_handle_cast.h"

namespace PhysicsNPCSolver
{
struct CBaseEntity { void** vftable; };

extern "C"
{
    extern void* g_pSolverMgr_14D4EA6B0;
    void* CreateMgr_140F63990(void* ctx);
}

// @decomp va=0x140d899d0 size=310 symbol=CPhysicsNPCSolver_InitSolver_140D899D0 status=cleaned name=CPhysicsNPCSolver::InitSolver subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysicsNPCSolver_InitSolver_140D899D0(u8* self)
{
    CBaseEntity* ent = ServerHandles::ResolveEntity<CBaseEntity>(*reinterpret_cast<u32*>(self + 0xb24));
    if (!ent)
        return;
    self[0xb38] = 1;
    CBaseEntity* other = ServerHandles::ResolveEntity<CBaseEntity>(*reinterpret_cast<u32*>(self + 0xb20));
    if (other)
    {
        void* notify = g_pSolverMgr_14D4EA6B0;
        (*reinterpret_cast<void (**)(void*, CBaseEntity*, CBaseEntity*)>(
            *reinterpret_cast<u8**>(notify) + 8))(
            notify, other, ent);
    }
    CBaseEntity* buf[0x400];
    s32 count = (*reinterpret_cast<s32 (**)(CBaseEntity*, CBaseEntity**, s32)>(
        reinterpret_cast<u8*>(ent->vftable) + 0x5b8))(ent, buf, 0x400);
    void* mgr = CreateMgr_140F63990(self + 0xb10);
    *reinterpret_cast<void**>(self + 0xb28) = mgr;
    for (s32 i = 0; i < count; ++i)
    {
        void* m = *reinterpret_cast<void**>(self + 0xb28);
        (*reinterpret_cast<void (**)(void*, CBaseEntity*, s32)>(*reinterpret_cast<u8**>(m) + 0x10))(m, buf[i], 0);
        (*reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(buf[i]->vftable) + 0xb8))(buf[i]);
    }
    void* m = *reinterpret_cast<void**>(self + 0xb28);
    (*reinterpret_cast<void (**)(void*, s32)>(*reinterpret_cast<u8**>(m) + 0x30))(m, 2);
}
}
