// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from sv_world_ops_7.cpp ---
namespace ag_u0 {
// FindEntityInSphere: walks global entity list and returns the first entity whose OBB intersects the sphere.

namespace FindEntInSphere
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    u32 m_RefEHandle;      // +0x08
    byte pad0C[0x4c];
    s16 m_iEdict;          // +0x58
    byte pad5A[0x2ce];
    byte m_Collision[0x10];// +0x328
    byte m_vecMins[0x0c];  // +0x338
    byte m_vecMaxs[0x0c];  // +0x344
    byte pad350[0x5aec];
    u8 m_bFlag5E3C;        // +0x5e3c
};

struct CEntInfo
{
    BaseEntity* m_pEntity; // +0x00
    u32 m_SerialNumber;    // +0x08
    u32 pad0C;
    CEntInfo* m_pPrev;     // +0x10
    CEntInfo* m_pNext;     // +0x18
    byte pad20[0x10];
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CEntInfo* g_pFirstEntInfo_14271F1A8;
extern "C" void WorldToLocal_140B380F0(void* col, const Vector* center, Vector* out);
extern "C" bool IsBoxIntersectingSphere_140318C50(void* mins, void* maxs, const Vector* localCenter, float radius);

using IsPlayerFn = bool (*)(BaseEntity*);
} // namespace FindEntInSphere

// @decomp va=0x140d37400 symbol=FindEntityInSphere_140D37400 status=cleaned name=sub_140d37400 subsys=server_and_world
extern "C" DECOMP_NOINLINE FindEntInSphere::BaseEntity* FindEntityInSphere_140D37400(
    void* unused, FindEntInSphere::BaseEntity* startEnt, const FindEntInSphere::Vector* center, float radius)
{
    using namespace FindEntInSphere;
    CEntInfo* info;
    if (startEnt)
    {
        u32 handle = startEnt->m_RefEHandle;
        u32 idx = (handle == 0xffffffffu) ? 0xffffu : (handle & 0xffffu);
        info = g_EntInfoList_14241F1A8[idx].m_pNext;
    }
    else
    {
        info = g_pFirstEntInfo_14271F1A8;
    }

    while (info)
    {
        BaseEntity* ent = info->m_pEntity;
        if (ent && ent->m_iEdict != -1)
        {
            if (!reinterpret_cast<IsPlayerFn>(ent->vtbl[0x2e8 / 8])(ent) || !ent->m_bFlag5E3C)
            {
                Vector localCenter;
                WorldToLocal_140B380F0(ent->m_Collision, center, &localCenter);
                if (IsBoxIntersectingSphere_140318C50(ent->m_vecMins, ent->m_vecMaxs, &localCenter, radius))
                    return ent;
            }
        }
        info = info->m_pNext;
    }
    return nullptr;
}
} // namespace ag_u0

// --- Merged from sv_world_ops_8.cpp ---
namespace ag_u1 {
// CScriptMover::InitPhysics: creates or disables physics object and attaches the mover physics wrapper.

namespace ScriptMoverV173
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime; // +0x10
};

struct PhysObj
{
    void** vtbl;
};

struct ScriptMover
{
    void** vtbl;
    byte pad08[0x30];
    void* m_pfnThink;          // +0x38
    byte pad40[0x28];
    const char* m_pModelName;  // +0x68
    byte pad70[0x1340];
    byte m_physWrap[0x08];     // +0x13b0
    PhysObj* m_pPhysObj;       // +0x13b8
    byte pad13C0[0x20c];
    u8 m_bUsePhysics;          // +0x15cc
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" u8 g_bNoPhysWarn_14D4EBF4D;
extern "C" bool BaseInitPhysics_140DF8D50(ScriptMover* self, bool enable);
extern "C" PhysObj* CreatePhysicsObj_140B5D850(ScriptMover* self, s32 solid, s32 flags, void* p1, void* p2, bool b);
extern "C" const char* GetEntityName_140B61E30(ScriptMover* self);
extern "C" void Warn_1408DDB70(const char* fmt, const char* name, const char* model);
extern "C" void SetNextThink_140B5CEC0(ScriptMover* self, float time, const char* ctx);
extern "C" PhysObj* InitPhysWrap_140F63990(void* wrap);
extern "C" void FallbackThink_140E0FF80();

using PrePhysFn = void (*)(ScriptMover*);
using AttachFn = void (*)(PhysObj*, PhysObj*, bool);
} // namespace ScriptMoverV173

