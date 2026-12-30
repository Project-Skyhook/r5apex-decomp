// Server-side player network variables, trace filters, combat character, and entity methods.

#include "vscript/script_receiver.h"

struct INetVarProxy_SP
{
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x00
};

struct CPlayerNetVars_SP
{
    u8 pad_00[0x5af0];
    f32 m_flNet5AF0;            // +0x5af0
    f32 m_flNet5AF4;            // +0x5af4
    f32 m_flNet5AF8;            // +0x5af8
    u8 pad_5afc[0xacc];
    f32 m_flNet65C8;            // +0x65c8
    f32 m_flNet65CC;            // +0x65cc
    f32 m_flNet65D0;            // +0x65d0
    f32 m_flNet65D4;            // +0x65d4
    f32 m_flNet65D8;            // +0x65d8
    f32 m_flNet65DC;            // +0x65dc
    f32 m_flNet65E0;            // +0x65e0
    f32 m_flNet65E4;            // +0x65e4
    f32 m_flNet65E8;            // +0x65e8
    f32 m_flNet65EC;            // +0x65ec
    u8 pad_65f0[0x2ac];
    f32 m_flNet689C;            // +0x689c
};

struct CGlobalVars_SP
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
    u8 pad_14[0x5c];
    s32 m_nMaxClients;          // +0x70
};

struct CServerConVarRef_SP
{
    u8 pad_00[0x48];
    struct
    {
        u8 pad_00[0x6c];
        s32 m_nValue;           // +0x6c
    }* m_pVar;                  // +0x48
};

struct CScriptEntState_SP
{
    u8 pad_00[0xd0];
    void* m_pOwnerEnt;          // +0xd0
    u8 pad_d8[0xa50];
    void* m_pBackLink;          // +0xb28
    struct CScriptEntState_SP* m_pChildLink; // +0xb30
    u8 pad_b38[0x888];
    s32 m_nMode;                // +0x13c0
    u8 pad_13c4[0x0c];
    f32 m_flModeTime;           // +0x13d0
    u8 pad_13d4[0x1f8];
    u8 m_bCanSetMode;           // +0x15cc
};

struct CVariant_SP
{
    u8 pad_00[0x10];
    void* m_pPtrVal;            // +0x10
    u8 pad_18[0x0c];
    s32 m_nType;                // +0x24
};

struct CCombatWeapons_SP
{
    u8 pad_00[0x1688];
    u8 m_NormalWeapons[0x40];   // +0x1688
};

struct CHelicopter_SP
{
    u8 pad_00[0x490];
    u64 m_qThinkTarget;         // +0x490
};

struct CHelicopterTrigger_SP
{
    u8 pad_00[0x354];
    u8 m_nTriggerState;         // +0x354
};

struct ISave_SP
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0;
    virtual void WriteBool(const bool* pVal, s32 count) = 0; // +0x70
};

struct CTraceFilter_SP
{
    u8 pad_00[0x10];
    void* m_pPassEntity;        // +0x10
    void* m_pExtraPass;         // +0x18
    s32 m_nCollisionGroup;      // +0x20
};

struct CTraceEntity_SP
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual struct CTraceEntity_SP* GetTargetEntity() = 0; // +0x180
    virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0;
    virtual u8 IsNPC() = 0; // +0x230
    virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0;
    virtual void v5c() = 0;
    virtual u8 IsPlayer() = 0; // +0x2e8

    u8 pad_08[0x228];
    u32 m_nTraceFlags;          // +0x230
    u8 pad_234[0xb6d];
    u8 m_bFlagDA1;              // +0xda1
    u8 pad_da2[0x5364];
    u8 m_bFlag6106;             // +0x6106
};

extern "C" CGlobalVars_SP* g_pGlobalsServer_SP;
extern "C" CServerConVarRef_SP* g_pServerModeVar_SP;

