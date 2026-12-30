// Shared weapon, projectile, NPC, and combat Squirrel entity script bindings.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct SQObject_WSS
{
    u32 m_nType;                // +0x00
    u32 m_nPad04;               // +0x04
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        u8* m_pStringObj;
        void* m_pPtr;
        u64 m_uRaw;
    };                          // +0x08
};

struct SQSharedState_WSS
{
    u8 pad_00[0x4428];
    void* m_pErrorContext;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_nErrorFlag;           // +0x4438
};

struct HSquirrelVM_WSS
{
    u8 pad_00[0x58];
    u8* m_pStackBase;           // +0x58
    SQSharedState_WSS* m_pSharedState; // +0x60
};

struct CGlobalVars_WSS
{
    u8 pad_00[0x28];
    f32 m_flCurTime;            // +0x28
};

#define VTABLE_PAD_16_WSS(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IClientNpcCheck_WSS
{
    VTABLE_PAD_16_WSS(c0_) VTABLE_PAD_16_WSS(c1_) VTABLE_PAD_16_WSS(c2_) VTABLE_PAD_16_WSS(c3_)
    VTABLE_PAD_16_WSS(c4_) VTABLE_PAD_16_WSS(c5_) VTABLE_PAD_16_WSS(c6_) VTABLE_PAD_16_WSS(c7_)
    VTABLE_PAD_16_WSS(c8_) VTABLE_PAD_16_WSS(c9_) VTABLE_PAD_16_WSS(ca_)
    virtual void cb_0() = 0; virtual void cb_1() = 0; virtual void cb_2() = 0;
    virtual u8 IsNPC() = 0;     // +0x598 (slot 179)
};

struct IClientParentCheck_WSS
{
    VTABLE_PAD_16_WSS(p0_) VTABLE_PAD_16_WSS(p1_) VTABLE_PAD_16_WSS(p2_) VTABLE_PAD_16_WSS(p3_)
    VTABLE_PAD_16_WSS(p4_) VTABLE_PAD_16_WSS(p5_) VTABLE_PAD_16_WSS(p6_) VTABLE_PAD_16_WSS(p7_)
    VTABLE_PAD_16_WSS(p8_) VTABLE_PAD_16_WSS(p9_)
    virtual void pa_0() = 0; virtual void pa_1() = 0; virtual void pa_2() = 0; virtual void pa_3() = 0;
    virtual void pa_4() = 0; virtual void pa_5() = 0; virtual void pa_6() = 0; virtual void pa_7() = 0;
    virtual void pa_8() = 0; virtual void pa_9() = 0;
    virtual void* GetTargetObj() = 0; // +0x550 (slot 170)
};

struct IServerNpcCheck_WSS
{
    VTABLE_PAD_16_WSS(s0_) VTABLE_PAD_16_WSS(s1_) VTABLE_PAD_16_WSS(s2_) VTABLE_PAD_16_WSS(s3_)
    virtual void s4_0() = 0; virtual void s4_1() = 0; virtual void s4_2() = 0; virtual void s4_3() = 0;
    virtual void s4_4() = 0; virtual void s4_5() = 0;
    virtual u8 IsNPC() = 0;     // +0x230 (slot 70)
};

struct IServerValidCheck_WSS
{
    VTABLE_PAD_16_WSS(v0_) VTABLE_PAD_16_WSS(v1_) VTABLE_PAD_16_WSS(v2_) VTABLE_PAD_16_WSS(v3_)
    VTABLE_PAD_16_WSS(v4_)
    virtual void v5_0() = 0; virtual void v5_1() = 0; virtual void v5_2() = 0; virtual void v5_3() = 0;
    virtual void v5_4() = 0; virtual void v5_5() = 0; virtual void v5_6() = 0; virtual void v5_7() = 0;
    virtual void v5_8() = 0; virtual void v5_9() = 0; virtual void v5_a() = 0; virtual void v5_b() = 0;
    virtual void v5_c() = 0;
    virtual u8 IsValidEnt() = 0; // +0x2e8 (slot 93)
};

extern "C" void* g_EntityClassDesc_WSS_1423A29D0;
extern "C" void* g_EntityClassDesc_WSS_141F30CF0;
extern "C" void* g_pHudMgr_WSS;
extern "C" void* g_pAssetsKV_WSS;
extern "C" CGlobalVars_WSS* g_pGlobals_WSS;

extern "C" void* SQ_GetTypedEntity_WSS(HSquirrelVM_WSS* v, SQObject_WSS* pObj, void* pDesc);
extern "C" void SQVM_PushEntObjNull_5a90b0(HSquirrelVM_WSS* v, void* pEnt);
extern "C" void SQVM_PushEntObjNullGS(HSquirrelVM_WSS* v, void* pEnt);
extern "C" void SQ_PushString_WSS(HSquirrelVM_WSS* v, const char* psz, s32 len);
extern "C" void SQ_PushAsset_WSS(HSquirrelVM_WSS* v, const char* psz, s32 len);

extern "C" s32 FindMeleeTargets_1408BA1E0(HSquirrelVM_WSS* v);
extern "C" s32 Global_VMCall_WSS_1409DBD20(HSquirrelVM_WSS* v);
extern "C" s32 FindMeleeTargets_140C4C730(HSquirrelVM_WSS* v);
extern "C" s32 Global_VMCall_WSS_140FA3EA0(HSquirrelVM_WSS* v);
extern "C" void Entity_DisableLeech_140FA1550(void* ent);
extern "C" void Entity_EnableLeech_140FA14E0(void* ent);
extern "C" void RemoveGrappleTarget_140FA0B80(void* ent);
extern "C" void AddGrappleTarget_140FA0AD0(void* ent);
extern "C" void Global_HudVecF_WSS(void* mgr, const Vector* v1, f32 f2);
extern "C" void* Global_FindKey_WSS(void* kv, const char* name, bool bCreate);
extern "C" const char* Global_GetKVStr_WSS(void* kv, const char* key, const char* defVal);
extern "C" void Global_EntAction_WSS();
extern "C" void* Ent_LookupPtr_WSS_1409D91D0(void* ent);
extern "C" void* Ent_LookupPtr_WSS_140FA0C70(void* ent);

static __forceinline f32 SQ_ReadFloat_WSS(u8* base, s32 offset)
{
    if (*(u32*)(base + offset) == 0x5000004u)
        return *(f32*)(base + offset + 8);
    return (f32)*(s32*)(base + offset + 8);
}

