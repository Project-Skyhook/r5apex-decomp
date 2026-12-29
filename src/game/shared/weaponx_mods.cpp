// Shared weapon modifiers, predicted first-person proxies, turrets, missiles, and combat helpers.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CDebugToggle_WM
{
    u8 pad_00[0x6c];
    s32 m_nValue;               // +0x6c
};

struct IWeaponStrings_WM
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual const char* GetString(s32 id, u8* pWeaponInfo) = 0; // +0x20
};

struct IPrecacheMgr_WM
{
    virtual void PrecacheAsset(s32 type, const char* name, u8 flag, void* ctx) = 0; // +0x00
};

struct IStringTable_WM
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0;
    virtual s32 AddString(bool bIsServer, const char* str, s32 len) = 0; // +0x58
    virtual s32 FindStringIndex(const char* str) = 0; // +0x60
};

struct CBaseEntity_WM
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
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0;
    virtual void v5c() = 0;
    virtual u8 IsPlayer() = 0; // +0x2e8
    virtual void v5e() = 0; virtual void v5f() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v6a() = 0; virtual void v6b() = 0;
    virtual void v6c() = 0; virtual void v6d() = 0; virtual void v6e() = 0; virtual void v6f() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0;
    virtual void v78() = 0; virtual void v79() = 0; virtual void v7a() = 0; virtual void v7b() = 0;
    virtual void v7c() = 0; virtual void v7d() = 0; virtual void v7e() = 0; virtual void v7f() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v8a() = 0; virtual void v8b() = 0;
    virtual void v8c() = 0; virtual void v8d() = 0; virtual void v8e() = 0; virtual void v8f() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0;
    virtual u8 IsCombatCharacter() = 0; // +0x4b8

    u8 pad_08[0x3a8a];
    u8 m_bFlag3A92;             // +0x3a92
};

struct C_WeaponX_WM
{
    u8 pad_00[0x7fc];
    u8 m_bPredicted;            // +0x7fc
    u8 pad_7fd[0x231];
    u8 m_bProxyActive;          // +0xa2e
    u8 pad_a2f[0x4fd];
    s32 m_nTurretSlot;          // +0xf2c
    u8 pad_f30[0xc0];
    u8 m_bTurretActive;         // +0xff0
    u8 pad_ff1[0x423];
    s32 m_nScriptInt0;          // +0x1414
    u8 pad_1418[0x30];
    u8 m_bHasMuzzleData;        // +0x1448
    u8 pad_1449[0x8eb];
    f32 m_flChargeTime;         // +0x1d34
    u8 pad_1d38[0xb0];
    f32 m_flChargeAltTime;      // +0x1de8
    u8 pad_1dec[0x09];
    u8 m_bHasChargeAlt;         // +0x1df5
    u8 pad_1df6[0xaf6];
    f32 m_flMissileTimeAccum;   // +0x28ec
    u8 pad_28f0[0x190];
    void* m_pWeaponClone;       // +0x2a80
};

struct CWeaponX_Server_WM
{
    u8 pad_00[0x328];
    u8 m_Collision[0xa98];      // +0x328
    u8 m_bProxyServerActive;    // +0xdc0
    u8 pad_dc1[0x443];
    s32 m_nSettingId;           // +0x1204
    u8 pad_1208[0x3a0];
    u8* m_pWeaponInfo;          // +0x15a8
    u8 pad_15b0[0x498];
    const char* m_pszSoundA;    // +0x1a48
    const char* m_pszSoundB;    // +0x1a50
    u8 pad_1a58[0xaa0];
    Vector m_vecBoltMins;       // +0x24f8
    Vector m_vecBoltMaxs;       // +0x2504
    u8 pad_2510[0x266];
    u16 m_uSettingOffset;       // +0x2776
};

struct CWeaponMuzzlePose_WM
{
    u64 m_qFirst;               // +0x00
    u32 pad_08;
    u32 m_nFlags;               // +0x0c
};

