// Server entity filters, trace helpers, damage definitions, and handle utilities.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2DBatch1
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;  // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CHandle
{
    u32 m_Index;
};

struct DamageDefTable
{
    u8* m_pData;        // +0x00
    u8 pad08[0x10];
    s32 m_nCount;       // +0x18
};

struct DamageDefEntry
{
    u8 data[0x120];
};
static_assert(sizeof(DamageDefEntry) == 0x120, "DamageDefEntry stride");

struct IntrusiveNode
{
    u8 pad00[0x1f0];
    IntrusiveNode* next; // +0x1f0
    IntrusiveNode* prev; // +0x1f8
};

struct DLinkNode
{
    u8 pad00[0x28];
    DLinkNode* next;     // +0x28
    DLinkNode* prev;     // +0x30
};

struct ThinkEntry
{
    u8 pad00[0x28];
    ThinkEntry* parent;  // +0x28
};

struct SlotItem
{
    u8 pad00[0x30];
    s32 handle;          // +0x30
    u8 active;           // +0x34
    u8 pad35[3];
};
static_assert(sizeof(SlotItem) == 0x38, "SlotItem stride");

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pWeaponNameRegistry_14D4EC3A0;
extern "C" u8* g_pSaveRestoreBlockMgr_14D4EC360;
extern "C" u8* g_pActiveMessage_14D4ECAF0;
extern "C" u8* g_pServerFlags_14D4ECEF8;
extern "C" u8* g_pPrecacheSystem_14D40B2F8;
extern "C" u8 g_PrecacheTarget_142388608[];
extern "C" u8 g_ServerGameDLLState_1427BCB20[];
extern "C" u32 g_ServerGameDLLRingIdx_1427BCC68;
extern "C" bool g_bSkipRingRecord_14D4EBF1A;
extern "C" bool g_bForceAllow_14D4EBF4D;
extern "C" DamageDefTable g_DamageDefs_165C4D0E0;
extern "C" u8* g_pDefaultSlot_1427C0300;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" SlotItem g_SlotItems_165C4EC30[];
extern "C" char g_IndentBuf_16A315C50[];
extern "C" s32 g_nMaxCmdArg_1417255D8;
extern "C" const char g_EmptyStr_141324120[];
extern "C" u8 g_ColorCorrectionType_142898A58[];
extern "C" u8 g_PostProcessType_14289C098[];
extern "C" u8 g_BaseEntityType_142895798[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void Error_140464C60(const char* fmt, ...);
extern "C" u8* FindEntityByClassname_140D37170(u8* self, u8* start, const char* cls);
extern "C" u8* DynamicCast_14119FA5C(u8* obj, s32 vfOffset, const void* srcType, const void* dstType, s32 isReference);
extern "C" void ParseVec3_14042C710(void* vm, void* arg, Vec3* out);
extern "C" void ParseVec2_14042C5D0(void* vm, Vec3* out);
extern "C" void SetAbsOrigin_140D018F0(u8* self, const Vec3* origin);
extern "C" void SetAbsAngles_140D02300(u8* self, const Vec3* angles);
extern "C" void SetLocalOrigin_140D01340(u8* self, const Vec3* origin);
extern "C" bool GetEntityFromVM_1410586E0(u8* vm, u8** outEnt);
extern "C" s32 AddEntLinkA_140C60B70(u8* self, u8* a2, u8* a3, s32 entIdx);
extern "C" s32 AddEntLinkB_140C60E80(u8* self, u8* a2, u8* a3, s32 entIdx);
extern "C" s32 PushVMInt_141055B50(u8* vm, u8* val);
extern "C" float ComputeScore_140CB1730(u8* self, u8* a, u8* b, bool flag);
extern "C" s32 RestoreBase_140CF99B0(u8* self);
extern "C" void OnRestoreCallback_140B4F170(u8* self);
extern "C" void UTIL_Remove_140E37010(u8* networkable);
extern "C" void SetEFlags_140B59DB0(u8* self, u32 bits);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void ThinkFallback_140C32590(u8* self);
extern "C" void WriteUBitLong_1401F9620(u8* buf, u32 val, s32 numBits);
extern "C" void PhysSetFlags_140B72A90(u8* phys, u32 flags);
extern "C" void PhysFlagsChanged_140B5E900(u8* self, s32 a2);
extern "C" s32 PusherCheck_140DD8960(u8* owner, u8* ent);
extern "C" void SetMoveType_140CFA4A0(u8* self, s32 moveType, s32 moveCollide);
extern "C" void SetSolidType_140B72690(u8* phys, s32 solid);
extern "C" bool TraceFilterHelper_140C412D0(u8* target, u8* p1, u8* p2, s32 contentsMask, s32 p5);
extern "C" void ClearThink_140CC8F20(u8* self);
extern "C" void PostThinkCancel_140CC8FC0(u8* self);
extern "C" s32 VMDispatch_140E45D90(u8* vm, s32 a2, s32 a3);
extern "C" bool IsExcludedEntity_140EFD860(u8* ent);
extern "C" void DroneStop_140D2A440(u8* comp);
extern "C" void DroneCleanup_140E868F0(u8* self);
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* crc, const void* buf, s32 len);
extern "C" void ScriptMoverCheckA_140C22B90(u8* self);
extern "C" void ScriptMoverCheckB_140C22C50(u8* self);
extern "C" s32 Atoi_1411ADD80(const char* str);
extern "C" float GetNextThinkDelay_140B875C0(u8* comp, float curTime);
extern "C" s32 InitRangeState_140CA1A40(u8* self, s32* outState);
extern "C" s32 GetTargetIndex_140CCEBD0(u8* self);
extern "C" void TriggerAtTarget_140CCED40(u8* self, s32 idx, float delay, float extra);
extern "C" bool ShouldSkipNPC_140D71BA0(u8* self);
extern "C" void OnHelicopterEvent_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void PlayerVehicleBase_140CC5200(u8* self);
extern "C" void RegisterVehiclePtr_140E5BD80(u8* self, u8** pSelf);
extern "C" const char* GetEntityClassname_140B61E30(u8* self);
extern "C" void PlayerAction_140DDCF50(u8* self);
extern "C" void UpdateBitField_1401F9C10(u8* field, u32 val, u32 mask);
extern "C" void SinCos_1403184D0(float rad, float* outSin, float* outCos);
extern "C" void DropshipCheck_140D2E0F0(u8* self);
extern "C" void Helper_140E389F0(u8* self, u8* ent);
extern "C" void Helper_140E04DC0(u8* a1, u8* a2, u8* a3, u8* self);

