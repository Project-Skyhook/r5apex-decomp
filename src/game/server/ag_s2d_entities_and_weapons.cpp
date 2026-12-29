// Server entity spawn/precache, NPC/player callbacks, weapon slot, and state helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2DBatch3
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CEntInfoExt
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad0c[0x14];
    u8* m_pProp;        // +0x20
    const char* m_pName;// +0x28
};
static_assert(sizeof(CEntInfoExt) == 0x30, "CEntInfoExt stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CUtlVectorHandle
{
    u32* m_pMemory;     // +0x00
    s64 m_nAllocCount;  // +0x08
    u8 pad10[0x08];
    s32 m_nSize;        // +0x18
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CEntInfoExt g_EntInfoListExt_14241F1A0[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pModelInfo_14D40B328;
extern "C" u8 g_StringTable_1657893A8[];
extern "C" const char* g_pEditorRefModel_165C54D18;
extern "C" const char* g_pEmptyModel_165C4EAC8;
extern "C" u8 g_ModelListCount_165C54E18[];
extern "C" u8** g_ppModelList_165C54E00;
extern "C" u32 g_GlobalFlags_14D4ECF2C;
extern "C" bool g_bFlagZero_14D4ECF94;
extern "C" bool g_bSkipModelPrecache_14D4EBF4D;
extern "C" u8 g_vftable_14154DA00[];
extern "C" Vec3 g_Vec3Invalid_141F06DE0;
extern "C" Vec3 g_Vec3Fallback_167215060;
extern "C" u8 g_EventDataA_141725BC0[];
extern "C" u8 g_EventDataB_141729030[];
extern "C" u8* g_pDroneTypeTable_165E4B850;
extern "C" u8* g_pTraceStack_165C0AE08;
extern "C" s32 g_nTraceStackTop_165C0AE08;
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ClientFlagsMask_165C4D210[];
extern "C" u8 g_ClientSlotDataA_165C4E230[];
extern "C" u8 g_ClientSlotDataB_165C4DA30[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" s32 Atoi_1411ADD80(const char* str);
extern "C" void UtlVector_Grow_1401E9C50(CUtlVectorHandle* vec);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" void EntityFilterFallback_140EDB3F0(u8* self, u8* ent, u32 val);
extern "C" bool DroneCanAct_140E90AB0(u8* drone, bool flag);
extern "C" void DroneTrigger_140CA31C0(u8* comp);
extern "C" bool PassengerCheck_140C448D0(u8* self, u8* player);
extern "C" Vec3* ComputeFallbackOrigin_140CA4490(u8* self, Vec3* outVec);
extern "C" u16 ComputeFlagA_14046CD60(u8* arg);
extern "C" u16 ComputeFlagB_14046CD70(u8* arg);
extern "C" void RegisterScriptTable_140C6FE00(u8* sys, u8* table, s32 count);
extern "C" void PostSystemInit_140E51630(u8* sys);
extern "C" bool CheckTeamRelation_140BB6920(s32 teamA, s32 teamB);
extern "C" const char* LookupString_14047BDA0(u8* table, const char* str);
extern "C" const char* FindString_14047BD30(u8* table, const char* str);
extern "C" bool BaseKeyValue_140B5B2E0(u8* self, const char* key, const char* val);
extern "C" s32 GetPlayerIndex_140C61770(s32 slot);
extern "C" void GoliathDefault_140EDE470(u8* self, const s32* pDamage);
extern "C" s32 GetTargetIndex_140CCEBD0(u8* self, s32 kind);
extern "C" void GoliathStopMove_140F0C730(u8* comp);
extern "C" bool GetEntityFromVM_1410586E0(u8* vm, u8** outEnt);
extern "C" void EntResetA_140DBCDD0(u8* ent, s32 val);
extern "C" void EntResetB_140DBCB00(u8* ent, s32 val);
extern "C" s32 PushVMInt_141055B50(u8* vm, u8* val);
extern "C" void ClearOffhand_140CDA9F0(u8* self, s32 idx);
extern "C" void SetEFlags_140B59DB0(u8* self, u32 bits);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void GridStep_140D50BD0(u8* self, s32 x, s32 y, float delay);
extern "C" void GridThink_140D50E90(u8* self);
extern "C" void ImportantSoundBaseSpawn_140CFAA40(u8* self);
extern "C" void RelinkEntity_140D649B0(u8* self);
extern "C" void PlayerClearState_140DC7F40(u8* self, s32 a2, s32 a3, s32 a4);
extern "C" void PlayerExtraCleanup_140BEDD40(u8* self);
extern "C" void SetModelName_140CFDCC0(const char* model);
extern "C" void GetEntityCenter_140E457B0(Vec3* outVec, u8* ent);
extern "C" void UTIL_Remove_140E37010(u8* networkable);
extern "C" void SetSolidType_140B72690(u8* phys, s32 solid);
extern "C" void SetMoveType_140CFA4A0(u8* self, s32 moveType, s32 moveCollide);
extern "C" void AmbientGenericPostSpawn_140CFA810(u8* self);
extern "C" u8* FindWeaponByName_140B544E0(u8* inv, const char* name);
extern "C" void DroneStartAttack_140EBAE10(u8* self, float val);
extern "C" void GetPlayerStat_140C61490(s32 idx, s32* outStat);
extern "C" void VehicleLaunch_140C44810(u8* self);
extern "C" void BaseEntityCtor_140CE3770(u8* self, s32 a2);
extern "C" void PhysSetFlags_140B72A90(u8* phys, u32 flags);
extern "C" void PhysInitA_140B75090(u8* phys);
extern "C" void PhysInitB_140B74D70(u8* phys);
extern "C" void TriggerBaseEndTouch_140E27610(u8* self, u8* ent);
extern "C" s32 FindHandleIndex_140C7C040(u8* vec, const u32* pHandle);
extern "C" float GetDefaultWeaponStat_140ED5FF0(u8* self);
extern "C" const char* GetEntityClassname_140B61E30(u8* self);
extern "C" void PlayerFlagAct_140DDC860(u8* self, bool flag);
extern "C" void CtorBase_140D03E00(u8* self);
extern "C" void* GetSingleton_140462930();
extern "C" void AnimViewSetTarget_140DDA3A0(u8* self, u8* target);
extern "C" u8* GetWeaponFromSlot_140B544E0(u8* inv);
extern "C" s32 GetActiveSlot_140B545F0(u8* inv);
extern "C" void PlayerSetBool_140DD81C0(u8* player, bool val);
extern "C" void EntityFlagChanged_140C967F0(u8* self);
extern "C" bool CheckAddFlag_140DE8460(u8* self, u8* self2);
extern "C" void AddFlagFallback_140DBA430(u8* self, s32 val);
extern "C" void PlayerAction_140D31060(u8* player, u8* arg);
extern "C" bool CheckPlayerCond_140BABC00(u8* owner, u8* player);
extern "C" u8* GetTargetFromHandle_140FD89F0(u8* ent);

extern "C" u8 g_vftable_14154F508[];
extern "C" u8 g_vftable_1414DA970[];
extern "C" void* g_pSingleton_14D40B538;

FORCEINLINE u8* GetHandleEntity(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

FORCEINLINE void EdictOrFlag0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + edict * 2), 0x200);
    }
}

FORCEINLINE void EdictAndFlag(u8* ent, s16 mask)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
    _InterlockedAnd16(reinterpret_cast<volatile short*>(edicts + 0x40) + edict, mask);
}

} // namespace AgS2DBatch3