extern "C" CDebugToggle_WM* g_pDebugToggle_WM;
extern "C" IWeaponStrings_WM* g_pWeaponStrings_WM;
extern "C" IStringTable_WM* g_pWeaponNameTable_WM;
extern "C" u8 g_bIsPredictedClientScript_WM;
extern "C" u8 g_PrecacheContext_WM[];
extern "C" Vector g_vecZeroBounds_WM;

extern "C" void C_BaseEntity_BaseFunc_WM(void* self);
extern "C" void C_PredictedProxy_Update_WM(void* self);
extern "C" void C_WeaponX_BaseV101_WM(void* self);
extern "C" void C_CombatWeaponClone_V101_WM(void* clone);
extern "C" void CBaseEntity_ServerBase_WM(void* self);
extern "C" void CPredictedProxy_ServerUpdate_WM(void* self);
extern "C" const char* C_BaseEntity_GetDebugName_WM(void* self);
extern "C" void Script_RaiseError_WM(const char* fmt, ...);
extern "C" void C_WeaponX_PreUpdate_WM(void* self);
extern "C" void C_WeaponX_PostUpdate_WM(void* self);
extern "C" s32 C_BaseEntity_BaseV108_WM(void* self);
extern "C" void C_BaseEntity_Refresh_WM(void* self);
extern "C" u8 C_BaseCombatChar_CheckFlag_WM(CBaseEntity_WM* ent);
extern "C" void CBasePlayer_OnWeaponEvent_WM(CBaseEntity_WM* player, void* weapon);
extern "C" u8 CWeaponX_ValidateAmmoArgs_WM(void* self, s32 ammoType, const char* funcName);
extern "C" void CWeaponX_SetPrimaryAmmoInternal_WM(void* self, s32 ammoType, s32 count);
extern "C" s32 C_WeaponX_GetChargeInternal_WM(C_WeaponX_WM* self);
extern "C" u8 CWeaponX_CheckSoundCondition_WM(CWeaponX_Server_WM* self);
extern "C" void CWeaponX_PlayWeaponSound_WM(CWeaponX_Server_WM* self, const char* sndA, const char* sndB, bool alt);
extern "C" void C_BaseCombatCharacter_V9_WM(void* self, s32 reason);
extern "C" void C_Turret_OnPostDataUpdate_WM(void* self);
extern "C" void C_Turret_FinalizeUpdate_WM(void* self);
extern "C" void CCollisionProperty_SetCollisionBounds_WM(void* pColl, const Vector* mins, const Vector* maxs);
extern "C" void C_WeaponX_FillMuzzlePose_WM(CWeaponMuzzlePose_WM* outPose, C_WeaponX_WM* self);
extern "C" void C_BaseGrenade_AdvanceTime_WM(void* self, f32 dt);

// @decomp va=0x1409c9530 symbol=C_PredictedFirstPersonProxy_OnUpdate status=cleaned name=C_PredictedFirstPersonProxy::vfunc_74 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PredictedFirstPersonProxy_OnUpdate(C_WeaponX_WM* self)
{
    C_BaseEntity_BaseFunc_WM(self);
    if (self->m_bProxyActive)
        C_PredictedProxy_Update_WM(self);
}

// @decomp va=0x140a3a8c0 symbol=C_WeaponX_OnUpdateClone status=cleaned name=C_WeaponX::vfunc_101 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_OnUpdateClone(C_WeaponX_WM* self)
{
    C_WeaponX_BaseV101_WM(self);
    if (self->m_pWeaponClone)
        C_CombatWeaponClone_V101_WM(self->m_pWeaponClone);
}

// @decomp va=0x140f934d0 symbol=CPredictedFirstPersonProxy_ServerActivate status=cleaned name=CPredictedFirstPersonProxy::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPredictedFirstPersonProxy_ServerActivate(CWeaponX_Server_WM* self)
{
    CBaseEntity_ServerBase_WM(self);
    if (self->m_bProxyServerActive)
        CPredictedProxy_ServerUpdate_WM(self);
}

