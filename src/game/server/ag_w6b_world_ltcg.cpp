// @decomp-ltcg
// @decomp-flags /fp:precise
// Server entity creation, precache, light/script post-init, vehicle spawn, and think update helpers.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW6BWorldLtcg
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
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x30];
    float m_flFrameTime;    // +0x44
    u8 pad48[0x28];
    s32 m_nMaxEntities;     // +0x70
    u8 pad74[0x04];
    u8* m_pEdicts;          // +0x78
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern void* g_pEngineServer_14D4EC388;
    extern CEntInfo48 g_EntList_14241F1A8[];
    extern s16 g_CreateEntIdx_141725748;
    extern u16 g_CreateEntFlag_14172A654;
    extern u8 g_SoundscapeHashA_142895798[];
    extern u8 g_WaypointTableB_1428970D8[];
    extern u8 g_TaskListTableB_142896CE8[];
    extern u8* g_pCSMCVar_14241D438;
    extern void* g_pCSMLightObj_14D4ECBD0;
    extern u8 g_PrecacheTable_1427AA4A8[];
    extern CBaseEntity* g_pScriptNetDataGlobal_1695075E8;
    extern void* g_pScriptVM_14D4EA680;

    void* GetEntFactoryDict_140E36520();
    void __ext_DispatchSpawn_140D37B30(CBaseEntity* ent);
    void __ext_CallE5BD80_140E5BD80(CBaseEntity** pSelf);
    u8* HashLookup_14119FA5C(u8* key, s32 a2, u8* tableA, u8* tableB, s32 a5);
    void EntActivate_140E39180(u8* ent);
    void CallCCCE10_140CCCE10(CBaseEntity* ent);
    void CallFFB010_140FFB010(void* obj, void* arg);
    void CallE37170_140E37170(CBaseEntity* ent);
    void Call480190_140480190(u8* tbl, u16* outIdx, const char* name);
    void Call480280_140480280(u8* tbl, u16* outIdx, const char* name);
    void CallC181B0_140C181B0(CBaseEntity* ent, s32 a, s32 b);
    void CallScriptCallback_1410559F0(void* vm, const char* name);
    void SetAbsOrigin_140D01340(CBaseEntity* ent, const Vector* pos);
    void SetAbsAngles_140D018F0(CBaseEntity* ent, const Vector* ang);
    void SetModel_140B61AB0(CBaseEntity* ent, const char* model);
    void PrecacheModel_140CFDCC0(const char* name);
    void CallB72690_140B72690(u8* coll, s32 mode);
    void CallCCCCA0_140CCCCA0(CBaseEntity* ent);
    s32 CallCC53A0_140CC53A0(CBaseEntity* ent, s32 arg);
    void CallB4E7C0_140B4E7C0(CBaseEntity* ent, s32 idx);
    void EntSetNextThink_140B5CEC0(CBaseEntity* ent, float time, const char* ctx);
    void CallDED3E0_140DED3E0(CBaseEntity* ent);
    void CallD899D0_140D899D0(CBaseEntity* ent);
}

static DECOMP_NOINLINE void DispatchSpawn_140D37B30(void*, CBaseEntity* ent)
{
    __ext_DispatchSpawn_140D37B30(ent);
}