// @decomp va=0x140c44a80 symbol=Vehicle_QueryPlayerPassenger_140C44A80 status=cleaned name=sub_140c44a80 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Vehicle_QueryPlayerPassenger_140C44A80(u8* self, u8* ent)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
    {
        u8* player = (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent) ? ent : nullptr;
        return AgS2DBatch3::PassengerCheck_140C448D0(self, player);
    }
    AgS2DBatch3::Warning_1408DDB70("Cannot query about non-player passenger!");
    return false;
}

// @decomp va=0x140cdb7f0 symbol=NPC_GetTeamRelation_140CDB7F0 status=cleaned name=sub_140cdb7f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 NPC_GetTeamRelation_140CDB7F0(u8* self, u8* other)
{
    if (!other)
        return 3;
    if ((*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(other) + 0x1e8))(other) == 3)
        return 3;
    s32 otherTeam = *reinterpret_cast<s32*>(other + 0x594);
    if (otherTeam < 2)
        return 3;
    return AgS2DBatch3::CheckTeamRelation_140BB6920(*reinterpret_cast<s32*>(self + 0x594), otherTeam) ? 1 : 2;
}

// @decomp va=0x140cf9830 symbol=CacheDevModelNames_140CF9830 status=cleaned name=sub_140cf9830 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CacheDevModelNames_140CF9830()
{
    const char* s1 = AgS2DBatch3::LookupString_14047BDA0(AgS2DBatch3::g_StringTable_1657893A8, "mdl/dev/editor_ref.rmdl");
    AgS2DBatch3::g_pEditorRefModel_165C54D18 = (s1 && s1[0] != '\0') ? s1 : nullptr;
    const char* s2 = AgS2DBatch3::LookupString_14047BDA0(AgS2DBatch3::g_StringTable_1657893A8, "mdl/dev/empty_model.rmdl");
    AgS2DBatch3::g_pEmptyModel_165C4EAC8 = (s2 && s2[0] != '\0') ? s2 : nullptr;
}