extern "C" void* Script_RaiseError_SP(const char* fmt, ...);
extern "C" void* CBaseCombatCharacter_GetWeaponFromArray_SP(void* self, void* arr, s32 idx);
extern "C" void V_snprintf_SP(char* dst, s32 size, const char* fmt, const char* arg);
extern "C" void CBaseEntity_SetNextThink_SP(void* self, f32 nextTime, const char* ctx);
extern "C" bool CTraceFilter_StandardShouldHit_SP(void* ent, void* pass1, void* pass2, s32 contentsMask, s32 collisionGroup);

#pragma float_control(precise, on)
static FORCEINLINE void SetPlayerNetFloat_SP(f32* pVar, s64 proxyDelta, f32 val)
{
    if (*pVar != val)
    {
        ((INetVarProxy_SP*)((u8*)pVar - proxyDelta))->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140dc4bc0 symbol=CPlayer_SetNetFloat65C8 status=cleaned name=CPlayer::SetNetFloat65C8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65C8(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65C8, 0x38, val);
}

// @decomp va=0x140dc4c00 symbol=CPlayer_SetNetFloat65CC status=cleaned name=CPlayer::SetNetFloat65CC subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65CC(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65CC, 0x3c, val);
}

// @decomp va=0x140dc4c40 symbol=CPlayer_SetNetFloat65D0 status=cleaned name=CPlayer::SetNetFloat65D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65D0(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65D0, 0x40, val);
}

// @decomp va=0x140dc4c80 symbol=CPlayer_SetNetFloat65D4 status=cleaned name=CPlayer::SetNetFloat65D4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65D4(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65D4, 0x44, val);
}

// @decomp va=0x140dc5100 symbol=CPlayer_SetNetFloat65D8 status=cleaned name=CPlayer::SetNetFloat65D8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65D8(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65D8, 0x48, val);
}

// @decomp va=0x140dc5140 symbol=CPlayer_SetNetFloat65DC status=cleaned name=CPlayer::SetNetFloat65DC subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65DC(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65DC, 0x4c, val);
}

// @decomp va=0x140dc5180 symbol=CPlayer_SetNetFloat65E0 status=cleaned name=CPlayer::SetNetFloat65E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65E0(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65E0, 0x50, val);
}

// @decomp va=0x140dc51c0 symbol=CPlayer_SetNetFloat65E4 status=cleaned name=CPlayer::SetNetFloat65E4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65E4(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65E4, 0x54, val);
}

// @decomp va=0x140dc5200 symbol=CPlayer_SetNetFloat65E8 status=cleaned name=CPlayer::SetNetFloat65E8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65E8(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65E8, 0x58, val);
}

// @decomp va=0x140dc5240 symbol=CPlayer_SetNetFloat65EC status=cleaned name=CPlayer::SetNetFloat65EC subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat65EC(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet65EC, 0x5c, val);
}

// @decomp va=0x140dd6540 symbol=CPlayer_SetNetFloat5AF0 status=cleaned name=CPlayer::SetNetFloat5AF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat5AF0(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet5AF0, 0x60, val);
}

// @decomp va=0x140dd6580 symbol=CPlayer_SetNetFloat5AF4 status=cleaned name=CPlayer::SetNetFloat5AF4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat5AF4(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet5AF4, 0x64, val);
}

// @decomp va=0x140dd65c0 symbol=CPlayer_SetNetFloat5AF8 status=cleaned name=CPlayer::SetNetFloat5AF8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat5AF8(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet5AF8, 0x68, val);
}

// @decomp va=0x140dda6e0 symbol=CPlayer_SetNetFloat689C status=cleaned name=CPlayer::SetNetFloat689C subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloat689C(CPlayerNetVars_SP* self, f32 val)
{
    SetPlayerNetFloat_SP(&self->m_flNet689C, 0x14, val);
}
#pragma float_control(precise, off)

