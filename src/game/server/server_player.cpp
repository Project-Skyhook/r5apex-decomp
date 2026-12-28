// Server-side player network variables, trace filters, combat character, and entity methods.

#include "tier0/platform.h"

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


struct SQObject_SP
{
    u32 m_nType;                // +0x00
    u32 pad_04;
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        void* m_pPtr;
    };                          // +0x08
};

struct SQSharedState_SP
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SP
{
    u8 pad_00[0x58];
    SQObject_SP* m_pStackBase;  // +0x58
    SQSharedState_SP* m_pShared; // +0x60
};

extern "C" u8 sq_getentity_SP(SQVM_SP* vm, void** outEnt);
extern "C" void SQScript_ReportError_SP(void* handler, SQVM_SP* vm);
extern "C" void sq_pushbool_SP(SQVM_SP* vm, bool val);
extern "C" void sq_pushentity_SP(SQVM_SP* vm, void* ent);
extern "C" void SQServer_VoidCall_SP(void* ent);
extern "C" void SQServer_IntCall_SP(void* ent, s32 val);
extern "C" void SQServer_FloatCall_SP(void* ent, f32 val);
extern "C" bool SQServer_BoolQuery_SP(void* ent);
extern "C" void* SQServer_PtrQuery_SP(void* ent);