// @decomp va=0x140d51090 symbol=Entity_ScheduleGridStep_140D51090 status=cleaned name=sub_140d51090 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ScheduleGridStep_140D51090(u8* self, s32 x, s32 y)
{
    if (x >= 0 && x < *reinterpret_cast<s32*>(self + 0xc10) && y >= 0 && y < *reinterpret_cast<s32*>(self + 0xc14))
    {
        ++*reinterpret_cast<s32*>(self + 0xc4c);
        AgS2DBatch3::GridStep_140D50BD0(self, x, y, -1.0f);
        *reinterpret_cast<void**>(self + 0x38) = reinterpret_cast<void*>(&AgS2DBatch3::GridThink_140D50E90);
        AgS2DBatch3::SetNextThink_140B5CEC0(self, AgS2DBatch3::gpGlobals_14D4EC368->m_flCurTime, nullptr);
    }
}

// @decomp va=0x140d2a750 symbol=ImportantSound_Spawn_140D2A750 status=cleaned name=shared_vfunc_d2a750 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ImportantSound_Spawn_140D2A750(u8* self)
{
    AgS2DBatch3::ImportantSoundBaseSpawn_140CFAA40(self);
    AgS2DBatch3::EdictAndFlag(self, ~0x10);
    AgS2DBatch3::RelinkEntity_140D649B0(self);
    AgS2DBatch3::EdictAndFlag(self, ~0x20);
    AgS2DBatch3::RelinkEntity_140D649B0(self);
}

// @decomp va=0x140dc17f0 symbol=CPlayer_UpdateOnRemove_140DC17F0 status=cleaned name=CPlayer::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_UpdateOnRemove_140DC17F0(u8* self)
{
    u8* eng = AgS2DBatch3::g_pEngineServer_14D4EC388;
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(eng) + 0x1f0))(eng, *reinterpret_cast<s16*>(self + 0x58) - 1);
    AgS2DBatch3::PlayerClearState_140DC7F40(self, 0, 0, 0);
    if (*reinterpret_cast<u8*>(self + 0x6d24) != 0)
        AgS2DBatch3::PlayerExtraCleanup_140BEDD40(self);
    eng = AgS2DBatch3::g_pEngineServer_14D4EC388;
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(eng) + 0x1f0))(eng, *reinterpret_cast<s16*>(self + 0x58) - 1);
}

// @decomp va=0x140deff60 symbol=CSimplePhysicsProp_Precache_140DEFF60 status=cleaned name=CSimplePhysicsProp::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSimplePhysicsProp_Precache_140DEFF60(u8* self)
{
    if (AgS2DBatch3::g_bSkipModelPrecache_14D4EBF4D)
        return;
    const char* name = *reinterpret_cast<const char**>(self + 0x68);
    if (!name)
    {
        name = AgS2DBatch3::LookupString_14047BDA0(AgS2DBatch3::g_StringTable_1657893A8, "mdl/error.rmdl");
        if (!name || name[0] == '\0')
            name = nullptr;
        *reinterpret_cast<const char**>(self + 0x68) = name;
    }
    AgS2DBatch3::SetModelName_140CFDCC0(name ? name : AgS2DBatch3::g_EmptyStr_141324120);
}

// @decomp va=0x140cbdc00 symbol=CAmbientGeneric_Spawn_140CBDC00 status=cleaned name=CAmbientGeneric::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAmbientGeneric_Spawn_140CBDC00(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0xb10) <= 0)
    {
        AgS2DBatch3::UTIL_Remove_140E37010(self + 0x40);
        return;
    }
    AgS2DBatch3::SetSolidType_140B72690(self + 0x328, 0);
    AgS2DBatch3::SetMoveType_140CFA4A0(self, 0, 0);
    AgS2DBatch3::SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    AgS2DBatch3::AmbientGenericPostSpawn_140CFA810(self);
}