static __forceinline const char* SQ_ReadStr_WSS(u8* base, s32 offset)
{
    return (const char*)(*(u8**)(base + offset + 8) + 0x40);
}

static __forceinline s32 SQ_Finish_WSS(HSquirrelVM_WSS* v, s32 retVal)
{
    SQSharedState_WSS* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag == 0)
        return retVal;
    ScriptNative::PopPendingError(ss->m_pErrorContext, v);
    return -1;
}

// ============================================================================
// Global Squirrel VM & Typed-Entity Bindings
// ============================================================================

// @decomp va=0x140a1ad60 symbol=SQ_WeaponGlobal_vmcall_140a1ad60 status=cleaned name=SQ_WeaponGlobal_vmcall_140a1ad60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_vmcall_140a1ad60(HSquirrelVM_WSS* v)
{
    s32 ret = FindMeleeTargets_1408BA1E0(v);
    SQSharedState_WSS* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag != 0)
    {
        ScriptNative::PopPendingError(ss->m_pErrorContext, v);
        return -1;
    }
    return ret;
}

// @decomp va=0x140a1ada0 symbol=SQ_WeaponGlobal_vmcall_140a1ada0 status=cleaned name=SQ_WeaponGlobal_vmcall_140a1ada0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_vmcall_140a1ada0(HSquirrelVM_WSS* v)
{
    s32 ret = Global_VMCall_WSS_1409DBD20(v);
    SQSharedState_WSS* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag != 0)
    {
        ScriptNative::PopPendingError(ss->m_pErrorContext, v);
        return -1;
    }
    return ret;
}

// @decomp va=0x140fdfbc0 symbol=SQ_WeaponGlobal_vmcall_140fdfbc0 status=cleaned name=SQ_WeaponGlobal_vmcall_140fdfbc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_vmcall_140fdfbc0(HSquirrelVM_WSS* v)
{
    s32 ret = FindMeleeTargets_140C4C730(v);
    SQSharedState_WSS* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag != 0)
    {
        ScriptNative::PopPendingError(ss->m_pErrorContext, v);
        return -1;
    }
    return ret;
}

// @decomp va=0x140fdfc00 symbol=SQ_WeaponGlobal_vmcall_140fdfc00 status=cleaned name=SQ_WeaponGlobal_vmcall_140fdfc00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_vmcall_140fdfc00(HSquirrelVM_WSS* v)
{
    s32 ret = Global_VMCall_WSS_140FA3EA0(v);
    SQSharedState_WSS* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag != 0)
    {
        ScriptNative::PopPendingError(ss->m_pErrorContext, v);
        return -1;
    }
    return ret;
}

