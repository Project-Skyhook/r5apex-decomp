// Server game DLL/ents queries, save/restore ops, think/link list, and console helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2DBatch2
{
struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct DLinkNode
{
    u8 pad00[0x28];
    DLinkNode* next;    // +0x28
    DLinkNode* prev;    // +0x30
};

struct ThinkEntry
{
    u8 pad00[0x28];
    ThinkEntry* parent; // +0x28
};

struct SlotItem
{
    u8 pad00[0x30];
    s32 handle;         // +0x30
    u8 active;          // +0x34
    u8 pad35[3];
};
static_assert(sizeof(SlotItem) == 0x38, "SlotItem stride");

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u8* g_pServerFlags_14D4ECEF8;
extern "C" u8* g_pPrecacheSystem_14D40B2F8;
extern "C" u8 g_PrecacheTarget_142388608[];
extern "C" bool g_bForceAllow_14D4EBF4D;
extern "C" u8** g_ppClientSlots_165C56460;
extern "C" s32 g_nClientSlots_165C56478;
extern "C" SlotItem g_SlotItems_165C4EC30[];
extern "C" char g_IndentBuf_16A315C50[];
extern "C" s32 g_nMaxCmdArg_1417255D8;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* crc, const void* buf, s32 len);
extern "C" void ScriptMoverCheckA_140C22B90(u8* self);
extern "C" void ScriptMoverCheckB_140C22C50(u8* self);
extern "C" s32 Atoi_1411ADD80(const char* str);
extern "C" float GetNextThinkDelay_140B875C0(u8* comp, float curTime);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" s32 InitRangeState_140CA1A40(u8* self, s32* outState);
extern "C" s32 GetTargetIndex_140CCEBD0(u8* self);
extern "C" void TriggerAtTarget_140CCED40(u8* self, s32 idx, float delay, float extra);
extern "C" bool ShouldSkipNPC_140D71BA0(u8* self);
extern "C" void SinCos_1403184D0(float rad, float* outSin, float* outCos);
extern "C" bool IsExcludedEntity_140EFD860(u8* ent);
extern "C" void PlayerVehicleBase_140CC5200(u8* self);
extern "C" void RegisterVehiclePtr_140E5BD80(u8* self, u8** pSelf);
extern "C" void DropshipCheck_140D2E0F0(u8* self);
extern "C" void Helper_140E389F0(u8* self, u8* ent);
extern "C" void Helper_140E04DC0(u8* a1, u8* a2, u8* a3, u8* self);

} // namespace AgS2DBatch2

// @decomp va=0x140d03d60 symbol=Entity_SetHandleAndSerial_140D03D60 status=cleaned name=shared_vfunc_d03d60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetHandleAndSerial_140D03D60(u8* self, const u32* pHandle)
{
    u32 h = *pHandle;
    *reinterpret_cast<u32*>(self + 8) = h;
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = AgS2DBatch2::gpGlobals_14D4EC368->m_pEdicts;
        *reinterpret_cast<u16*>(edicts + 0x10040 + static_cast<s64>(edict) * 2) = static_cast<u16>((h >> 16) & 0x3ff);
    }
}

// @decomp va=0x140d31700 symbol=Engine_QuitIfDedicated_140D31700 status=cleaned name=sub_140d31700 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Engine_QuitIfDedicated_140D31700()
{
    u8* engine = AgS2DBatch2::g_pEngineServer_14D4EC388;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(engine) + 0x18))(engine))
    {
        engine = AgS2DBatch2::g_pEngineServer_14D4EC388;
        (*reinterpret_cast<void (**)(u8*, const char*)>(*reinterpret_cast<u8**>(engine) + 0xb8))(engine, "quit\n");
    }
}

// @decomp va=0x140d57290 symbol=CServerGameDLL_GetClientFloat_140D57290 status=cleaned name=CServerGameDLL::vfunc_43 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_GetClientFloat_140D57290(u8* self, s32 idx, float* outVal)
{
    if (idx >= 0 && idx < AgS2DBatch2::g_nClientSlots_165C56478)
    {
        u8* client = AgS2DBatch2::g_ppClientSlots_165C56460[idx];
        if (client)
        {
            *outVal = *reinterpret_cast<float*>(client + 0xc88);
            return;
        }
    }
    *outVal = 0.0f;
}

// @decomp va=0x140c22d10 symbol=ScriptMover_ValidateAndRun_140C22D10 status=cleaned name=sub_140c22d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_ValidateAndRun_140C22D10(u8* self)
{
    if (*reinterpret_cast<u8*>(self + 0x15cc) != 0)
    {
        AgS2DBatch2::Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }
    AgS2DBatch2::ScriptMoverCheckA_140C22B90(self);
    AgS2DBatch2::ScriptMoverCheckB_140C22C50(self);
}

// @decomp va=0x140cbf620 symbol=Filter_NonFlagged_140CBF620 status=cleaned name=sub_140cbf620 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_NonFlagged_140CBF620(u8* self, u8* obj, u8* result)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x188))(obj);
    if (ent && *reinterpret_cast<u8*>(ent + 0xda1) == 0)
        return result;
    return nullptr;
}