// @decomp va=0x140cdab30 symbol=CBaseCombatCharacter_GetNormalWeapon status=cleaned name=CBaseCombatCharacter::GetNormalWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CBaseCombatCharacter_GetNormalWeapon(CCombatWeapons_SP* self, u32 index)
{
    if (index <= 8u)
        return CBaseCombatCharacter_GetWeaponFromArray_SP(self, self->m_NormalWeapons, (s32)index);
    return Script_RaiseError_SP("Invalid normal weapon index [%d].  Range is [0, %d]", index, 8);
}

// @decomp va=0x140d58cb0 symbol=CServerGameDLL_IsMultiplayerSession status=cleaned name=CServerGameDLL::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CServerGameDLL_IsMultiplayerSession()
{
    CServerConVarRef_SP* ref = g_pServerModeVar_SP;
    if (ref && ref->m_pVar->m_nValue != 0)
        return true;
    return g_pGlobalsServer_SP->m_nMaxClients == 2;
}

// @decomp va=0x140e49290 symbol=CServerScript_FormatLabel status=cleaned name=CServerScript::FormatLabel subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerScript_FormatLabel(const char* name)
{
    char buf[1024];
    V_snprintf_SP(buf, 1024, "Script: %s", name);
}

// @decomp va=0x140cbf590 symbol=CIKSaveRestoreOps_Save status=cleaned name=CIKSaveRestoreOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CIKSaveRestoreOps_Save(void* self, void*** pField, ISave_SP* pSave)
{
    (void)self;
    bool bValid = (**pField != NULL);
    pSave->WriteBool(&bValid, 1);
}

// @decomp va=0x140d749f0 symbol=CBaseEntity_SetOwnerLink status=cleaned name=CBaseEntity::SetOwnerLink subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseEntity_SetOwnerLink(CScriptEntState_SP* self, CVariant_SP* var)
{
    self->m_pOwnerEnt = (var->m_nType == 2) ? var->m_pPtrVal : NULL;
    if (self->m_pChildLink)
        self->m_pChildLink->m_pBackLink = self;
}

extern "C" void Net_Set_140c2d3a0(void* ent);
extern "C" void ScriptMover_ValidateAndRun_140C22D10(void* ent);
extern "C" void ClearNetworkPair_140C24BD0(void* ent);
extern "C" void ScriptMover_StopMode4_SEO2(void* ent);
extern "C" void VoidCall_140C248C0(void* ent);
extern "C" void ScriptMover_ClearMode_140C1FF50(void* ent);
extern "C" void CScriptMover_ClearYawLock_140C1FB40(void* ent);
extern "C" void VoidCall_140C03250(void* ent);
extern "C" void DissolveDecoy_140BD9F10(void* ent);
extern "C" void KillDecoy_140BDA150(void* ent);
extern "C" void Net_Set_140c2d350(void* ent, s32 val);
extern "C" void Net_Set_140c2d300(void* ent, s32 val);
extern "C" void Net_Set_140c2d2c0(void* ent, s32 val);
extern "C" void EntB61_SetVal(void* ent, s32 val);
extern "C" void BaseEntity_SetShieldHealth_140D0C0C0(void* ent, s32 val);
extern "C" void IntCall_140B5AD00(void* ent, s32 val);
extern "C" void IntCall_140B5AC90(void* ent, s32 val);
extern "C" void Highlight_SetActiveCtx_140B5A5D0(void* ent, s32 val);
extern "C" void Entity_SetCustomState_140D09340(void* ent, s32 val);
extern "C" void Entity_SetZOrder_140D092A0(void* ent, s32 val);
extern "C" void CScriptMover_SetPhysParam140C(void* ent, f32 val);
extern "C" void CScriptMover_SetPhysParam1408(void* ent, f32 val);
extern "C" void CScriptMover_SetPhysParamEC(void* ent, f32 val);
extern "C" void Shake_SetMagnitude_140C1FCD0(void* ent, f32 val);
extern "C" void CScriptMover_SetPhysParamE4(void* ent, f32 val);
extern "C" void CScriptMover_SetPhysParamF4(void* ent, f32 val);
extern "C" void Method_SetMoverPhysics_140C1FB10(void* ent, f32 val);
extern "C" void ScriptMover_SetMode3Z_140C1FAA0(void* ent, f32 val);
extern "C" void CScriptMover_SetPhysParamD4(void* ent, f32 val);
extern "C" void FloatCall_140D091F0(void* ent, f32 val);
extern "C" bool ServerEnt_CmpEq_0x140c24d80(void* ent);
extern "C" bool BoolQuery_1404D61C4(void* ent);
extern "C" bool BoolQuery_1404D6260(void* ent);
extern "C" bool BoolQuery_1404D6248(void* ent);
extern "C" bool BoolQuery_140D2A240(void* ent);
extern "C" bool BoolQuery_140D2A180(void* ent);
extern "C" bool BoolQuery_140D2A1F8(void* ent);
extern "C" bool BoolQuery_140D2A234(void* ent);
extern "C" void* Zipline_WalkChainB_Sv_140fea100(void* ent);
extern "C" void SQVM_PushEntObjNullGS(ScriptBinding::VM* vm, void* value);
extern "C" void* Zipline_WalkChainA_Sv_140fea010(void* ent);
extern "C" void* ServerEnt_TailThunk_0x140c24f70(void* ent);
extern "C" void* Server_ResolveHandle_140c24d50(void* ent);
extern "C" void* ScriptMover_GetDataPtr_140C1FA20(void* ent);
extern "C" void sq_pushvector_141061D30(ScriptBinding::VM* vm, void* value);
extern "C" void* EntCV2_ReleaseSlotAC4(void* ent);

