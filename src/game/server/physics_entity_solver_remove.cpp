#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

struct IPhysicsSolver
{
    void* vtbl;
};

extern "C" IPhysicsSolver* g_pPhysSolver_14D4EA6B0;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

extern "C" s64 CBaseEntity_UpdateOnRemove_140CF7B80(void* self);

// @decomp va=0x140d8a4e0 size=209 symbol=CPhysicsEntitySolver_vfunc_134_140D8A4E0 status=cleaned name=CPhysicsEntitySolver::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE s64 CPhysicsEntitySolver_vfunc_134_140D8A4E0(u32* self)
{
    u32 firstHandle = self[708];
    u8* secondEnt = nullptr;
    u8* firstEnt;
    if (firstHandle == 0xFFFFFFFFu || g_EntInfoList_14241F1A8[u16(firstHandle)].serial != static_cast<u16>(firstHandle >> 16))
        firstEnt = nullptr;
    else
        firstEnt = g_EntInfoList_14241F1A8[u16(firstHandle)].entity;

    u32 secondHandle = self[709];
    if (IsAssigned(secondHandle) &&
        g_EntInfoList_14241F1A8[u16(secondHandle)].serial == static_cast<u16>(secondHandle >> 16))
        secondEnt = g_EntInfoList_14241F1A8[u16(secondHandle)].entity;

    if (firstEnt)
    {
        if (!secondEnt)
            return CBaseEntity_UpdateOnRemove_140CF7B80(self);
        using Fn = void (*)(IPhysicsSolver*, u8*, u8*, Entry*);
        (*reinterpret_cast<Fn**>(g_pPhysSolver_14D4EA6B0))[16 / 8](
            g_pPhysSolver_14D4EA6B0,
            firstEnt,
            secondEnt,
            g_EntInfoList_14241F1A8);
    }

    if (secondEnt)
    {
        u32 revision = self[712];
        if (*reinterpret_cast<u32*>(secondEnt + 932) != revision)
        {
            s16 edictIdx = *reinterpret_cast<s16*>(secondEnt + 88);
            if (edictIdx != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[edictIdx], 0x200);
            *reinterpret_cast<u32*>(secondEnt + 932) = revision;
        }
    }

    return CBaseEntity_UpdateOnRemove_140CF7B80(self);
}