FORCEINLINE u8* GetHandleEntity(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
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

} // namespace AgS2DBatch1

// --- Clone clusters ---

// @decomp va=0x140c0fc20 symbol=SurvivalProp_GetWeaponName_140C0FC20 status=cleaned name=sub_140c0fc20 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* SurvivalProp_GetWeaponName_140C0FC20(u8* self)
{
    s32 idx = *reinterpret_cast<s32*>(self + 0x11fc);
    if (idx == 0xff)
    {
        AgS2DBatch1::Warning_1408DDB70(
            "Tried to get weapon name for survival prop with invalid weapon name index %d. "
            "Did you try and get a weapon name for a non-weapon survival prop?",
            idx);
        return AgS2DBatch1::g_EmptyStr_141324120;
    }
    if (idx == 0xffff)
        return AgS2DBatch1::g_EmptyStr_141324120;
    u8* reg = AgS2DBatch1::g_pWeaponNameRegistry_14D4EC3A0;
    return (*reinterpret_cast<const char* (**)(u8*, s32)>(*reinterpret_cast<u8**>(reg) + 0x50))(reg, idx);
}

// @decomp va=0x140ce0620 symbol=Filter_ActivePlayer_140CE0620 status=cleaned name=sub_140ce0620 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_ActivePlayer_140CE0620(u8* self, u8* obj, u8* result)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x188))(obj);
    if (ent && (*reinterpret_cast<u8*>(ent + 0xda0) == 0 ||
                (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent)))
        return result;
    return nullptr;
}

// @decomp va=0x140ddd0a0 symbol=AssertIsPlayerAndAct_140DDD0A0 status=cleaned name=sub_140ddd0a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AssertIsPlayerAndAct_140DDD0A0(u8* ent)
{
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
    {
        AgS2DBatch1::PlayerAction_140DDCF50(ent);
        return;
    }
    const char* name = AgS2DBatch1::GetEntityClassname_140B61E30(ent);
    AgS2DBatch1::Warning_1408DDB70("Given entity %s is not a player", name);
}