// @decomp va=0x140c87c80 symbol=SQ_ServerPlayer_void0_0x140c87c80 status=cleaned name=SQ_ServerPlayer_void0_0x140c87c80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c87c80(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, Net_Set_140c2d3a0);
}

// @decomp va=0x140c886a0 symbol=SQ_ServerPlayer_void0_0x140c886a0 status=cleaned name=SQ_ServerPlayer_void0_0x140c886a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c886a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, ScriptMover_ValidateAndRun_140C22D10);
}

// @decomp va=0x140c88850 symbol=SQ_ServerPlayer_void0_0x140c88850 status=cleaned name=SQ_ServerPlayer_void0_0x140c88850 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c88850(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, ClearNetworkPair_140C24BD0);
}

// @decomp va=0x140c889b0 symbol=SQ_ServerPlayer_void0_0x140c889b0 status=cleaned name=SQ_ServerPlayer_void0_0x140c889b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c889b0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, ScriptMover_StopMode4_SEO2);
}

// @decomp va=0x140c88a00 symbol=SQ_ServerPlayer_void0_0x140c88a00 status=cleaned name=SQ_ServerPlayer_void0_0x140c88a00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c88a00(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, VoidCall_140C248C0);
}

// @decomp va=0x140c88ef0 symbol=SQ_ServerPlayer_void0_0x140c88ef0 status=cleaned name=SQ_ServerPlayer_void0_0x140c88ef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c88ef0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, ScriptMover_ClearMode_140C1FF50);
}

// @decomp va=0x140c89590 symbol=SQ_ServerPlayer_void0_0x140c89590 status=cleaned name=SQ_ServerPlayer_void0_0x140c89590 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c89590(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, CScriptMover_ClearYawLock_140C1FB40);
}

// @decomp va=0x140c8c770 symbol=SQ_ServerPlayer_void0_0x140c8c770 status=cleaned name=SQ_ServerPlayer_void0_0x140c8c770 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c8c770(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, VoidCall_140C03250);
}