// @decomp va=0x140a5c870 symbol=C_WeaponX_SetScriptInt0 status=cleaned name=C_WeaponX::SetScriptInt0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_SetScriptInt0(C_WeaponX_WM* self, s32 val)
{
    if (!self->m_bPredicted)
    {
        const char* name = C_BaseEntity_GetDebugName_WM(self);
        Script_RaiseError_WM("May not set ScriptInt0 on nonpredicted entity \"%s\" on the client", name);
        return;
    }
    self->m_nScriptInt0 = val;
}

// @decomp va=0x141013a60 symbol=CWeaponX_GetSettingString status=cleaned name=CWeaponX::GetSettingString subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char* CWeaponX_GetSettingString(CWeaponX_Server_WM* self)
{
    s32 id = self->m_nSettingId;
    u8* info = self->m_pWeaponInfo;
    if (id > 0)
        return g_pWeaponStrings_WM->GetString(id, info);
    return (const char*)(info + self->m_uSettingOffset + 0x6f8);
}

// @decomp va=0x140a3c2d0 symbol=C_WeaponX_UpdatePredictedScript status=cleaned name=C_WeaponX::UpdatePredictedScript subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_UpdatePredictedScript(C_WeaponX_WM* self)
{
    if (self->m_bPredicted && !g_bIsPredictedClientScript_WM)
    {
        Script_RaiseError_WM("Cannot be called from non-predicted client script");
        return;
    }
    C_WeaponX_PreUpdate_WM(self);
    C_WeaponX_PostUpdate_WM(self);
}

// @decomp va=0x1409cab40 symbol=C_PredictedFirstPersonProxy_CheckDraw status=cleaned name=C_PredictedFirstPersonProxy::vfunc_108 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 C_PredictedFirstPersonProxy_CheckDraw(C_WeaponX_WM* self)
{
    s32 ret = C_BaseEntity_BaseV108_WM(self);
    if (g_pDebugToggle_WM->m_nValue != 0 && self->m_bProxyActive)
        C_BaseEntity_Refresh_WM(self);
    return ret;
}

// @decomp va=0x140a4d5e0 symbol=C_WeaponX_CanUseOwner status=cleaned name=C_WeaponX::CanUseOwner subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_WeaponX_CanUseOwner(CBaseEntity_WM* ent)
{
    if (!ent || !ent->IsCombatCharacter() || !ent->m_bFlag3A92)
        return false;
    return C_BaseCombatChar_CheckFlag_WM(ent) == 0;
}

// @decomp va=0x140fffc60 symbol=CWeaponX_OnOwnerFlagsChanged status=cleaned name=CWeaponX::vfunc_128 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_OnOwnerFlagsChanged(void* self, CBaseEntity_WM* owner, void* unused3, void* unused4, u8 flags)
{
    if ((flags & 1) && owner && owner->IsPlayer())
        CBasePlayer_OnWeaponEvent_WM(owner, self);
}

// @decomp va=0x14101df50 symbol=CWeaponX_SetWeaponPrimaryAmmoCount status=cleaned name=CWeaponX::SetWeaponPrimaryAmmoCount subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_SetWeaponPrimaryAmmoCount(void* self, s32 ammoType, s32 count)
{
    if (CWeaponX_ValidateAmmoArgs_WM(self, ammoType, "SetWeaponPrimaryAmmoCount"))
        CWeaponX_SetPrimaryAmmoInternal_WM(self, ammoType, count);
}

#pragma float_control(precise, on)
// @decomp va=0x140a50cc0 symbol=C_WeaponX_GetChargeValue status=cleaned name=C_WeaponX::GetChargeValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 C_WeaponX_GetChargeValue(C_WeaponX_WM* self)
{
    if (self->m_flChargeTime != 0.0f || (self->m_flChargeAltTime > 0.0f && self->m_bHasChargeAlt))
        return C_WeaponX_GetChargeInternal_WM(self);
    Script_RaiseError_WM("Weapon does not have a charge fire mode");
    return 0;
}
#pragma float_control(precise, off)