// @decomp va=0x140cc51b0 symbol=Entity_RestoreAndNotify_140CC51B0 status=cleaned name=shared_vfunc_cc51b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_RestoreAndNotify_140CC51B0(u8* self)
{
    s32 res = AgS2DBatch1::RestoreBase_140CF99B0(self);
    u8* mgr = AgS2DBatch1::g_pSaveRestoreBlockMgr_14D4EC360;
    s32 idx = *reinterpret_cast<s16*>(self + 0xde);
    if ((*reinterpret_cast<void* (**)(u8*, s32)>(*reinterpret_cast<u8**>(mgr) + 8))(mgr, idx))
        AgS2DBatch1::OnRestoreCallback_140B4F170(self);
    return res;
}

// @decomp va=0x140c37a90 symbol=Projectile_SetOwner_140C37A90 status=cleaned name=sub_140c37a90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Projectile_SetOwner_140C37A90(u8* self, u8* owner)
{
    *reinterpret_cast<u32*>(self + 0x30) = owner ? *reinterpret_cast<u32*>(owner + 8) : 0xffffffffu;
    if (owner)
    {
        u8* sub = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(owner) + 0x250))(owner);
        if (sub)
            *reinterpret_cast<u16*>(self + 0x34) = *reinterpret_cast<u16*>(sub + 0x2948);
    }
}

// @decomp va=0x140c38c30 symbol=GetDamageDef_140C38C30 status=cleaned name=sub_140c38c30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetDamageDef_140C38C30(s32 id)
{
    if (id >= 1 && id < AgS2DBatch1::g_DamageDefs_165C4D0E0.m_nCount)
        return AgS2DBatch1::g_DamageDefs_165C4D0E0.m_pData + static_cast<s64>(id) * sizeof(AgS2DBatch1::DamageDefEntry);
    AgS2DBatch1::Warning_1408DDB70("Invalid damage def id %d", id);
    return AgS2DBatch1::g_DamageDefs_165C4D0E0.m_pData;
}

// @decomp va=0x140cc4980 symbol=GetTargetFloat_140CC4980 status=cleaned name=sub_140cc4980 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetTargetFloat_140CC4980(u8* self, u8* obj, void* unused, float* outVal)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x188))(obj);
    if (*reinterpret_cast<u8*>(ent + 0xda1) != 0)
        *outVal = 1.0f;
    else
        *outVal = *reinterpret_cast<float*>(ent + 0xff4);
}

// @decomp va=0x140d7bcd0 symbol=CBoneFollower_SyncTransform_140D7BCD0 status=cleaned name=CBoneFollower::vfunc_176 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBoneFollower_SyncTransform_140D7BCD0(u8* self, u8* src)
{
    AgS2DBatch1::Vec3 origin;
    AgS2DBatch1::Vec3 angles;
    (*reinterpret_cast<void (**)(u8*, AgS2DBatch1::Vec3*, AgS2DBatch1::Vec3*)>(*reinterpret_cast<u8**>(src) + 0x130))(
        src, &origin, &angles);
    AgS2DBatch1::SetLocalOrigin_140D01340(self, &origin);
    AgS2DBatch1::SetAbsOrigin_140D018F0(self, &angles);
}

// @decomp va=0x140cfc7d0 symbol=Entity_SetVariantIfNonPlayer_140CFC7D0 status=cleaned name=sub_140cfc7d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetVariantIfNonPlayer_140CFC7D0(u8* self, u8* variant)
{
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x2e8))(self))
    {
        s32 val = (*reinterpret_cast<s32*>(variant + 0x24) == 5) ? *reinterpret_cast<s32*>(variant + 0x10) : 0;
        (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(self) + 0x3d8))(self, val);
    }
}

// @decomp va=0x140d8bb70 symbol=Entity_ClearPhysFlag1000_140D8BB70 status=cleaned name=sub_140d8bb70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ClearPhysFlag1000_140D8BB70(u8* self)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (!phys)
        return;
    u16 flags = (*reinterpret_cast<u16 (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0xb0))(phys);
    flags &= 0xefffu;
    (*reinterpret_cast<void (**)(u8*, u16)>(*reinterpret_cast<u8**>(phys) + 0xa8))(phys, flags);
}