// @decomp va=0x140cdeec0 symbol=SetActiveWeaponByName_140CDEEC0 status=cleaned name=sub_140cdeec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetActiveWeaponByName_140CDEEC0(u8* self, u32 slot, const char* name)
{
    if (slot >= 3u)
    {
        AgS2DBatch3::Warning_1408DDB70("SetActiveWeaponByName: invalid active slot specified %d", slot);
        return;
    }
    u8* wep = AgS2DBatch3::FindWeaponByName_140B544E0(self + 0x1688, name);
    if (wep)
        (*reinterpret_cast<void (**)(u8*, u32, u8*)>(*reinterpret_cast<u8**>(self) + 0xa10))(self, slot, wep);
}

// @decomp va=0x140ddd040 symbol=AssertIsPlayerAndFlag_140DDD040 status=cleaned name=sub_140ddd040 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AssertIsPlayerAndFlag_140DDD040(u8* ent, bool flag)
{
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
    {
        AgS2DBatch3::PlayerFlagAct_140DDC860(ent, flag);
        return;
    }
    const char* name = AgS2DBatch3::GetEntityClassname_140B61E30(ent);
    AgS2DBatch3::Warning_1408DDB70("Given entity %s is not a player", name);
}

// @decomp va=0x140e31840 symbol=CTriggerAutoCrouch_EndTouch_140E31840 status=cleaned name=CTriggerAutoCrouch::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerAutoCrouch_EndTouch_140E31840(u8* self, u8* ent)
{
    AgS2DBatch3::TriggerBaseEndTouch_140E27610(self, ent);
    u32 h = ent ? *reinterpret_cast<u32*>(ent + 8) : 0xffffffffu;
    if (AgS2DBatch3::FindHandleIndex_140C7C040(self + 0xc88, &h) != -1 && ent)
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent);
}

// @decomp va=0x140d5ef40 symbol=CServerGameClients_SetBool_140D5EF40 status=cleaned name=CServerGameClients::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_SetBool_140D5EF40(u8* self, s16 edict, bool val)
{
    if (edict == -1)
        return;
    u8* ent = *reinterpret_cast<u8**>(AgS2DBatch3::gpGlobals_14D4EC368->m_pEdicts + 0x3c040 + static_cast<s64>(edict) * 8);
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        AgS2DBatch3::PlayerSetBool_140DD81C0(ent, val);
}

// @decomp va=0x140dcc300 symbol=Filter_HasValidTarget_140DCC300 status=cleaned name=sub_140dcc300 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_HasValidTarget_140DCC300(u8* self, u8* obj, u8* result)
{
    u8* ent = AgS2DBatch3::GetHandleEntity(*reinterpret_cast<u32*>(obj + 0x67d4));
    if (ent && AgS2DBatch3::GetTargetFromHandle_140FD89F0(ent))
        return result;
    return nullptr;
}

// @decomp va=0x140cdac90 symbol=Weapon_DropAndRemove_140CDAC90 status=cleaned name=shared_vfunc_cdac90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Weapon_DropAndRemove_140CDAC90(u8* self)
{
    u8* wep = AgS2DBatch3::GetWeaponFromSlot_140B544E0(self + 0x1688);
    if (wep)
    {
        (*reinterpret_cast<void (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(self) + 0x9f8))(self, self + 0x1688, wep);
        AgS2DBatch3::UTIL_Remove_140E37010(wep + 0x40);
    }
}

// @decomp va=0x140dba3d0 symbol=Entity_AppendOrFallback_140DBA3D0 status=cleaned name=sub_140dba3d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_AppendOrFallback_140DBA3D0(u8* self, s32 val)
{
    if (AgS2DBatch3::CheckAddFlag_140DE8460(self, self))
    {
        u64 count = *reinterpret_cast<u64*>(self + 0x6fc0);
        if (count < 1)
        {
            *reinterpret_cast<s32*>(self + 0x6fbc + count * 4) = val;
            ++*reinterpret_cast<u64*>(self + 0x6fc0);
        }
        return;
    }
    AgS2DBatch3::AddFlagFallback_140DBA430(self, val);
}