// @decomp va=0x14101e9e0 symbol=CWeaponX_PlayPrimarySound status=cleaned name=CWeaponX::PlayPrimarySound subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_PlayPrimarySound(CWeaponX_Server_WM* self)
{
    const char* sndB = self->m_pszSoundB;
    const char* sndA = self->m_pszSoundA;
    bool alt = (CWeaponX_CheckSoundCondition_WM(self) == 0);
    CWeaponX_PlayWeaponSound_WM(self, sndA, sndB, alt);
}

// @decomp va=0x140fea920 symbol=CWeaponX_PrecacheSteamSprite status=cleaned name=CWeaponX::PrecacheSteamSprite subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_PrecacheSteamSprite(IPrecacheMgr_WM* mgr, u8 flag)
{
    mgr->PrecacheAsset(1, "sprites/steam1.vmt", flag, g_PrecacheContext_WM);
}

// @decomp va=0x1409f9c40 symbol=C_Turret_OnDataChanged status=cleaned name=C_Turret::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Turret_OnDataChanged(u8* self, s32 updateType)
{
    C_BaseCombatCharacter_V9_WM(self, updateType);
    if (updateType == 1)
        C_Turret_OnPostDataUpdate_WM(self - 0x18);
}

// @decomp va=0x1409f9c70 symbol=C_Turret_UpdateState status=cleaned name=C_Turret::vfunc_245 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Turret_UpdateState(C_WeaponX_WM* self)
{
    if (self->m_bTurretActive && self->m_nTurretSlot != -1)
        C_BaseEntity_Refresh_WM(self);
    C_Turret_FinalizeUpdate_WM(self);
}

// @decomp va=0x140fc41e0 symbol=CCrossbowBolt_Activate status=cleaned name=CCrossbowBolt::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CCrossbowBolt_Activate(CWeaponX_Server_WM* self)
{
    CBaseEntity_ServerBase_WM(self);
    CCollisionProperty_SetCollisionBounds_WM(self->m_Collision, &self->m_vecBoltMins, &self->m_vecBoltMaxs);
}

// @decomp va=0x140fc86f0 symbol=CMissile_Activate status=cleaned name=CMissile::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_Activate(CWeaponX_Server_WM* self)
{
    CBaseEntity_ServerBase_WM(self);
    CCollisionProperty_SetCollisionBounds_WM(self->m_Collision, &g_vecZeroBounds_WM, &g_vecZeroBounds_WM);
}

// @decomp va=0x140a54f50 symbol=C_WeaponX_GetMuzzlePose status=cleaned name=C_WeaponX::GetMuzzlePose subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CWeaponMuzzlePose_WM* C_WeaponX_GetMuzzlePose(C_WeaponX_WM* self, CWeaponMuzzlePose_WM* outPose)
{
    if (!self->m_bHasMuzzleData)
    {
        Script_RaiseError_WM("Can only get smart ammo targets while the smart ammo system is enabled\n");
        outPose->m_nFlags = 0;
        outPose->m_qFirst = 0;
        return outPose;
    }
    C_WeaponX_FillMuzzlePose_WM(outPose, self);
    return outPose;
}

// @decomp va=0x14103d450 symbol=CWeaponX_FindOrAddStringIndex status=cleaned name=CWeaponX::FindOrAddStringIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CWeaponX_FindOrAddStringIndex(const char* name)
{
    s32 idx = g_pWeaponNameTable_WM->FindStringIndex(name);
    if (idx == 0xffff)
        idx = g_pWeaponNameTable_WM->AddString(true, name, 0);
    return (idx == 0xffff) ? -1 : idx;
}

// @decomp va=0x140a05590 symbol=C_Missile_AdvanceFlightTime status=cleaned name=C_Missile::vfunc_259 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Missile_AdvanceFlightTime(C_WeaponX_WM* self, f32 dt)
{
    C_BaseGrenade_AdvanceTime_WM(self, dt);
    self->m_flMissileTimeAccum += dt;
}