static DECOMP_NOINLINE void CallE5BD80_140E5BD80(void*, CBaseEntity** pSelf)
{
    __ext_CallE5BD80_140E5BD80(pSelf);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_DispatchSpawn_140D37B30(void* u, CBaseEntity* e)
{
    DispatchSpawn_140D37B30(u, e);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_CallE5BD80_140E5BD80(void* u, CBaseEntity** p)
{
    CallE5BD80_140E5BD80(u, p);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

static __forceinline void MarkEdictChanged(CBaseEntity* ent)
{
    s16 idx = ent->m_edict;
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}

static __forceinline CBaseEntity* CreateEntByName(const char* name)
{
    void* dict = GetEntFactoryDict_140E36520();
    u8* net = reinterpret_cast<u8* (*)(void*, const char*)>((*reinterpret_cast<void***>(dict))[1])(dict, name);
    g_CreateEntIdx_141725748 = -1;
    return net ? *reinterpret_cast<CBaseEntity**>(net + 8) : nullptr;
}

static __forceinline CBaseEntity* CreateAndSpawnEnt(const char* name)
{
    void* dict = GetEntFactoryDict_140E36520();
    u8* net = reinterpret_cast<u8* (*)(void*, const char*)>((*reinterpret_cast<void***>(dict))[1])(dict, name);
    g_CreateEntIdx_141725748 = -1;
    if (!net)
        return nullptr;
    CBaseEntity* ent = *reinterpret_cast<CBaseEntity**>(net + 8);
    DispatchSpawn_140D37B30(nullptr, ent);
    return ent;
}

// @decomp va=0x140c7c900 symbol=CreatePlayerWaypoint_140C7C900 status=cleaned name=sub_140c7c900 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CreatePlayerWaypoint_140C7C900()
{
    CBaseEntity* ent = CreateAndSpawnEnt("player_waypoint");
    return HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_WaypointTableB_1428970D8, 0);
}

// @decomp va=0x140db63a0 symbol=CreateEntWithFlag_140DB63A0 status=cleaned name=sub_140db63a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreateEntWithFlag_140DB63A0(const char* name, u16 flag)
{
    g_CreateEntFlag_14172A654 = flag;
    CBaseEntity* ent = CreateAndSpawnEnt(name);
    void* eng = g_pEngineServer_14D4EC388;
    if (reinterpret_cast<bool (*)(void*, s32)>((*reinterpret_cast<void***>(eng))[0x1f0 / 8])(eng, ent->m_edict - 1))
        CallCCCE10_140CCCE10(ent);
    return ent;
}

// @decomp va=0x140c06aa0 symbol=CreatePlayerTaskList_140C06AA0 status=cleaned name=sub_140c06aa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CreatePlayerTaskList_140C06AA0()
{
    CBaseEntity* ent = CreateAndSpawnEnt("player_tasklist");
    u8* obj = HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_TaskListTableB_142896CE8, 0);
    EntActivate_140E39180(obj);
    return obj;
}

// @decomp va=0x140d468f0 symbol=CCSMLightManager_Init_140D468F0 status=cleaned name=CCSMLightManager::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CCSMLightManager_Init_140D468F0(void*)
{
    if (*reinterpret_cast<s32*>(g_pCSMCVar_14241D438 + 0x6c) == 0 || g_pCSMLightObj_14D4ECBD0 != nullptr)
        return;
    CBaseEntity* ent = CreateAndSpawnEnt("env_cascade_light");
    if (ent)
    {
        reinterpret_cast<void (*)(CBaseEntity*)>(ent->vftable[0xc0 / 8])(ent);
        EntActivate_140E39180(reinterpret_cast<u8*>(ent));
    }
}

// @decomp va=0x140e390f0 symbol=PrecacheWeaponX_140E390F0 status=cleaned name=sub_140e390f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PrecacheWeaponX_140E390F0(void* arg)
{
    CBaseEntity* ent = CreateAndSpawnEnt("weaponx");
    if (!ent)
        return false;
    void* obj = reinterpret_cast<void* (*)(CBaseEntity*)>(ent->vftable[0x250 / 8])(ent);
    CallFFB010_140FFB010(obj, arg);
    reinterpret_cast<void (*)(CBaseEntity*)>(ent->vftable[0xc0 / 8])(ent);
    CallE37170_140E37170(ent);
    return true;
}

// @decomp va=0x140e39050 symbol=PrecacheEntityClass_140E39050 status=cleaned name=sub_140e39050 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PrecacheEntityClass_140E39050(const char* name)
{
    u16 idx;
    Call480190_140480190(g_PrecacheTable_1427AA4A8, &idx, name);
    if (idx != 0xffffu)
        return true;
    Call480280_140480280(g_PrecacheTable_1427AA4A8, &idx, name);
    CBaseEntity* ent = CreateAndSpawnEnt(name);
    if (!ent)
        return false;
    reinterpret_cast<void (*)(CBaseEntity*)>(ent->vftable[0xc0 / 8])(ent);
    CallE37170_140E37170(ent);
    return true;
}

// @decomp va=0x140e51960 symbol=CVScriptServerGameSystem_PostInit_140E51960 status=cleaned name=CVScriptServerGameSystem::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CVScriptServerGameSystem_PostInit_140E51960(u8* self)
{
    if (gpGlobals_14D4EC368->m_nMaxEntities != 1)
    {
        CBaseEntity* ent = CreateAndSpawnEnt("script_net_data_global");
        g_pScriptNetDataGlobal_1695075E8 = ent;
        CallC181B0_140C181B0(ent, 0, 0);
    }
    if (g_pScriptVM_14D4EA680 && gpGlobals_14D4EC368->m_nMaxEntities != 1)
        CallScriptCallback_1410559F0(g_pScriptVM_14D4EA680, "CodeCallback_PostEntityInit");
    self[0x1c] = 1;
}

// @decomp va=0x140cf9780 symbol=CreateEntityAt_140CF9780 status=cleaned name=sub_140cf9780 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreateEntityAt_140CF9780(const char* name, const Vector* origin, const Vector* angles, CBaseEntity* owner)
{
    CBaseEntity* ent = CreateEntByName(name);
    if (ent)
    {
        SetAbsOrigin_140D01340(ent, origin);
        SetAbsAngles_140D018F0(ent, angles);
        reinterpret_cast<void (*)(CBaseEntity*, CBaseEntity*)>(ent->vftable[0x98 / 8])(ent, owner);
        DispatchSpawn_140D37B30(nullptr, ent);
        return ent;
    }
    void* eng = g_pEngineServer_14D4EC388;
    reinterpret_cast<void (*)(void*)>((*reinterpret_cast<void***>(eng))[0xa8 / 8])(eng);
    return nullptr;
}

// @decomp va=0x140dec1a0 symbol=CPointSpotlight_ThinkUpdate_140DEC1A0 status=cleaned name=sub_140dec1a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPointSpotlight_ThinkUpdate_140DEC1A0(CBaseEntity* self)
{
    float next;
    if (ResolveHandle(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x310)))
        next = gpGlobals_14D4EC368->m_flFrameTime + gpGlobals_14D4EC368->m_flCurTime;
    else
        next = gpGlobals_14D4EC368->m_flCurTime + 0.1f;
    EntSetNextThink_140B5CEC0(self, next, nullptr);
    CallDED3E0_140DED3E0(self);
}