// @decomp va=0x140c8d690 symbol=SQ_ServerPlayer_void0_0x140c8d690 status=cleaned name=SQ_ServerPlayer_void0_0x140c8d690 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c8d690(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, DissolveDecoy_140BD9F10);
}

// @decomp va=0x140c8d6e0 symbol=SQ_ServerPlayer_void0_0x140c8d6e0 status=cleaned name=SQ_ServerPlayer_void0_0x140c8d6e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c8d6e0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, KillDecoy_140BDA150);
}

// @decomp va=0x140c87cd0 symbol=SQ_ServerPlayer_int1_0x140c87cd0 status=cleaned name=SQ_ServerPlayer_int1_0x140c87cd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140c87cd0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Net_Set_140c2d350);
}

// @decomp va=0x140c87d40 symbol=SQ_ServerPlayer_int1_0x140c87d40 status=cleaned name=SQ_ServerPlayer_int1_0x140c87d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140c87d40(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Net_Set_140c2d300);
}

// @decomp va=0x140c87db0 symbol=SQ_ServerPlayer_int1_0x140c87db0 status=cleaned name=SQ_ServerPlayer_int1_0x140c87db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140c87db0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Net_Set_140c2d2c0);
}

// @decomp va=0x140d13cc0 symbol=SQ_ServerPlayer_int1_0x140d13cc0 status=cleaned name=SQ_ServerPlayer_int1_0x140d13cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d13cc0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, EntB61_SetVal);
}

// @decomp va=0x140d149c0 symbol=SQ_ServerPlayer_int1_0x140d149c0 status=cleaned name=SQ_ServerPlayer_int1_0x140d149c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d149c0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, BaseEntity_SetShieldHealth_140D0C0C0);
}

// @decomp va=0x140d15560 symbol=SQ_ServerPlayer_int1_0x140d15560 status=cleaned name=SQ_ServerPlayer_int1_0x140d15560 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d15560(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, IntCall_140B5AD00);
}

// @decomp va=0x140d155d0 symbol=SQ_ServerPlayer_int1_0x140d155d0 status=cleaned name=SQ_ServerPlayer_int1_0x140d155d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d155d0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, IntCall_140B5AC90);
}

// @decomp va=0x140d15cc0 symbol=SQ_ServerPlayer_int1_0x140d15cc0 status=cleaned name=SQ_ServerPlayer_int1_0x140d15cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d15cc0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Highlight_SetActiveCtx_140B5A5D0);
}

// @decomp va=0x140d16a50 symbol=SQ_ServerPlayer_int1_0x140d16a50 status=cleaned name=SQ_ServerPlayer_int1_0x140d16a50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d16a50(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Entity_SetCustomState_140D09340);
}

// @decomp va=0x140d16ac0 symbol=SQ_ServerPlayer_int1_0x140d16ac0 status=cleaned name=SQ_ServerPlayer_int1_0x140d16ac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d16ac0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Entity_SetZOrder_140D092A0);
}

// @decomp va=0x140c88d60 symbol=SQ_ServerPlayer_flt1_0x140c88d60 status=cleaned name=SQ_ServerPlayer_flt1_0x140c88d60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c88d60(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CScriptMover_SetPhysParam140C);
}

// @decomp va=0x140c88e80 symbol=SQ_ServerPlayer_flt1_0x140c88e80 status=cleaned name=SQ_ServerPlayer_flt1_0x140c88e80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c88e80(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CScriptMover_SetPhysParam1408);
}

// @decomp va=0x140c89110 symbol=SQ_ServerPlayer_flt1_0x140c89110 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89110 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89110(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CScriptMover_SetPhysParamEC);
}

// @decomp va=0x140c892e0 symbol=SQ_ServerPlayer_flt1_0x140c892e0 status=cleaned name=SQ_ServerPlayer_flt1_0x140c892e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c892e0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, Shake_SetMagnitude_140C1FCD0);
}