// @decomp va=0x140c21cf0 symbol=CScriptMover_InitPhysics_140C21CF0 status=cleaned name=CScriptMover::vfunc_173 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CScriptMover_InitPhysics_140C21CF0(ScriptMoverV173::ScriptMover* self, bool enable)
{
    using namespace ScriptMoverV173;
    if (!enable)
        return BaseInitPhysics_140DF8D50(self, false);
    if (!self->m_bUsePhysics)
        return true;

    reinterpret_cast<PrePhysFn>(self->vtbl[0x570 / 8])(self);
    PhysObj* phys = CreatePhysicsObj_140B5D850(self, 2, 0x10, nullptr, nullptr, enable);
    if (!phys && !g_bNoPhysWarn_14D4EBF4D)
    {
        const char* model = self->m_pModelName;
        Warn_1408DDB70("Unable to initialize physics for %s with model %s.\n", GetEntityName_140B61E30(self), model);
        self->m_pfnThink = reinterpret_cast<void*>(&FallbackThink_140E0FF80);
        SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime, nullptr);
        return false;
    }
    PhysObj* wrap = InitPhysWrap_140F63990(self->m_physWrap);
    self->m_pPhysObj = wrap;
    reinterpret_cast<AttachFn>(wrap->vtbl[0x10 / 8])(wrap, phys, true);
    return true;
}
} // namespace ag_u1

// --- Merged from sv_world_ops_9.cpp ---
namespace ag_u2 {
// CServerGameDLL::LevelShutdown: tears down non-preserved entities, cleans registered systems, and resets global state.

namespace ServerGameDLLShutdown
{
struct BaseEntity
{
    void** vtbl;
    u32 m_hRef;     // +0x08
    byte pad0C[0x224];
    u32 m_iEFlags;  // +0x230
};

struct EntInfo
{
    BaseEntity* m_pEntity; // +0x00
    u32 m_SerialNumber;    // +0x08
    u32 m_pad0C;
    EntInfo* m_pPrev;      // +0x10
    EntInfo* m_pNext;      // +0x18
    byte pad20[0x10];
};
static_assert(sizeof(EntInfo) == 0x30, "EntInfo size");

struct SystemVec
{
    void** m_pMemory;
    s64 m_Capacity;
    s64 m_GrowSize;
    s32 m_Size;
};

struct SubState
{
    byte pad00[0x6c];
    s32 m_nState;
};

struct GlobalState
{
    byte pad00[0x48];
    SubState* m_pSub;
};

struct IServerSystem
{
    void** vtbl;
};

extern "C" u8 g_bFlag_14D4ECBDC;
extern "C" u8 g_bFlag_14D4E6F1B;
extern "C" EntInfo* g_pFirstEnt_14271F1A8;
extern "C" EntInfo g_EntInfoList_14241F1A8[];
extern "C" s32 g_nCount_165C55768;
extern "C" SystemVec g_Systems_142371A98;
extern "C" GlobalState* g_pGlobalState_14D4ECBE8;
extern "C" IServerSystem* g_pSystem_14232C938;
extern "C" void CleanupItem_1403CC600(void* item);

using TermFn = void (*)(BaseEntity*);
using ResetFn = void (*)(IServerSystem*, u32);
} // namespace ServerGameDLLShutdown

// @decomp va=0x140d56b20 symbol=CServerGameDLL_LevelShutdown_140D56B20 status=cleaned name=CServerGameDLL::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_LevelShutdown_140D56B20(void*)
{
    using namespace ServerGameDLLShutdown;
    if (g_bFlag_14D4ECBDC)
        return;

    g_nCount_165C55768 = 0;
    for (BaseEntity* ent = g_pFirstEnt_14271F1A8 ? g_pFirstEnt_14271F1A8->m_pEntity : nullptr; ent; )
    {
        if (!(u8(ent->m_iEFlags >> 1) & 1))
            reinterpret_cast<TermFn>(ent->vtbl[0xe8 / 8])(ent);

        u32 idx = ent->m_hRef == 0xffffffffu ? 0xffffu : (ent->m_hRef & 0xffffu);
        EntInfo* info = &g_EntInfoList_14241F1A8[idx];
        EntInfo* next = info ? info->m_pNext : nullptr;
        ent = next ? next->m_pEntity : nullptr;
    }

    s32 count = g_Systems_142371A98.m_Size;
    for (s64 i = 0; i < count; ++i)
        CleanupItem_1403CC600(g_Systems_142371A98.m_pMemory[i]);

    g_bFlag_14D4E6F1B = 0;
    if (g_pGlobalState_14D4ECBE8->m_pSub->m_nState == 0)
        reinterpret_cast<ResetFn>(g_pSystem_14232C938->vtbl[0x80 / 8])(g_pSystem_14232C938, 0);
}
} // namespace ag_u2