// @decomp va=0x140cc90d0 symbol=Entity_CancelThinkAndCleanup_140CC90D0 status=cleaned name=shared_vfunc_cc90d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_CancelThinkAndCleanup_140CC90D0(u8* self)
{
    if (*reinterpret_cast<void**>(self + 0x38) == reinterpret_cast<void*>(&AgS2DBatch1::ClearThink_140CC8F20))
    {
        *reinterpret_cast<void**>(self + 0x38) = nullptr;
        AgS2DBatch1::SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
    AgS2DBatch1::PostThinkCancel_140CC8FC0(self);
}

// @decomp va=0x140d104e0 symbol=IntrusiveList_PushFront_140D104E0 status=cleaned name=sub_140d104e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IntrusiveList_PushFront_140D104E0(AgS2DBatch1::IntrusiveNode** head, AgS2DBatch1::IntrusiveNode* node)
{
    if (node->next || node->prev || *head == node)
        return false;
    if (*head)
        (*head)->prev = node;
    node->next = *head;
    *head = node;
    return true;
}

// @decomp va=0x140e5e140 symbol=Script_VMCall2_140E5E140 status=cleaned name=sub_140e5e140 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_VMCall2_140E5E140(u8* vm)
{
    s32 res = AgS2DBatch1::VMDispatch_140E45D90(vm, 0, 2);
    u8* state = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(state + 0x4438) != 0)
    {
        AgS2DBatch1::PushVMInt_141055B50(*reinterpret_cast<u8**>(state + 0x4428), vm);
        return -1;
    }
    return res;
}

// @decomp va=0x140d2aae0 symbol=Entity_CheckFilterOrExcluded_140D2AAE0 status=cleaned name=shared_vfunc_d2aae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_CheckFilterOrExcluded_140D2AAE0(u8* self, u8* a2, u8* ent)
{
    u8* filter = *reinterpret_cast<u8**>(self + 0x5a08);
    if (filter)
        return (*reinterpret_cast<bool (**)(u8*, u8*, u8*)>(*reinterpret_cast<u8**>(filter) + 0x18))(filter, a2, ent);
    if (ent && AgS2DBatch1::IsExcludedEntity_140EFD860(ent))
        return false;
    return true;
}

// @decomp va=0x140d6f5a0 symbol=CNPC_Drone_UpdateOnRemove_140D6F5A0 status=cleaned name=CNPC_Drone::vfunc_66 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Drone_UpdateOnRemove_140D6F5A0(u8* self)
{
    AgS2DBatch1::DroneStop_140D2A440(self + 0x66a4);
    AgS2DBatch1::DroneCleanup_140E868F0(self);
    if ((*reinterpret_cast<u8*>(self + 0x230) & 1) == 0)
        AgS2DBatch1::UTIL_Remove_140E37010(self + 0x40);
}

// @decomp va=0x140e492c0 symbol=ExecServerCommand_140E492C0 status=cleaned name=sub_140e492c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ExecServerCommand_140E492C0(const char* cmd)
{
    u8* engine = AgS2DBatch1::g_pEngineServer_14D4EC388;
    if (!(*reinterpret_cast<bool (**)(u8*, const char*)>(*reinterpret_cast<u8**>(engine) + 0xc0))(engine, cmd))
        AgS2DBatch1::Warning_1408DDB70("Unable to execute server command '%s'. See console for more info.", cmd);
}

// @decomp va=0x140d666f0 symbol=Entity_DeactivatePhys_140D666F0 status=cleaned name=sub_140d666f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_DeactivatePhys_140D666F0(u8* self)
{
    if (*reinterpret_cast<u8*>(self + 0x11f0) != 0)
    {
        *reinterpret_cast<u8*>(self + 0x11f0) = 0;
        u8* phys = self + 0x328;
        AgS2DBatch1::PhysSetFlags_140B72A90(phys, *reinterpret_cast<u32*>(phys + 0x28) | 8u);
        *reinterpret_cast<u64*>(self + 0x38) = 0;
    }
}

// @decomp va=0x140cc49d0 symbol=GetTargetInt_140CC49D0 status=cleaned name=sub_140cc49d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetTargetInt_140CC49D0(u8* self, u8* obj, void* unused, s32* outVal)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x180))(obj);
    if (*reinterpret_cast<u8*>(ent + 0xda1) != 0)
        *outVal = 0;
    else
        *outVal = *reinterpret_cast<s32*>(ent + 0xda4);
}

// @decomp va=0x140ca1250 symbol=Entity_PushCooldown_140CA1250 status=cleaned name=sub_140ca1250 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_PushCooldown_140CA1250(u8* self, float delay)
{
    if (*reinterpret_cast<s32*>(self + 0x444) != 0)
    {
        float curTime = AgS2DBatch1::gpGlobals_14D4EC368->m_flCurTime;
        if (*reinterpret_cast<float*>(self + 0x43c) + 5.0f > curTime)
            *reinterpret_cast<float*>(self + 0x43c) = curTime + delay;
    }
}