// @decomp va=0x140d89b10 symbol=CPhysicsNPCSolver_Spawn_140D89B10 status=cleaned name=CPhysicsNPCSolver::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysicsNPCSolver_Spawn_140D89B10(CBaseEntity* self)
{
    u8* e = reinterpret_cast<u8*>(self);
    if (e[0xb38])
    {
        CallD899D0_140D899D0(self);
    }
    else
    {
        CBaseEntity* target = ResolveHandle(*reinterpret_cast<u32*>(e + 0xb24));
        float* pTime = reinterpret_cast<float*>(reinterpret_cast<u8*>(target) + 0x3c0);
        if (*pTime < 3.4028234663852886e+38f)
            *pTime = 3.4028234663852886e+38f;
    }
    float next = *reinterpret_cast<float*>(e + 0xb30) + gpGlobals_14D4EC368->m_flCurTime;
    *reinterpret_cast<float*>(e + 0xb34) = next;
    EntSetNextThink_140B5CEC0(self, next, nullptr);
}

// @decomp va=0x140c46c90 symbol=CreateModelEntAt_140C46C90 status=cleaned name=sub_140c46c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreateModelEntAt_140C46C90(const char* className, const Vector* origin, const char* model, s32 seq)
{
    CBaseEntity* ent = CreateAndSpawnEnt(className);
    SetAbsOrigin_140D01340(ent, origin);
    SetModel_140B61AB0(ent, model);
    float* pScale = reinterpret_cast<float*>(reinterpret_cast<u8*>(ent) + 0xff4);
    if (*pScale != 1.0f)
    {
        MarkEdictChanged(ent);
        *pScale = 1.0f;
    }
    CallCCCCA0_140CCCCA0(ent);
    s32 idx = CallCC53A0_140CC53A0(ent, seq);
    if (idx != -1)
        CallB4E7C0_140B4E7C0(ent, idx);
    return ent;
}

// @decomp va=0x140e3cef0 symbol=CPlayerVehicle_Spawn_140E3CEF0 status=cleaned name=CPlayerVehicle::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerVehicle_Spawn_140E3CEF0(CBaseEntity* self)
{
    const char* mdl = *reinterpret_cast<const char**>(reinterpret_cast<u8*>(self) + 0x68);
    if (!mdl)
        mdl = "";
    PrecacheModel_140CFDCC0(mdl);
    SetModel_140B61AB0(self, mdl);
    CallB72690_140B72690(reinterpret_cast<u8*>(self) + 0x328, 0xb);
    u8* pFlag = reinterpret_cast<u8*>(self) + 0x120d;
    if (*pFlag != 0)
    {
        MarkEdictChanged(self);
        *pFlag = 0;
    }
    CBaseEntity* tmp = self;
    CallE5BD80_140E5BD80(nullptr, &tmp);
}

} // namespace AgW6BWorldLtcg