static FORCEINLINE s32 SQCheckError_SP(SQVM_SP* vm, s32 retCount)
{
    SQSharedState_SP* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_SP(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x140c87c80 symbol=SQ_ServerPlayer_void0_0x140c87c80 status=cleaned name=SQ_ServerPlayer_void0_0x140c87c80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c87c80(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c886a0 symbol=SQ_ServerPlayer_void0_0x140c886a0 status=cleaned name=SQ_ServerPlayer_void0_0x140c886a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c886a0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c88850 symbol=SQ_ServerPlayer_void0_0x140c88850 status=cleaned name=SQ_ServerPlayer_void0_0x140c88850 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c88850(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c889b0 symbol=SQ_ServerPlayer_void0_0x140c889b0 status=cleaned name=SQ_ServerPlayer_void0_0x140c889b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c889b0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c88a00 symbol=SQ_ServerPlayer_void0_0x140c88a00 status=cleaned name=SQ_ServerPlayer_void0_0x140c88a00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c88a00(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c88ef0 symbol=SQ_ServerPlayer_void0_0x140c88ef0 status=cleaned name=SQ_ServerPlayer_void0_0x140c88ef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c88ef0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c89590 symbol=SQ_ServerPlayer_void0_0x140c89590 status=cleaned name=SQ_ServerPlayer_void0_0x140c89590 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c89590(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c8c770 symbol=SQ_ServerPlayer_void0_0x140c8c770 status=cleaned name=SQ_ServerPlayer_void0_0x140c8c770 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c8c770(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c8d690 symbol=SQ_ServerPlayer_void0_0x140c8d690 status=cleaned name=SQ_ServerPlayer_void0_0x140c8d690 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c8d690(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c8d6e0 symbol=SQ_ServerPlayer_void0_0x140c8d6e0 status=cleaned name=SQ_ServerPlayer_void0_0x140c8d6e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_void0_0x140c8d6e0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQServer_VoidCall_SP(ent);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c87cd0 symbol=SQ_ServerPlayer_int1_0x140c87cd0 status=cleaned name=SQ_ServerPlayer_int1_0x140c87cd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140c87cd0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c87d40 symbol=SQ_ServerPlayer_int1_0x140c87d40 status=cleaned name=SQ_ServerPlayer_int1_0x140c87d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140c87d40(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c87db0 symbol=SQ_ServerPlayer_int1_0x140c87db0 status=cleaned name=SQ_ServerPlayer_int1_0x140c87db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140c87db0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d13cc0 symbol=SQ_ServerPlayer_int1_0x140d13cc0 status=cleaned name=SQ_ServerPlayer_int1_0x140d13cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d13cc0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d149c0 symbol=SQ_ServerPlayer_int1_0x140d149c0 status=cleaned name=SQ_ServerPlayer_int1_0x140d149c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d149c0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d15560 symbol=SQ_ServerPlayer_int1_0x140d15560 status=cleaned name=SQ_ServerPlayer_int1_0x140d15560 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d15560(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d155d0 symbol=SQ_ServerPlayer_int1_0x140d155d0 status=cleaned name=SQ_ServerPlayer_int1_0x140d155d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d155d0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d15cc0 symbol=SQ_ServerPlayer_int1_0x140d15cc0 status=cleaned name=SQ_ServerPlayer_int1_0x140d15cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d15cc0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d16a50 symbol=SQ_ServerPlayer_int1_0x140d16a50 status=cleaned name=SQ_ServerPlayer_int1_0x140d16a50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d16a50(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d16ac0 symbol=SQ_ServerPlayer_int1_0x140d16ac0 status=cleaned name=SQ_ServerPlayer_int1_0x140d16ac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_int1_0x140d16ac0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQServer_IntCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c88d60 symbol=SQ_ServerPlayer_flt1_0x140c88d60 status=cleaned name=SQ_ServerPlayer_flt1_0x140c88d60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c88d60(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c88e80 symbol=SQ_ServerPlayer_flt1_0x140c88e80 status=cleaned name=SQ_ServerPlayer_flt1_0x140c88e80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c88e80(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c89110 symbol=SQ_ServerPlayer_flt1_0x140c89110 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89110 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89110(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c892e0 symbol=SQ_ServerPlayer_flt1_0x140c892e0 status=cleaned name=SQ_ServerPlayer_flt1_0x140c892e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c892e0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c89350 symbol=SQ_ServerPlayer_flt1_0x140c89350 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89350 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89350(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c89470 symbol=SQ_ServerPlayer_flt1_0x140c89470 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89470 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89470(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c895e0 symbol=SQ_ServerPlayer_flt1_0x140c895e0 status=cleaned name=SQ_ServerPlayer_flt1_0x140c895e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c895e0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c89700 symbol=SQ_ServerPlayer_flt1_0x140c89700 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89700 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89700(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c89940 symbol=SQ_ServerPlayer_flt1_0x140c89940 status=cleaned name=SQ_ServerPlayer_flt1_0x140c89940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140c89940(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140d16ce0 symbol=SQ_ServerPlayer_flt1_0x140d16ce0 status=cleaned name=SQ_ServerPlayer_flt1_0x140d16ce0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_flt1_0x140d16ce0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    SQObject_SP* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQServer_FloatCall_SP(ent, val);
    return SQCheckError_SP(vm, 0);
}

// @decomp va=0x140c886f0 symbol=SQ_ServerPlayer_boolr_0x140c886f0 status=cleaned name=SQ_ServerPlayer_boolr_0x140c886f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140c886f0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d16ea0 symbol=SQ_ServerPlayer_boolr_0x140d16ea0 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16ea0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16ea0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d16f00 symbol=SQ_ServerPlayer_boolr_0x140d16f00 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16f00(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d16f60 symbol=SQ_ServerPlayer_boolr_0x140d16f60 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16f60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16f60(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d16fc0 symbol=SQ_ServerPlayer_boolr_0x140d16fc0 status=cleaned name=SQ_ServerPlayer_boolr_0x140d16fc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d16fc0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d17020 symbol=SQ_ServerPlayer_boolr_0x140d17020 status=cleaned name=SQ_ServerPlayer_boolr_0x140d17020 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d17020(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d17080 symbol=SQ_ServerPlayer_boolr_0x140d17080 status=cleaned name=SQ_ServerPlayer_boolr_0x140d17080 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d17080(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d170e0 symbol=SQ_ServerPlayer_boolr_0x140d170e0 status=cleaned name=SQ_ServerPlayer_boolr_0x140d170e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_boolr_0x140d170e0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    bool res = SQServer_BoolQuery_SP(ent);
    sq_pushbool_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140c879a0 symbol=SQ_ServerPlayer_ptrr_0x140c879a0 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c879a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c879a0(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    void* res = SQServer_PtrQuery_SP(ent);
    sq_pushentity_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140c87a00 symbol=SQ_ServerPlayer_ptrr_0x140c87a00 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c87a00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c87a00(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    void* res = SQServer_PtrQuery_SP(ent);
    sq_pushentity_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140c88090 symbol=SQ_ServerPlayer_ptrr_0x140c88090 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c88090 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c88090(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    void* res = SQServer_PtrQuery_SP(ent);
    sq_pushentity_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140c88750 symbol=SQ_ServerPlayer_ptrr_0x140c88750 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c88750 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c88750(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    void* res = SQServer_PtrQuery_SP(ent);
    sq_pushentity_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140c89770 symbol=SQ_ServerPlayer_ptrr_0x140c89770 status=cleaned name=SQ_ServerPlayer_ptrr_0x140c89770 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140c89770(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    void* res = SQServer_PtrQuery_SP(ent);
    sq_pushentity_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}

// @decomp va=0x140d14310 symbol=SQ_ServerPlayer_ptrr_0x140d14310 status=cleaned name=SQ_ServerPlayer_ptrr_0x140d14310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerPlayer_ptrr_0x140d14310(SQVM_SP* vm)
{
    void* ent;
    if (!sq_getentity_SP(vm, &ent))
        return -1;
    void* res = SQServer_PtrQuery_SP(ent);
    sq_pushentity_SP(vm, res);
    return SQCheckError_SP(vm, 1);
}