// @decomp va=0x140cdb850 symbol=NPC_SetPriorityOverride_140CDB850 status=cleaned name=sub_140cdb850 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NPC_SetPriorityOverride_140CDB850(u8* self, s32 priority)
{
    if (priority <= 0)
    {
        AgS2DBatch2::Warning_1408DDB70(
            "Priority(%d) must be greater than %d. Use ClearNPCPriorityOverride() to stop overriding AI priority",
            priority, 0);
        return;
    }
    if (priority >= 1000)
    {
        AgS2DBatch2::Warning_1408DDB70("Priority(%d) must be less than %d", priority, 1000);
        return;
    }
    *reinterpret_cast<s32*>(self + 0x167c) = priority;
}

// @decomp va=0x140d00430 symbol=ConCommand_SetMinVal_140D00430 status=cleaned name=sub_140d00430 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ConCommand_SetMinVal_140D00430(u8* cmd)
{
    const char* arg = (*reinterpret_cast<s32*>(cmd + 4) <= 1)
        ? AgS2DBatch2::g_EmptyStr_141324120
        : *reinterpret_cast<const char**>(cmd + 0x418);
    s32 val = AgS2DBatch2::Atoi_1411ADD80(arg);
    if (val <= 0)
        val = 1;
    AgS2DBatch2::g_nMaxCmdArg_1417255D8 = val;
}

// @decomp va=0x140d0ace0 symbol=Entity_SetPhysVelocityPair_140D0ACE0 status=cleaned name=sub_140d0ace0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetPhysVelocityPair_140D0ACE0(u8* self, float a, float b)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (phys)
        (*reinterpret_cast<void (**)(u8*, float*, float*)>(*reinterpret_cast<u8**>(phys) + 0xe8))(phys, &a, &b);
}

// @decomp va=0x140d35130 symbol=Entity_ScheduleComponentThink_140D35130 status=cleaned name=sub_140d35130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ScheduleComponentThink_140D35130(u8* self)
{
    AgS2DBatch2::SetNextThink_140B5CEC0(
        self,
        AgS2DBatch2::GetNextThinkDelay_140B875C0(
            self + 0xb10, AgS2DBatch2::gpGlobals_14D4EC368->m_flCurTime),
        nullptr);
}

// @decomp va=0x140ca7740 symbol=SlotHandle_Release_140CA7740 status=cleaned name=sub_140ca7740 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SlotHandle_Release_140CA7740(u8* self)
{
    s32 idx = *reinterpret_cast<s32*>(self + 0x10);
    if (idx != -1)
    {
        AgS2DBatch2::g_SlotItems_165C4EC30[idx].active = 0;
        AgS2DBatch2::g_SlotItems_165C4EC30[*reinterpret_cast<s32*>(self + 0x10)].handle = -1;
        *reinterpret_cast<s32*>(self + 0x10) = -1;
    }
}

// @decomp va=0x140cced00 symbol=Entity_TriggerIfValidTarget_140CCED00 status=cleaned name=sub_140cced00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TriggerIfValidTarget_140CCED00(u8* self)
{
    s32 idx = AgS2DBatch2::GetTargetIndex_140CCEBD0(self);
    if (idx != -1)
        AgS2DBatch2::TriggerAtTarget_140CCED40(self, idx, 0.2f, 0.0f);
}

// @decomp va=0x140d57220 symbol=CServerGameDLL_QueryClient_140D57220 status=cleaned name=CServerGameDLL::vfunc_45 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_QueryClient_140D57220(u8* self, s32 idx)
{
    if (idx >= AgS2DBatch2::g_nClientSlots_165C56478)
        return 0;
    u8* client = (idx >= 0) ? AgS2DBatch2::g_ppClientSlots_165C56460[idx] : nullptr;
    return (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(client) + 0x8e8))(client);
}

// @decomp va=0x140c96560 symbol=DLinkNode_SetNext_140C96560 status=cleaned name=sub_140c96560 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DLinkNode_SetNext_140C96560(AgS2DBatch2::DLinkNode* self, AgS2DBatch2::DLinkNode* next)
{
    if (self->next)
        self->next->prev = nullptr;
    self->next = next;
    if (next)
    {
        if (next->prev)
            next->prev->next = nullptr;
        self->next->prev = self;
    }
}

// @decomp va=0x140cbf5c0 symbol=CIKSaveRestoreOps_Restore_140CBF5C0 status=cleaned name=CIKSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CIKSaveRestoreOps_Restore_140CBF5C0(u8* self, u8** pDest, u8* restore)
{
    u8* dest = *pDest;
    u8 dummy;
    (*reinterpret_cast<void (**)(u8*, u8*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x80))(restore, &dummy, 1, 0);
    *reinterpret_cast<u64*>(dest) = 0;
}