// @decomp va=0x140fe33f0 symbol=SQ_WeaponGlobal_tent0_140fe33f0 status=cleaned name=SQ_WeaponGlobal_tent0_140fe33f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_tent0_140fe33f0(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    void* ent = SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    Entity_DisableLeech_140FA1550(ent);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140fe3450 symbol=SQ_WeaponGlobal_tent0_140fe3450 status=cleaned name=SQ_WeaponGlobal_tent0_140fe3450 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_tent0_140fe3450(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    void* ent = SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    Entity_EnableLeech_140FA14E0(ent);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x1409c3e40 symbol=SQ_WeaponGlobal_hud_vec_f1_1409c3e40 status=cleaned name=SQ_WeaponGlobal_hud_vec_f1_1409c3e40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_hud_vec_f1_1409c3e40(HSquirrelVM_WSS* v)
{
    u8* base = v->m_pStackBase;
    f32 f2 = SQ_ReadFloat_WSS(base, 0x20);
    if (g_pHudMgr_WSS)
        Global_HudVecF_WSS(g_pHudMgr_WSS, (const Vector*)(base + 0x14), f2);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140a1d460 symbol=SQ_WeaponGlobal_is_leeched_cl_140a1d460 status=cleaned name=SQ_WeaponGlobal_is_leeched_cl_140a1d460 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_is_leeched_cl_140a1d460(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    IClientNpcCheck_WSS* ent = (IClientNpcCheck_WSS*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_141F30CF0);
    u32 bRes;
    if (!ent->IsNPC())
    {
        DevWarning_8ddb70("Only npc's can be leeched");
        bRes = 0;
    }
    else
    {
        bRes = (*(u32*)((u8*)ent + 0x1a0c) >> 2) & 1u;
    }
    ScriptNative::PushBool(v, bRes);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140fe34b0 symbol=SQ_WeaponGlobal_is_leeched_sv_140fe34b0 status=cleaned name=SQ_WeaponGlobal_is_leeched_sv_140fe34b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_is_leeched_sv_140fe34b0(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    IServerNpcCheck_WSS* ent = (IServerNpcCheck_WSS*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    u32 bRes;
    if (!ent->IsNPC())
    {
        DevWarning_8ddb70("Only npc's can be leeched");
        bRes = 0;
    }
    else
    {
        bRes = (*(u32*)((u8*)ent + 0x64a8) >> 2) & 1u;
    }
    ScriptNative::PushBool(v, bRes);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140a1d500 symbol=SQ_WeaponGlobal_get_target_cl_140a1d500 status=cleaned name=SQ_WeaponGlobal_get_target_cl_140a1d500 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_get_target_cl_140a1d500(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    IClientParentCheck_WSS* ent = (IClientParentCheck_WSS*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_141F30CF0);
    void* pRes;
    if (ent)
    {
        void* pSub = ent->GetTargetObj();
        if (pSub)
        {
            pRes = Ent_LookupPtr_WSS_1409D91D0(pSub);
            goto push_ent;
        }
    }
    DevWarning_8ddb70("GrappleAutoAim_FindTarget(): Given entity is not a player.\n");
    pRes = nullptr;
push_ent:
    SQVM_PushEntObjNull_5a90b0(v, pRes);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140fe3550 symbol=SQ_WeaponGlobal_get_target_sv_140fe3550 status=cleaned name=SQ_WeaponGlobal_get_target_sv_140fe3550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_get_target_sv_140fe3550(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    IServerValidCheck_WSS* ent = (IServerValidCheck_WSS*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    void* pRes;
    if (ent && ent->IsValidEnt())
    {
        pRes = Ent_LookupPtr_WSS_140FA0C70(ent);
    }
    else
    {
        DevWarning_8ddb70("GrappleAutoAim_FindTarget(): Given entity is not a player.\n");
        pRes = nullptr;
    }
    SQVM_PushEntObjNullGS(v, pRes);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140a1d5a0 symbol=SQ_WeaponGlobal_ent_flag11_cl_140a1d5a0 status=cleaned name=SQ_WeaponGlobal_ent_flag11_cl_140a1d5a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_ent_flag11_cl_140a1d5a0(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    u8* ent = (u8*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_141F30CF0);
    u32 bRes;
    if (!ent)
    {
        DevWarning_8ddb70("No entity given\n");
        bRes = 0;
    }
    else
    {
        bRes = (*(u32*)(ent + 0x58) >> 17) & 1u;
    }
    ScriptNative::PushBool(v, bRes);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140fe3600 symbol=SQ_WeaponGlobal_ent_flag11_sv_140fe3600 status=cleaned name=SQ_WeaponGlobal_ent_flag11_sv_140fe3600 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_ent_flag11_sv_140fe3600(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    u8* ent = (u8*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    u32 bRes;
    if (!ent)
    {
        DevWarning_8ddb70("No entity given\n");
        bRes = 0;
    }
    else
    {
        bRes = (*(u32*)(ent + 0x230) >> 17) & 1u;
    }
    ScriptNative::PushBool(v, bRes);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140fe3170 symbol=SQ_WeaponGlobal_ent_valid_action_140fe3170 status=cleaned name=SQ_WeaponGlobal_ent_valid_action_140fe3170 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_ent_valid_action_140fe3170(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    IServerValidCheck_WSS* ent = (IServerValidCheck_WSS*)SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    if (!ent)
    {
        DevWarning_8ddb70("Passed in player is null\n");
    }
    else if (!ent->IsValidEnt())
    {
        DevWarning_8ddb70("Passed in player is not actually a player\n");
    }
    else
    {
        Global_EntAction_WSS();
    }
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140a6ecc0 symbol=SQ_WeaponGlobal_get_asset_kv_140a6ecc0 status=cleaned name=SQ_WeaponGlobal_get_asset_kv_140a6ecc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponGlobal_get_asset_kv_140a6ecc0(HSquirrelVM_WSS* v)
{
    const char* keyName = SQ_ReadStr_WSS(v->m_pStackBase, 0x10);
    const char* pszVal;
    if (keyName && *keyName)
    {
        void* pSub = Global_FindKey_WSS(g_pAssetsKV_WSS, "assets", false);
        pszVal = pSub ? Global_GetKVStr_WSS(pSub, keyName, "") : "";
    }
    else
    {
        DevWarning_8ddb70("Invalid keyName param");
        pszVal = "";
    }
    SQ_PushAsset_WSS(v, pszVal, -1);
    return SQ_Finish_WSS(v, 1);
}

// ============================================================================
// Weapon Entity State Query Bindings
// ============================================================================

// @decomp va=0x140fe0720 symbol=SQ_WeaponEnt_is_active_140fe0720 status=cleaned name=SQ_WeaponEnt_is_active_140fe0720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_is_active_140fe0720(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u32 bVal;
    if (*((u8*)ent + 0xe6c) != 0)
        bVal = 1;
    else
        bVal = (*(s32*)((u8*)ent + 0xb1c) == 1);
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x141024270 symbol=SQ_WeaponEnt_get_settings_str_141024270 status=cleaned name=SQ_WeaponEnt_get_settings_str_141024270 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_get_settings_str_141024270(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* pSettings = *(u8**)((u8*)ent + 0x15a8);
    const char* psz = (const char*)(pSettings + 0x6f8 + *(u16*)(pSettings + 0x25a));
    SQ_PushString_WSS(v, psz, -1);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x1410252f0 symbol=SQ_WeaponEnt_get_inline_str_1410252f0 status=cleaned name=SQ_WeaponEnt_get_inline_str_1410252f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_get_inline_str_1410252f0(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    SQ_PushString_WSS(v, (const char*)((u8*)ent + 0x15b0), -1);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x141022690 symbol=SQ_WeaponEnt_has_burst_141022690 status=cleaned name=SQ_WeaponEnt_has_burst_141022690 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_has_burst_141022690(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* p = (u8*)ent;
    u32 bVal = (*(f32*)(p + 0x1d58) > 0.0f && p[0x1d67] != 0) ? 1u : 0u;
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x141022a80 symbol=SQ_WeaponEnt_is_reloading_141022a80 status=cleaned name=SQ_WeaponEnt_is_reloading_141022a80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_is_reloading_141022a80(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* p = (u8*)ent;
    u32 bVal = (*(s32*)(p + 0x1234) == 7 && *(f32*)(p + 0x1568) > g_pGlobals_WSS->m_flCurTime) ? 1u : 0u;
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x141024160 symbol=SQ_WeaponEnt_is_cooling_141024160 status=cleaned name=SQ_WeaponEnt_is_cooling_141024160 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_is_cooling_141024160(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    f32 flEnd = *(f32*)((u8*)ent + 0x154c);
    u32 bVal = (flEnd == -1.0f || flEnd > g_pGlobals_WSS->m_flCurTime) ? 1u : 0u;
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x141024ff0 symbol=SQ_WeaponEnt_can_zoom_141024ff0 status=cleaned name=SQ_WeaponEnt_can_zoom_141024ff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_can_zoom_141024ff0(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* p = (u8*)ent;
    u32 bVal = (p[0x1240] >= 1u && p[0x29e4] != 0) ? 1u : 0u;
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x1410269e0 symbol=SQ_WeaponEnt_is_full_zoom_1410269e0 status=cleaned name=SQ_WeaponEnt_is_full_zoom_1410269e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_is_full_zoom_1410269e0(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* p = (u8*)ent;
    u32 bVal = (p[0x1cce] != 0 && *(f32*)(p + 0x1544) == 1.0f) ? 1u : 0u;
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x1410270a0 symbol=SQ_WeaponEnt_has_charge_mode_1410270a0 status=cleaned name=SQ_WeaponEnt_has_charge_mode_1410270a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_has_charge_mode_1410270a0(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u32 bVal = (*(f32*)((u8*)ent + 0x1ca4) != 0.0f) ? 1u : 0u;
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x141027f00 symbol=SQ_WeaponEnt_is_sustained_discharge_141027f00 status=cleaned name=SQ_WeaponEnt_is_sustained_discharge_141027f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_is_sustained_discharge_141027f00(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* p = (u8*)ent;
    u32 bVal;
    if (p[0x1af7] != 0)
    {
        f32 flStart = *(f32*)(p + 0x11f4);
        if (flStart + *(f32*)(p + 0x180c) > g_pGlobals_WSS->m_flCurTime && flStart != 0.0f)
            bVal = 1;
        else
            bVal = 0;
    }
    else
    {
        bVal = 0;
    }
    ScriptNative::PushBool(v, bVal);
    return SQ_Finish_WSS(v, 1);
}

struct INetVarOwner_WSS
{
    virtual void NetworkStateChanged(void* pVar) = 0;
};

struct INameTable_WSS
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual const char* GetName(s32 idx) = 0; // +0x20
};

struct IActLookup_WSS
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual s32 FindActivity(const char* szName) = 0; // +0x10
};

struct CGlobalVarsFull_WSS
{
    u8 pad_00[0x10];
    f32 m_flCurTime10;          // +0x10
    u8 pad_14[0x14];
    f32 m_flCurTime28;          // +0x28
    u8 pad_2c[0x18];
    f32 m_flInterval;           // +0x44
};

struct CThinkEntry_WSS
{
    void* m_pFunc;              // +0x00
    u8 pad_08[0x10];
    s32 m_nNextTick;            // +0x18
    u32 pad_1c;
}; // sizeof == 0x20

extern "C" f32 g_flScriptGlobal_WSS;
extern "C" CGlobalVarsFull_WSS* g_pGlobalsFull_WSS;
extern "C" INameTable_WSS* g_pNameTable_WSS;
extern "C" IActLookup_WSS* g_pActLookup_WSS;
extern "C" Vector g_vecDefaultA_WSS;
extern "C" Vector g_vecDefaultB_WSS;
extern "C" const char g_szNoWeaponClass_WSS[];
extern "C" const char g_szNoChargeMode_WSS[];
extern "C" const char g_szInvalidIdx_WSS[];
extern "C" const char g_szNoClip_WSS[];
extern "C" const char g_szClipGtMax_WSS[];
extern "C" const char g_szCountNeg_WSS[];
extern "C" const char g_szNoCustomAct_WSS[];
extern "C" const char g_szLifetimeCtx_WSS[];
extern "C" void LifetimeThinkFunc_WSS();

extern "C" void Ent_ClearTimer_WSS(void* pSub);
extern "C" void Ent_SetMissileVectors_WSS(void* ent, const Vector* v1, const Vector* v2);
extern "C" void SQ_PushAsset_WSS(HSquirrelVM_WSS* v, const char* sz, s32 len);

struct SvEntInfo_WSS
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0c[0x24];
}; // stride 0x30

struct AssetHashEntry_WSS
{
    u64 m_nKey;      // +0x00
    u64 pad_08;      // +0x08
    u8* m_pValue;    // +0x10
    u64 pad_18;      // +0x18
}; // stride 0x20

struct AssetHashTable_WSS
{
    u8 pad_00[0x1000];
    AssetHashEntry_WSS m_Entries[0x40000];
};

extern "C" SvEntInfo_WSS g_SvEntList_WSS[];
extern "C" AssetHashTable_WSS g_AssetHashTable_WSS;

static __forceinline void* ResolveSvEHandle_WSS(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_SvEntList_WSS[(u16)h].m_SerialNumber == (h >> 16))
            return g_SvEntList_WSS[(u16)h].m_pEntity;
    }
    return nullptr;
}

static __forceinline s32 SQ_ReadInt_WSS(u8* base, s32 offset)
{
    if (*(u32*)(base + offset) == 0x5000002u)
        return *(s32*)(base + offset + 8);
    return (s32)*(f32*)(base + offset + 8);
}

// @decomp va=0x140fe3690 symbol=SQ_TypedEnt_void_140fe3690 status=cleaned name=sub_140fe3690 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_TypedEnt_void_140fe3690(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    void* ent = SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    RemoveGrappleTarget_140FA0B80(ent);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140fe36f0 symbol=SQ_TypedEnt_void_140fe36f0 status=cleaned name=sub_140fe36f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_TypedEnt_void_140fe36f0(HSquirrelVM_WSS* v)
{
    SQObject_WSS obj = *(SQObject_WSS*)(v->m_pStackBase + 0x10);
    void* ent = SQ_GetTypedEntity_WSS(v, &obj, &g_EntityClassDesc_WSS_1423A29D0);
    AddGrappleTarget_140FA0AD0(ent);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140fe0480 symbol=SQ_Ent_ResetTimer_140fe0480 status=cleaned name=sub_140fe0480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_ResetTimer_140fe0480(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* p = (u8*)ent;
    *(f32*)(p + 0x1140) = -1.0f;
    Ent_ClearTimer_WSS(p + 0xb10);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140fe1250 symbol=SQ_Ent_SetFloatPair_140fe1250 status=cleaned name=sub_140fe1250 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_SetFloatPair_140fe1250(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f2 = SQ_ReadFloat_WSS(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSS(base, 0x10);
    u8* p = (u8*)ent;
    *(f32*)(p + 0x24b4) = f1;
    *(f32*)(p + 0x24b8) = f2;
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x141037840 symbol=SQ_Ent_SetLightParams_141037840 status=cleaned name=sub_141037840 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_SetLightParams_141037840(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 bRaw = *(s32*)(base + 0x48);
    f32 f3 = SQ_ReadFloat_WSS(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSS(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSS(base, 0x10);
    u8* p = (u8*)ent;
    *(f32*)(p + 0xb18) = f1;
    *(f32*)(p + 0xb14) = f2;
    *(f32*)(p + 0xb1c) = f3;
    p[0xb20] = (bRaw != 0) ? 1 : 0;
    p[0xb21] = 0;
    p[0xb22] = 1;
    *(u32*)(p + 0xb24) = *(u32*)(base + 0x54);
    *(u32*)(p + 0xb28) = *(u32*)(base + 0x58);
    *(u32*)(p + 0xb2c) = *(u32*)(base + 0x5c);
    *(u32*)(p + 0xb30) = *(u32*)(base + 0x64);
    *(u32*)(p + 0xb34) = *(u32*)(base + 0x68);
    *(u32*)(p + 0xb38) = *(u32*)(base + 0x6c);
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x141037710 symbol=SQ_Ent_SetLightDefault_141037710 status=cleaned name=sub_141037710 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_SetLightDefault_141037710(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    s32 bRaw = *(s32*)(base + 0x48);
    f32 f3 = SQ_ReadFloat_WSS(base, 0x30);
    f32 f2 = SQ_ReadFloat_WSS(base, 0x20);
    f32 f1 = SQ_ReadFloat_WSS(base, 0x10);
    u8* p = (u8*)ent;
    *(f32*)(p + 0xb18) = f1;
    *(f32*)(p + 0xb14) = f2;
    *(f32*)(p + 0xb1c) = f3;
    p[0xb20] = (bRaw != 0) ? 1 : 0;
    p[0xb21] = 1;
    *(f32*)(p + 0xb24) = g_vecDefaultA_WSS.x;
    *(f32*)(p + 0xb28) = g_vecDefaultA_WSS.y;
    *(f32*)(p + 0xb2c) = g_vecDefaultA_WSS.z;
    *(f32*)(p + 0xb30) = g_vecDefaultB_WSS.x;
    *(f32*)(p + 0xb34) = g_vecDefaultB_WSS.y;
    *(f32*)(p + 0xb38) = g_vecDefaultB_WSS.z;
    return SQ_Finish_WSS(v, 0);
}

// @decomp va=0x140fe0ba0 symbol=SQ_Missile_SetParams_140fe0ba0 status=cleaned name=sub_140fe0ba0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Missile_SetParams_140fe0ba0(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u8* base = v->m_pStackBase;
    f32 f7 = SQ_ReadFloat_WSS(base, 0x90);
    f32 f6 = SQ_ReadFloat_WSS(base, 0x80);
    f32 f5 = SQ_ReadFloat_WSS(base, 0x70);
    f32 f4 = SQ_ReadFloat_WSS(base, 0x60);
    f32 f3 = SQ_ReadFloat_WSS(base, 0x50);
    f32 f2 = SQ_ReadFloat_WSS(base, 0x40);
    f32 f1 = SQ_ReadFloat_WSS(base, 0x30);
    u8* p = (u8*)ent;
    Ent_SetMissileVectors_WSS(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24));
    *(f32*)(p + 0x24f8) = f1;
    *(f32*)(p + 0x24fc) = f2;
    *(f32*)(p + 0x2500) = f3;
    *(f32*)(p + 0x2504) = f4;
    *(f32*)(p + 0x2508) = f5;
    *(f32*)(p + 0x250c) = f6;
    *(f32*)(p + 0x2510) = f7;
    return SQ_Finish_WSS(v, 0);
}

// =========================================================================
// Clean SQ_ReportError Bindings Batch (12 funcs, 1,769B)
// =========================================================================

// @decomp va=0x141037d90 symbol=SQ_Ent_GetAssetName_141037d90 status=cleaned name=sub_141037d90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetAssetName_141037d90(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    u64 key = *(u64*)((u8*)ent + 0xb48);
    u32 idx = (u32)key & 0x3ffffu;
    u8* val;
    for (;;)
    {
        u64 k = g_AssetHashTable_WSS.m_Entries[idx].m_nKey;
        if (k == key)
        {
            val = g_AssetHashTable_WSS.m_Entries[idx].m_pValue;
            break;
        }
        if (k == 0)
        {
            val = nullptr;
            break;
        }
        idx = (idx + 1u) & 0x3ffffu;
    }
    SQ_PushAsset_WSS(v, *(const char**)(val + 0x10), -1);
    return SQ_Finish_WSS(v, 1);
}

template <u32 VarOff>
static __forceinline s32 SQ_WeaponEnt_SetNetInt_Impl_WSS(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    s32 val = SQ_ReadInt_WSS(v->m_pStackBase, 0x10);
    u8* p = (u8*)ent;
    if (*(s32*)(p + VarOff) != val)
    {
        ((INetVarOwner_WSS*)(p + 0x1258))->NetworkStateChanged(p + VarOff);
        *(s32*)(p + VarOff) = val;
    }
    return SQ_Finish_WSS(v, 0);
}

template <u32 HandleOff>
static __forceinline s32 SQ_Ent_GetSvHandle_Impl_WSS(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    void* target = ResolveSvEHandle_WSS(*(u32*)((u8*)ent + HandleOff));
    SQVM_PushEntObjNullGS(v, target);
    return SQ_Finish_WSS(v, 1);
}

// @decomp va=0x140fe0f90 symbol=SQ_Ent_GetSvHandle24c8_140fe0f90 status=cleaned name=sub_140fe0f90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetSvHandle24c8_140fe0f90(HSquirrelVM_WSS* v) { return SQ_Ent_GetSvHandle_Impl_WSS<0x24c8>(v); }

// @decomp va=0x140fe16b0 symbol=SQ_Ent_GetSvHandleb28_140fe16b0 status=cleaned name=sub_140fe16b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetSvHandleb28_140fe16b0(HSquirrelVM_WSS* v) { return SQ_Ent_GetSvHandle_Impl_WSS<0xb28>(v); }

// @decomp va=0x140fe23d0 symbol=SQ_Ent_GetSvHandle1224_140fe23d0 status=cleaned name=sub_140fe23d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetSvHandle1224_140fe23d0(HSquirrelVM_WSS* v) { return SQ_Ent_GetSvHandle_Impl_WSS<0x1224>(v); }

// @decomp va=0x141021e50 symbol=SQ_Ent_GetSvHandle12d0_141021e50 status=cleaned name=sub_141021e50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetSvHandle12d0_141021e50(HSquirrelVM_WSS* v) { return SQ_Ent_GetSvHandle_Impl_WSS<0x12d0>(v); }

// @decomp va=0x141027380 symbol=SQ_Ent_GetSvHandle1588_141027380 status=cleaned name=sub_141027380 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetSvHandle1588_141027380(HSquirrelVM_WSS* v) { return SQ_Ent_GetSvHandle_Impl_WSS<0x1588>(v); }

// @decomp va=0x141037620 symbol=SQ_Ent_GetSvHandle_d00_141037620 status=cleaned name=sub_141037620 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetSvHandle_d00_141037620(HSquirrelVM_WSS* v) { return SQ_Ent_GetSvHandle_Impl_WSS<0xd00>(v); }


// ============================================================================
// Batch 3A: Additional Squirrel Weapon & Entity Script Bindings (13 funcs, 1,866B)
// ============================================================================

struct SQVM_S3
{
    u8 pad_00[0x58];
    u8* m_pStackBase; // +0x58
    u8* m_pShared;    // +0x60
};

struct IModelInfo_S3
{
    virtual void v0() = 0; virtual void v1() = 0;
    virtual s32 GetModelIndex(const char* name) = 0; // +0x10
    virtual void v3() = 0;
    virtual const char* GetModelName(s32 idx) = 0; // +0x20
};

struct INetProxy_S3
{
    virtual void NetworkStateChanged(void* pVar) = 0;
};

struct GlobalVars_S3
{
    u8 pad_00[0x28];
    f32 m_flCurTime; // +0x28
};

struct Vec3_S3
{
    f32 x, y, z;
};

extern "C" bool sq_getentity_S3(SQVM_S3* vm, u8** outEnt);
extern "C" void sq_pushstring_S3(SQVM_S3* vm, const char* str, s32 len);
extern "C" void sq_pushbool_S3(SQVM_S3* vm, u32 val);
extern "C" void sq_pushentity_Sv_S3(SQVM_S3* vm, void* ent);
extern "C" void sq_pushentity_Cl_S3(SQVM_S3* vm, void* ent);
extern "C" void* Weapon_CreateProj_Sv_101efa0_S3(u8* ent, Vec3_S3* a2, Vec3_S3* a3, Vec3_S3* a4, Vec3_S3* a5);
extern "C" void* Weapon_CreateProj_Cl_a41170_S3(u8* ent, const char* name, Vec3_S3* a3, Vec3_S3* a4, bool flag);
extern "C" void Ent_ExecCmd_Sv_1035f90_S3(u8* ent, const char* cmd);
extern "C" void Weapon_ActionA_101c950_S3(u8* ent);
extern "C" void Weapon_ActionB_10078b0_S3(u8* ent);
extern "C" void Ent_OnProp11Change_102b990_S3(u8* sub);
extern "C" s32 Ent_LookupSeq_cc7e60_S3(u8* ent, const char* name);
extern "C" void ScriptWarn_S3(const char* msg);
extern "C" void ScriptWarnFmt2_S3(const char* fmt, s32 a1, s32 a2);
extern "C" IModelInfo_S3* g_pModelInfo_Sv_S3;
extern "C" GlobalVars_S3* g_pGlobals_Sv_S3;
extern "C" f32 g_flScriptGlobalVal_S3;

// @decomp va=0x1410291b0 symbol=SQ_SetGlobalFloat_Sv_1410291b0 status=cleaned name=sub_1410291b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetGlobalFloat_Sv_1410291b0(SQVM_S3* vm)
{
    u8* st = vm->m_pStackBase;
    f32 val = (*(u32*)(st + 0x10) == 0x5000004u) ? *(f32*)(st + 0x18) : (f32)*(s32*)(st + 0x18);
    u8* shared = vm->m_pShared;
    g_flScriptGlobalVal_S3 = val;
    if (*(s32*)(shared + 0x4438) == 0)
        return 0;
    ScriptNative::PopPendingError(*(void**)(shared + 0x4428), vm);
    return -1;
}

// --- FAM[23]: Server WeaponX net-int setters (3 x 151B = 453B) ---
// ============================================================================
// Inline Squirrel Stack Push & Variant Script Binding Templates
// ============================================================================

struct SQRefCounted_WSP
{
    virtual void vf00() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_uiRef;                // +0x08
};

struct SQString_WSP
{
    u8   m_pad00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_WSP
{
    union
    {
        u64 m_qTypeAndPad;
        struct
        {
            u32 m_nType;        // +0x00
            u32 m_nPad;         // +0x04
        };
    };
    union
    {
        s64               m_nInteger;
        s32               m_nInt;
        f32               m_flFloat;
        SQString_WSP*     m_pString;
        SQRefCounted_WSP* m_pRefCounted;
    };                          // +0x08
};

struct ScriptVariant_WSP
{
    void* m_pValue;             // +0x00
    u32   m_nPad08;             // +0x08
    u8    m_nFlags;             // +0x0c (bit 0 = free, bit 1 = owned)
    u8    m_nPad0d;             // +0x0d
    u16   m_nType;              // +0x0e
};

struct SQSharedState_WSP
{
    u8    m_pad00[0x4050];
    u8    m_RefTable[0x3d8];    // +0x4050
    void* m_pErrorCtx;          // +0x4428
    u8    m_pad4430[0x08];
    s32   m_nErrorFlag;         // +0x4438
};

struct HSQUIRRELVM_WSP
{
    u8                 m_pad00[0x54];
    s32                m_nStackBase; // +0x54
    SQObject_WSP*      m_pStackBase; // +0x58
    SQSharedState_WSP* m_pShared;    // +0x60
    u8                 m_pad68[0x10];
    u32                m_nTop;       // +0x78
    u8                 m_pad7c[0x0c];
    SQObject_WSP*      m_pStack;     // +0x88
};

extern "C" bool SQ_GetEntity_WSP(HSQUIRRELVM_WSP* vm, void** ppEnt);
extern "C" void SQ_ThrowVMError_WSP(void* pCtx, HSQUIRRELVM_WSP* vm);
extern "C" void SQ_PushVariant_WSP(HSQUIRRELVM_WSP* vm, ScriptVariant_WSP* pVar);
extern "C" void SQ_ReleaseRefTableEntry_WSP(void* pRefTable, void* pObj);
extern "C" void SQ_OperatorDelete_WSP(void* pMem, u64 nSize);

extern "C" s32 WSP_Call_IntEnt(void* pEnt);
extern "C" f32 WSP_Call_FloatEnt(void* pEnt);
extern "C" s32 WSP_Call_IntEntInt(void* pEnt, s32 nArg);
extern "C" s32 WSP_Call_IntEntStr(void* pEnt, const char* pszArg);
extern "C" ScriptVariant_WSP* WSP_Call_VariantEnt(void* pEnt, ScriptVariant_WSP* pOut);

static __forceinline s32 SQObj_ToInt_WSP(const SQObject_WSP* pObj)
{
    return (pObj->m_nType == 0x05000002u) ? pObj->m_nInt : (s32)pObj->m_flFloat;
}

static __forceinline void SQVM_PushObj_WSP(HSQUIRRELVM_WSP* vm, SQObject_WSP obj)
{
    u32 nTop = vm->m_nTop;
    vm->m_nTop = nTop + 1;
    SQObject_WSP* pSlot = &vm->m_pStack[nTop];
    if (pSlot->m_nType & 0x08000000u)
    {
        SQRefCounted_WSP* pRef = pSlot->m_pRefCounted;
        *pSlot = obj;
        if (--pRef->m_uiRef == 0)
            pRef->Release();
    }
    else
    {
        *pSlot = obj;
    }
}

static __forceinline s32 SQVM_CheckErrorRet1_WSP(HSQUIRRELVM_WSP* vm)
{
    SQSharedState_WSP* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 1;
    SQ_ThrowVMError_WSP(pShared->m_pErrorCtx, vm);
    return -1;
}

static __forceinline s32 SQVM_IntEntThunk_WSP(HSQUIRRELVM_WSP* vm, s32 (*pfn)(void*))
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    SQObject_WSP retObj;
    retObj.m_qTypeAndPad = 0x05000002ull;
    retObj.m_nInteger = 0;
    retObj.m_nInt = pfn(pEnt);
    SQVM_PushObj_WSP(vm, retObj);
    return SQVM_CheckErrorRet1_WSP(vm);
}

static __forceinline s32 SQVM_FloatEntThunk_WSP(HSQUIRRELVM_WSP* vm, f32 (*pfn)(void*))
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    SQObject_WSP retObj;
    retObj.m_qTypeAndPad = 0x05000004ull;
    retObj.m_nInteger = 0;
    retObj.m_flFloat = pfn(pEnt);
    SQVM_PushObj_WSP(vm, retObj);
    return SQVM_CheckErrorRet1_WSP(vm);
}

template <u32 FieldOff>
static __forceinline s32 SQVM_IntFieldEntThunk_WSP(HSQUIRRELVM_WSP* vm)
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    SQObject_WSP retObj;
    retObj.m_qTypeAndPad = 0x05000002ull;
    retObj.m_nInteger = 0;
    retObj.m_nInt = *(s32*)((u8*)pEnt + FieldOff);
    SQVM_PushObj_WSP(vm, retObj);
    return SQVM_CheckErrorRet1_WSP(vm);
}

template <u32 FieldOff>
static __forceinline s32 SQVM_FloatFieldEntThunk_WSP(HSQUIRRELVM_WSP* vm)
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    SQObject_WSP retObj;
    retObj.m_qTypeAndPad = 0x05000004ull;
    retObj.m_nInteger = 0;
    retObj.m_flFloat = *(f32*)((u8*)pEnt + FieldOff);
    SQVM_PushObj_WSP(vm, retObj);
    return SQVM_CheckErrorRet1_WSP(vm);
}

static __forceinline s32 SQVM_VariantEntThunk_WSP(HSQUIRRELVM_WSP* vm, ScriptVariant_WSP* (*pfn)(void*, ScriptVariant_WSP*))
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    ScriptVariant_WSP tmp;
    ScriptVariant_WSP var = *pfn(pEnt, &tmp);
    SQ_PushVariant_WSP(vm, &var);
    if (var.m_nType == 0x23)
    {
        void* pVal = var.m_pValue;
        if (pVal && (var.m_nFlags & 2))
        {
            if (*(u32*)pVal & 0x08000000u)
                SQ_ReleaseRefTableEntry_WSP(vm->m_pShared->m_RefTable, pVal);
            if (var.m_nFlags & 1)
                SQ_OperatorDelete_WSP(pVal, 8);
        }
    }
    return SQVM_CheckErrorRet1_WSP(vm);
}

static __forceinline s32 SQVM_IntEntIntThunk_WSP(HSQUIRRELVM_WSP* vm, s32 (*pfn)(void*, s32))
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    s32 nArg = SQObj_ToInt_WSP(&vm->m_pStackBase[1]);
    SQObject_WSP retObj;
    retObj.m_qTypeAndPad = 0x05000002ull;
    retObj.m_nInteger = 0;
    retObj.m_nInt = pfn(pEnt, nArg);
    SQVM_PushObj_WSP(vm, retObj);
    return SQVM_CheckErrorRet1_WSP(vm);
}

static __forceinline s32 SQVM_IntEntStrThunk_WSP(HSQUIRRELVM_WSP* vm, s32 (*pfn)(void*, const char*))
{
    void* pEnt;
    if (!SQ_GetEntity_WSP(vm, &pEnt))
        return -1;
    SQObject_WSP retObj;
    retObj.m_qTypeAndPad = 0x05000002ull;
    retObj.m_nInteger = 0;
    retObj.m_nInt = pfn(pEnt, vm->m_pStackBase[1].m_pString->m_szVal);
    SQVM_PushObj_WSP(vm, retObj);
    return SQVM_CheckErrorRet1_WSP(vm);
}



// ============================================================================
// Batch 6A: Clean sq_getentity script bindings (j<=2)
// ============================================================================

struct SQVM_B6 { u8 pad00[0x58]; u8* stack; u8* shared; };
struct IStringTbl_B6 { virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0; virtual const char* GetStr(s32 idx)=0; };
extern "C" IStringTbl_B6* g_pStrTbl_B6;
extern "C" bool sq_getentity_B6(SQVM_B6* vm, u8** outEnt);
extern "C" void sq_pushstring_B6(SQVM_B6* vm, const char* s, s32 len);
extern "C" void sq_pushbool_B6(SQVM_B6* vm, bool v);
extern "C" void sq_reporterror_B6(void* sharedObj, SQVM_B6* vm);
extern "C" void* Weapon_QueryA_a41170_B6(u8* ent, u8* arg1, u8* arg2, u8* arg3, bool arg4);
extern "C" void sq_pushret_5a90b0_B6(SQVM_B6* vm, void* val);
extern "C" void* Weapon_QueryB_101efa0_B6(u8* ent, u8* a1, f32* vec, u8* a3, u8* a4);
extern "C" void sq_pushret_b38440_B6(SQVM_B6* vm, void* val);
extern "C" void NPC_Func_1035f90_B6(u8* ent, u8* str);
extern "C" void Weapon_FuncA_101c950_B6(u8* ent);
extern "C" void Weapon_FuncB_10078b0_B6(u8* ent);
struct Globals_B6 { u8 pad[0x28]; f32 simtime; };
extern "C" Globals_B6* g_pGlobalsSv_B6;

// --- 0x141021ab0 (146B) ---
// --- 0x140a628e0 (126B) ---
// --- 0x141022180 (153B) ---
// --- 0x141025550 (122B) ---
// --- 0x141037d30 (92B) ---
// --- 0x141024b10 (90B) ---

// ============================================================================
// Batch 7A: Additional Weapon & Projectile Squirrel Bindings
// ============================================================================

struct GlobalVarsFull_B7
{
    u8  pad_00[0x10];
    f32 m_flTime10;      // +0x10
    u8  pad_14[0x14];
    f32 m_flCurTime;     // +0x28
    u8  pad_2c[0x18];
    f32 m_flInterval;    // +0x44
};

extern "C" GlobalVarsFull_B7* g_pGlobalsFull_B7;
extern "C" u8 Weapon_IsChargingCheck_B7(void* wpn);
extern "C" void Weapon_StopCharge_B7(void* wpn, u8 a2, u8 a3);
extern "C" void Weapon_SetClip_B7(void* wpn, s32 clip);
extern "C" s32 Ent_FindThinkContext_B7(void* ent, const char* ctx);
extern "C" s32 Ent_RegisterThinkContext_B7(void* ent, const char* ctx);
extern "C" void Ent_UpdateThinkFlags_B7(void* ent, bool active);
extern "C" void Proj_LifetimeThink_B7();
extern "C" void Weapon_DispatchEffect_Sv_B7(void* wpn, const Vector* v1, const Vector* v2, f32 f1, f32 f2, s32 n, bool flag);
extern "C" void Weapon_DispatchEffect_Cl_B7(void* wpn, const Vector* v1, const Vector* v2, f32 f1, f32 f2, s32 pad, bool flag);

// @decomp va=0x140fe2860 symbol=SQ_Proj_SetLifetime_140fe2860 status=cleaned name=sub_140fe2860 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Proj_SetLifetime_140fe2860(HSquirrelVM_WSS* v)
{
    void* ent;
    if (!ScriptNative::GetReceiver(v, &ent))
        return -1;
    f32 dur = SQ_ReadFloat_WSS(v->m_pStackBase, 0x10);
    u8* p = (u8*)ent;
    if (dur > 0.0f)
    {
        GlobalVarsFull_B7* gv = g_pGlobalsFull_B7;
        *(s32*)(p + 0x23c4) = (s32)((dur + gv->m_flTime10) / gv->m_flInterval + 0.5f);
        s32 idx = Ent_FindThinkContext_B7(p, "LT");
        if (idx == -1)
        {
            idx = Ent_RegisterThinkContext_B7(p, "LT");
            gv = g_pGlobalsFull_B7;
        }
        *(u64*)(*(u8**)(p + 0x98) + (s64)idx * 32) = (u64)&Proj_LifetimeThink_B7;
        f32 t = *(f32*)((u8*)gv + 0x10);
        s32 nextTick = (t == -1.0f) ? -1 : (s32)(t / gv->m_flInterval + 0.5f);
        s32 idx2 = Ent_FindThinkContext_B7(p, "LT");
        if (idx2 == -1)
            idx2 = Ent_RegisterThinkContext_B7(p, "LT");
        s32* pTick = (s32*)(*(u8**)(p + 0x98) + (s64)idx2 * 32 + 0x18);
        if (*pTick != nextTick)
            *pTick = nextTick;
        Ent_UpdateThinkFlags_B7(p, nextTick != -1);
    }
    else
    {
        *(s32*)(p + 0x23c4) = 0;
    }
    s32 ret = 0;
    SQSharedState_WSS* ss = v->m_pSharedState;
    if (ss->m_nErrorFlag != 0)
    {
        ScriptNative::PopPendingError(ss->m_pErrorContext, v);
        ret = -1;
    }
    return ret;
}

// @decomp va=0x1410153d0 symbol=SQ_Weapon_DispatchEffect_Sv_1410153d0 status=cleaned name=sub_1410153d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_DispatchEffect_Sv_1410153d0(u8* wpn, HSquirrelVM_WSS* v)
{
    u8* base = v->m_pStackBase;
    const Vector* v1 = (*(u32*)(base + 0x10) == 0x40000u) ? (const Vector*)(base + 0x14) : nullptr;
    const Vector* v2 = (*(u32*)(base + 0x20) == 0x40000u) ? (const Vector*)(base + 0x24) : nullptr;
    f32 f1;
    u32 t3 = *(u32*)(base + 0x30);
    if (t3 & 0x04000000u)
        f1 = (t3 == 0x5000002u) ? (f32)*(s32*)(base + 0x38) : *(f32*)(base + 0x38);
    f32 f2;
    u32 t4 = *(u32*)(base + 0x40);
    if (t4 & 0x04000000u)
        f2 = (t4 == 0x5000002u) ? (f32)*(s32*)(base + 0x48) : *(f32*)(base + 0x48);
    s32 b;
    if (*(u32*)(base + 0x50) == 0x1000008u)
        b = *(s32*)(base + 0x58);
    Weapon_DispatchEffect_Sv_B7(wpn, v1, v2, f1, f2, *(s32*)(wpn + 0x19a8), b != 1);
    return 0;
}



// ============================================================================
// Batch 9: Squirrel Bindings & Script Effect Helpers (/fp:precise)
// ============================================================================

struct ISeedStream_B9S
{
    virtual void SetSeed(s32 s);
    virtual s32  GetSeed();               // +0x08
    virtual void v2();
    virtual void ResetSeed(s32 a, s32 b); // +0x18
};

struct IEntPlayer2e8_B9S
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void va(); virtual void vb();
    virtual void vc(); virtual void vd(); virtual void ve(); virtual void vf();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v4a(); virtual void v4b();
    virtual void v4c(); virtual void v4d(); virtual void v4e(); virtual void v4f();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v5a(); virtual void v5b();
    virtual void v5c();
    virtual bool IsPlayer(); // +0x2e8 (slot 93)
};

extern "C" bool sq_getentity_B9S(u8* vm, u8** outEnt);
extern "C" void sq_pushstring_B9S(u8* vm, const char* s, s32 len);
extern "C" void sq_throwerror_B9S(void* errObj, u8* vm);
extern "C" void ScriptWarn_B9S(const char* fmt, ...);
extern "C" bool Weapon_ShouldSkipFx_Sv_B9S(u8* self);
extern "C" void Weapon_PlayFxInner_Sv_B9S(u8* self, void* a2, void* a3);
extern "C" ISeedStream_B9S  g_SeedStreamSv_B9S;
extern "C" ISeedStream_B9S* g_pSeedStreamCl_B9S;
extern "C" void Weapon_AttachFxInner_Cl_B9S(u8* self, void* a2, void* a3, const char* att, bool b5, bool b6, s32 neg1, s32 zero);
extern "C" u32 g_LastForceCmdTarget_B9S;
extern "C" u8  g_VecZero_B9S[12];
extern "C" void Player_RunForceCmd_B9S(const void* a1, u8* plr, s32 mode, const void* vecA, const void* vecB, f32 zero);