// @decomp va=0x140c89350 symbol=SQ_ServerPlayer_flt1_0x140c89350 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89350 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89350(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CScriptMover_SetPhysParamE4);
}

// @decomp va=0x140c89470 symbol=SQ_ServerPlayer_flt1_0x140c89470 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89470 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89470(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CScriptMover_SetPhysParamF4);
}

// @decomp va=0x140c895e0 symbol=SQ_ServerPlayer_flt1_0x140c895e0 status=cleaned name=SQ_ServerPlayer_flt1_0x140c895e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c895e0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, Method_SetMoverPhysics_140C1FB10);
}

// @decomp va=0x140c89700 symbol=SQ_ServerPlayer_flt1_0x140c89700 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89700 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89700(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, ScriptMover_SetMode3Z_140C1FAA0);
}

// @decomp va=0x140c89940 symbol=SQ_ServerPlayer_flt1_0x140c89940 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89940(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CScriptMover_SetPhysParamD4);
}

// @decomp va=0x140d16ce0 symbol=SQ_ServerPlayer_flt1_0x140d16ce0 status=cleaned name=SQ_ServerPlayer_flt1_0x140d16ce0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140d16ce0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, FloatCall_140D091F0);
}

// @decomp va=0x140c886f0 symbol=SQ_ServerPlayer_boolr_0x140c886f0 status=cleaned name=SQ_ServerPlayer_boolr_0x140c886f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140c886f0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, ServerEnt_CmpEq_0x140c24d80);
}

// @decomp va=0x140d16ea0 symbol=SQ_ServerPlayer_boolr_0x140d16ea0 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16ea0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16ea0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_1404D61C4);
}

// @decomp va=0x140d16f00 symbol=SQ_ServerPlayer_boolr_0x140d16f00 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16f00(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_1404D6260);
}

// @decomp va=0x140d16f60 symbol=SQ_ServerPlayer_boolr_0x140d16f60 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16f60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16f60(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_1404D6248);
}

// @decomp va=0x140d16fc0 symbol=SQ_ServerPlayer_boolr_0x140d16fc0 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16fc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16fc0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A240);
}

// @decomp va=0x140d17020 symbol=SQ_ServerPlayer_boolr_0x140d17020 status=cleaned name=SQ_ServerPlayer_boolr_0x140d17020 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d17020(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A180);
}

// @decomp va=0x140d17080 symbol=SQ_ServerPlayer_boolr_0x140d17080 status=cleaned name=SQ_ServerPlayer_boolr_0x140d17080 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d17080(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A1F8);
}

// @decomp va=0x140d170e0 symbol=SQ_ServerPlayer_boolr_0x140d170e0 status=cleaned name=SQ_ServerPlayer_boolr_0x140d170e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d170e0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140D2A234);
}

// @decomp va=0x140c879a0 symbol=SQ_ServerPlayer_ptrr_0x140c879a0 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c879a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c879a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, Zipline_WalkChainB_Sv_140fea100, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140c87a00 symbol=SQ_ServerPlayer_ptrr_0x140c87a00 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c87a00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c87a00(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, Zipline_WalkChainA_Sv_140fea010, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140c88090 symbol=SQ_ServerPlayer_ptrr_0x140c88090 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c88090 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c88090(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, ServerEnt_TailThunk_0x140c24f70, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140c88750 symbol=SQ_ServerPlayer_ptrr_0x140c88750 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c88750 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c88750(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, Server_ResolveHandle_140c24d50, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140c89770 symbol=SQ_ServerPlayer_ptrr_0x140c89770 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c89770 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c89770(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, ScriptMover_GetDataPtr_140C1FA20, sq_pushvector_141061D30);
}

// @decomp va=0x140d14310 symbol=SQ_ServerPlayer_ptrr_0x140d14310 status=cleaned name=SQ_ServerPlayer_ptrr_0x140d14310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140d14310(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, EntCV2_ReleaseSlotAC4, SQVM_PushEntObjNullGS);
}