// @decomp va=0x140d0c9a0 symbol=HSQOBJECTSaveRestoreOps_Restore_140D0C9A0 status=cleaned name=HSQOBJECTSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void HSQOBJECTSaveRestoreOps_Restore_140D0C9A0(u8* self, u8** pDest, u8* restore)
{
    u8* dest = *pDest;
    u8 hasObj = 0;
    (*reinterpret_cast<void (**)(u8*, u8*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x80))(restore, &hasObj, 1, 0);
    if (hasObj != 0)
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(restore) + 0x148))(restore, dest, 1);
}

// @decomp va=0x140db61c0 symbol=Entity_GetActiveSlotEntity_140DB61C0 status=cleaned name=sub_140db61c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_GetActiveSlotEntity_140DB61C0(u8* self)
{
    s32 slot = AgS2DBatch3::GetActiveSlot_140B545F0(self + 0x1688);
    if (static_cast<u32>(slot) >= 3u)
        return nullptr;
    u32 h = *reinterpret_cast<u32*>(self + 0x6390 + static_cast<s64>(slot) * 4);
    if (h != 0xffffffffu)
    {
        AgS2DBatch3::CEntInfo* info = &AgS2DBatch3::g_EntInfoList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140df9710 symbol=Entity_GetOverridePhys_140DF9710 status=cleaned name=shared_vfunc_df9710 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entity_GetOverridePhys_140DF9710(u8* self)
{
    s32 count = *reinterpret_cast<s32*>(self + 0x12f8);
    if (count != 0)
    {
        u8* list = (count > 0) ? *reinterpret_cast<u8**>(self + 0x1300) : nullptr;
        u8* target = AgS2DBatch3::GetHandleEntity(*reinterpret_cast<u32*>(list + 4));
        if (target)
            return *reinterpret_cast<u8**>(target + 0x3b8);
    }
    return *reinterpret_cast<u8**>(self + 0x3b8);
}

// @decomp va=0x140c96640 symbol=Entity_SetStateValue_140C96640 status=cleaned name=sub_140c96640 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_SetStateValue_140C96640(u8* self, s32 val)
{
    if (*reinterpret_cast<s32*>(self + 0x64) != -1)
    {
        *reinterpret_cast<u8*>(self + 0x70) = 0;
        *reinterpret_cast<s32*>(self + 0x5c) = 0x2b;
        return 0x2b;
    }
    *reinterpret_cast<s32*>(self + 0x60) = -1;
    if (*reinterpret_cast<s32*>(self + 0x5c) != val)
    {
        AgS2DBatch3::EntityFlagChanged_140C967F0(self);
        *reinterpret_cast<s32*>(self + 0x5c) = val;
    }
    return val;
}

// @decomp va=0x140d27400 symbol=SingletonHolder_Release_140D27400 status=cleaned name=sub_140d27400 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SingletonHolder_Release_140D27400(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 4) > 1)
    {
        void* s = AgS2DBatch3::g_pSingleton_14D40B538;
        if (!s)
        {
            s = AgS2DBatch3::GetSingleton_140462930();
            AgS2DBatch3::g_pSingleton_14D40B538 = s;
        }
        (*reinterpret_cast<void (**)(void*, void*)>(*reinterpret_cast<u8**>(s) + 0x28))(
            s, *reinterpret_cast<void**>(self + 0x10));
    }
    *reinterpret_cast<void**>(self + 0x10) = nullptr;
}

// @decomp va=0x140d78850 symbol=Entity_TogglePhysFlag8000_140D78850 status=cleaned name=sub_140d78850 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TogglePhysFlag8000_140D78850(u8* self)
{
    if (!self)
        return;
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (!phys)
        return;
    u16 flags = (*reinterpret_cast<u16 (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0xb0))(phys);
    flags ^= 0x8000u;
    (*reinterpret_cast<void (**)(u8*, u16)>(*reinterpret_cast<u8**>(phys) + 0xa8))(phys, flags);
}

// @decomp va=0x140dc52c0 symbol=AnimViewEntity_SetEntity_140DC52C0 status=cleaned name=sub_140dc52c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AnimViewEntity_SetEntity_140DC52C0(u8* self, u8* ent)
{
    if (!ent)
    {
        AgS2DBatch3::Warning_1408DDB70("AnimViewEntity_SetEntity(): invalid entity specified\n");
        return;
    }
    u8* anim = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x188))(ent);
    if (!anim)
    {
        AgS2DBatch3::Warning_1408DDB70("AnimViewEntity_SetEntity(): entity must be a CBaseAnimating\n");
        return;
    }
    AgS2DBatch3::AnimViewSetTarget_140DDA3A0(self, anim);
}