// @decomp va=0x140d711f0 symbol=NPC_GetSpecialFlag_140D711F0 status=cleaned name=sub_140d711f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 NPC_GetSpecialFlag_140D711F0(u8* self)
{
    bool ok = AgS2DBatch2::ShouldSkipNPC_140D71BA0(self);
    if (*reinterpret_cast<u8*>(self + 0x499) == 0 && ok)
        return 0x72;
    return 0;
}

// @decomp va=0x140d571f0 symbol=CServerGameDLL_GetClientInt_140D571F0 status=cleaned name=CServerGameDLL::vfunc_46 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetClientInt_140D571F0(u8* self, s32 idx)
{
    if (idx >= AgS2DBatch2::g_nClientSlots_165C56478)
        return 0;
    u8* client = (idx >= 0) ? AgS2DBatch2::g_ppClientSlots_165C56460[idx] : nullptr;
    return *reinterpret_cast<s32*>(client + 0xc64);
}

// @decomp va=0x140dd3e20 symbol=CPhysicsPlayerCallback_ShouldCollide_140DD3E20 status=cleaned name=CPhysicsPlayerCallback::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPhysicsPlayerCallback_ShouldCollide_140DD3E20(u8* self, u8* obj)
{
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(obj) + 0x70))(obj);
    if (ent && *reinterpret_cast<u8*>(ent + 0x62f8) != 0)
        return 0;
    return 1;
}

// @decomp va=0x140cbcb80 symbol=GetRootThinkEntry_140CBCB80 status=cleaned name=sub_140cbcb80 subsys=server_and_world
extern "C" DECOMP_NOINLINE AgS2DBatch2::ThinkEntry* GetRootThinkEntry_140CBCB80(AgS2DBatch2::ThinkEntry** pEntry)
{
    AgS2DBatch2::ThinkEntry* cur = *pEntry;
    if (!cur)
        return nullptr;
    while (cur->parent)
        cur = cur->parent;
    return cur;
}

// @decomp va=0x140d2aa50 symbol=Filter_NotExcluded_140D2AA50 status=cleaned name=shared_vfunc_d2aa50 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Filter_NotExcluded_140D2AA50(u8* self, u8* a2, u8* ent)
{
    if (ent && AgS2DBatch2::IsExcludedEntity_140EFD860(ent))
        return false;
    return true;
}

// @decomp va=0x140cbf5f0 symbol=Filter_CheckFlagOrGlobal_140CBF5F0 status=cleaned name=sub_140cbf5f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Filter_CheckFlagOrGlobal_140CBF5F0(u8* self, u8* ent, u8* result)
{
    if ((*reinterpret_cast<u8*>(ent + 0xdc0) != 0 && *reinterpret_cast<u8*>(ent + 0xda1) == 0) ||
        AgS2DBatch2::g_bForceAllow_14D4EBF4D)
        return result;
    return nullptr;
}

// @decomp va=0x140d26730 symbol=CVarBitVecSaveRestoreOps_IsEmpty_140D26730 status=cleaned name=CVarBitVecSaveRestoreOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CVarBitVecSaveRestoreOps_IsEmpty_140D26730(u8* self, u32** pBits)
{
    u32* bits = *pBits;
    bits[0] &= 0xffu;
    for (s32 i = 0; i >= 0; --i)
    {
        if (bits[i] != 0)
            return false;
    }
    return true;
}

// @decomp va=0x140c97d60 symbol=CAI_SaveRestoreBlockHandler_ReadByte_140C97D60 status=cleaned name=CAI_SaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAI_SaveRestoreBlockHandler_ReadByte_140C97D60(u8* self, u8* restore)
{
    u8 dummy;
    (*reinterpret_cast<void (**)(u8*, u8*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x60))(restore, &dummy, 1, 0);
}

// @decomp va=0x140c0c390 symbol=CPrecacheRegister_Invoke_140C0C390 status=cleaned name=CPrecacheRegister::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPrecacheRegister_Invoke_140C0C390(u8* self)
{
    u8* sys = AgS2DBatch2::g_pPrecacheSystem_14D40B2F8;
    (*reinterpret_cast<void (**)(u8*, void*, s32, s32)>(*reinterpret_cast<u8**>(sys) + 0x40))(
        sys, AgS2DBatch2::g_PrecacheTarget_142388608, 1, 0);
}

// @decomp va=0x140cb6950 symbol=PatchMaskBits_140CB6950 status=cleaned name=sub_140cb6950 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PatchMaskBits_140CB6950(u8* self, u8* dst, u8* unused, const u8* patch)
{
    *reinterpret_cast<u16*>(dst + 0x1c) &= ~*reinterpret_cast<const u16*>(patch + 8);
    *reinterpret_cast<u16*>(dst + 0x1c) |= *reinterpret_cast<const u16*>(patch + 10);
    return true;
}

// @decomp va=0x140d87450 symbol=CFunctor3_Invoke_140D87450 status=cleaned name=CFunctor3::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CFunctor3_Invoke_140D87450(u8* self)
{
    using Fn = void (*)(u8*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self + 0x20);
    fn(*reinterpret_cast<u8**>(self + 0x28), self + 0x30, self + 0x3c);
}
