// Shared weapon, grenade, turret, prediction map, and combat utility methods.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct datamap_t;

struct C_WeaponX
{
    u8 pad_00[0x7fc];
    u8 m_bIsPredicted;              // +0x7fc
    u8 pad_7fd[0xb03];
    u32 m_hOwner;                   // +0x1300
    u32 pad_1304;
    f32 m_flTimeA;                  // +0x1308
    f32 m_flTimeB;                  // +0x130c
    u8 pad_1310[0x34];
    s32 m_weapState;                // +0x1344
    u32 pad_1348;
    s32 m_nCounter;                 // +0x134c
    u32 pad_1350;
    s32 m_nCustomActivity;          // +0x1354
    u8 pad_1358[0x68];
    s32 m_nCustomActA;              // +0x13c0
    s32 m_nCustomActB;              // +0x13c4
    u8 pad_13c8[0x3c];
    s32 m_nZoomLevel;               // +0x1404
    u32 pad_1408;
    f32 m_scriptTime0;              // +0x140c
    s32 m_scriptFlags0;             // +0x1410
    u8 pad_1414[0x20];
    s32 m_nModIndex;                // +0x1434
    u8 pad_1438[0x21c];
    f32 m_flZoomFrac;               // +0x1654
    u32 pad_1658;
    f32 m_flChargeEndTime;          // +0x165c
    u8 pad_1660[0x18];
    f32 m_flReloadEndTime;          // +0x1678
    u8 pad_167c[0x20];
    s32 m_iProjectileModelIndex;    // +0x169c
    u32 m_iWeaponNameIndex;         // +0x16a0
    u8 pad_16a4[0x14];
    void* m_pWeaponInfo;            // +0x16b8
    u8 pad_16c0[0x69e];
    u8 m_bZooming;                  // +0x1d5e
    u8 pad_1d5f[0xaa7];
    u16 m_uExtraFlags;              // +0x2806
    u8 pad_2808[0x30];
    const char* m_pszWeaponName;    // +0x2838
};

struct CWeaponX_Server
{
    u8 pad_00[0x1234];
    s32 m_weapState;                // +0x1234
    u8 pad_1238[0x330];
    f32 m_flReloadEndTime;          // +0x1568
    u8 pad_156c[0x123c];
    const char* m_pszWeaponName;    // +0x27a8
    u8 pad_27b0[0x230];
    u32 m_hAttachedEnt;             // +0x29e0
};

struct CPredictedFirstPersonProxy_Server
{
    u8 pad_00[0x11f0];
    u32 m_hOwner;                   // +0x11f0
};

struct CServerEntInfoSlot
{
    void* m_pEntity;                // +0x00
    u32 m_SerialNumber;             // +0x08
    u8 pad_0c[0x24];
}; // stride 0x30

struct CMissile
{
    u8 pad_00[0x24ac];
    f32 m_flParam0;                 // +0x24ac
    f32 m_flParam1;                 // +0x24b0
};

struct C_BaseGrenadeData
{
    u8 pad_00[0x670];
    f32 m_flDetonateTime;           // +0x670
};

struct C_BaseGrenade
{
    u8 pad_00[0x1330];
    C_BaseGrenadeData* m_pData;     // +0x1330
};

struct CBaseGrenadeData_Server
{
    u8 pad_00[0x684];
    f32 m_flDetonateTime;           // +0x684
};

struct CBaseGrenade_Server
{
    u8 pad_00[0x1228];
    CBaseGrenadeData_Server* m_pData; // +0x1228
};

struct C_WeaponInfo
{
    u8 pad_00[0x4560];
    void* m_pKeyValues;             // +0x4560
};

struct KeyValues
{
    u8 pad_00[0x28];
    s8 m_iDataType;                 // +0x28
};

struct CStudioHdrModel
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
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0;
    virtual void* FindSequence(void* studioHdr, const char* name) = 0; // +0x158
};

struct CStudioHdr
{
    u8 pad_00[0x870];
    CStudioHdrModel* m_pModel;      // +0x870
};

struct SoundStopEffect
{
    u8 pad_00[0x1318];
    s32 m_nTableSlot;               // +0x1318
    s32 m_nSoundIndex;              // +0x131c
    u8 m_bDirty;                    // +0x1320
    u8 pad_1321[0x11ab];
    s32 m_nEndTick;                 // +0x24cc
    u8 pad_24d0[0x2a5];
    u8 m_bActive;                   // +0x2775
    u8 pad_2776[2];
    Vector m_vPos;                  // +0x2778
    char m_szSoundName[64];         // +0x2784
};

struct CTurret
{
    u8 pad_00[0x68];
    const char* m_pszTurretSound;   // +0x68
};

struct GlobalVarsClient
{
    u8 pad_00[0x10];
    f32 curtime;                    // +0x10
    u8 pad_14[0x14];
    f32 frametime_alt;              // +0x28
    u8 pad_2c[0x14];
    s32 tickcount;                  // +0x40
    f32 interval_per_tick;          // +0x44
};

struct ServerEdictTable
{
    u8 pad_00[0x40];
    s16 m_DirtyFlags[1];            // +0x40
};

struct GlobalVarsServer_Weapon
{
    u8 pad_00[0x28];
    f32 simtime;                    // +0x28
    u8 pad_2c[0x4c];
    ServerEdictTable* m_pEdicts;    // +0x78
};

struct CCombatEntityFlags
{
    u8 pad_00[0xb1c];
    s32 m_nState;                   // +0xb1c
    u8 pad_b20[0x330];
    s32 m_nHealth;                  // +0xe50
    u8 pad_e54[0x1fc];
    u8 m_bFlag1050;                 // +0x1050
    u8 pad_1051[0xe7];
    void* m_pOwner;                 // +0x1138
};

extern "C" datamap_t g_GrappleData_PredMap;
extern "C" datamap_t g_PlayerMeleeData_PredMap;
extern "C" datamap_t g_ZiplinePhysicsNode_PredMap;
extern "C" datamap_t g_ZiplinePhysicsAttachedEntity_PredMap;
extern "C" datamap_t g_ZiplinePhysics_PredMap;
extern "C" datamap_t g_WeaponPlayerData_PredMap;

extern "C" s32 g_SoundEventType;
extern "C" Vector g_SoundEventPos;
extern "C" GlobalVarsClient* g_pGlobalsClient;
extern "C" GlobalVarsServer_Weapon* g_pGlobalsServer;
extern "C" CServerEntInfoSlot g_ServerEntInfo[];
extern "C" u8 g_bServerShuttingDown;

extern "C" const char* Entity_GetDebugName(void* ent);
extern "C" void Script_RaiseError(const char* fmt, ...);
extern "C" void WeaponX_FireWeaponBulletInternal(
    void* weapon,
    void* a2,
    void* a3,
    void* a4,
    u32 a5,
    u8 a6,
    u8 a7,
    u8 a8,
    u8 a9,
    u8 a10,
    u8 a11,
    u8 a12);
extern "C" s32 CStudioHdr_LookupSequenceIndex(CStudioHdr* hdr, void* seq);
extern "C" void SoundStopEffect_PreUpdate(void* obj);
extern "C" void CSOM_AddEventToQueue(const char* soundName);
extern "C" void CSOM_DispatchEvent(s32 type);
extern "C" void BaseEffect_PostUpdate(void* obj);
extern "C" KeyValues* KeyValues_FindKey(void* kv, const char* keyName, bool bCreate);
extern "C" f32 KeyValues_GetFloat(KeyValues* kv, const char* key, f32 defVal);
extern "C" s32 KeyValues_GetInt(KeyValues* kv, const char* key, s32 defVal);
extern "C" const char* KeyValues_GetString(KeyValues* kv, const char* key, const char* defVal);
extern "C" void FirstPersonProxy_SetTime(void* self, f32 time);
extern "C" void WeaponX_OnReloadCompleteClient(C_WeaponX* self);
extern "C" void WeaponX_OnReloadCompleteServer(CWeaponX_Server* self);
extern "C" void WeaponX_EmitSoundInternal(void* self, const char* soundName, bool bFlag);
extern "C" void Turret_StopSound(const char* soundName);

// @decomp va=0x1409d0350 symbol=GrappleData_Client_GetPredDescMap status=cleaned name=GrappleData_Client::GetPredDescMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE datamap_t* GrappleData_Client_GetPredDescMap(void* self)
{
    (void)self;
    return &g_GrappleData_PredMap;
}

// @decomp va=0x1409deaf0 symbol=PlayerMelee_PlayerData_Client_GetPredDescMap status=cleaned name=PlayerMelee_PlayerData_Client::GetPredDescMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE datamap_t* PlayerMelee_PlayerData_Client_GetPredDescMap(void* self)
{
    (void)self;
    return &g_PlayerMeleeData_PredMap;
}

// @decomp va=0x140a09240 symbol=C_ZiplinePhysicsNode_GetPredDescMap status=cleaned name=C_ZiplinePhysicsNode::GetPredDescMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE datamap_t* C_ZiplinePhysicsNode_GetPredDescMap(void* self)
{
    (void)self;
    return &g_ZiplinePhysicsNode_PredMap;
}

// @decomp va=0x140a09250 symbol=C_ZiplinePhysicsAttachedEntity_GetPredDescMap status=cleaned name=C_ZiplinePhysicsAttachedEntity::GetPredDescMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE datamap_t* C_ZiplinePhysicsAttachedEntity_GetPredDescMap(void* self)
{
    (void)self;
    return &g_ZiplinePhysicsAttachedEntity_PredMap;
}

// @decomp va=0x140a09520 symbol=C_ZiplinePhysics_GetPredDescMap status=cleaned name=C_ZiplinePhysics::GetPredDescMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE datamap_t* C_ZiplinePhysics_GetPredDescMap(void* self)
{
    (void)self;
    return &g_ZiplinePhysics_PredMap;
}

// @decomp va=0x140a28340 symbol=WeaponPlayerData_Client_GetPredDescMap status=cleaned name=WeaponPlayerData_Client::GetPredDescMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE datamap_t* WeaponPlayerData_Client_GetPredDescMap(void* self)
{
    (void)self;
    return &g_WeaponPlayerData_PredMap;
}

// @decomp va=0x140a5c830 symbol=C_WeaponX_Script_SetScriptFlags0 status=cleaned name=C_WeaponX::Script_SetScriptFlags0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_Script_SetScriptFlags0(C_WeaponX* self, s32 flags)
{
    if (!self->m_bIsPredicted)
    {
        const char* name = Entity_GetDebugName(self);
        Script_RaiseError("May not set ScriptFlags0 on nonpredicted entity \"%s\" on the client", name);
        return;
    }
    self->m_scriptFlags0 = flags;
}

// @decomp va=0x140a5c7e0 symbol=C_WeaponX_Script_SetScriptTime0 status=cleaned name=C_WeaponX::Script_SetScriptTime0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_Script_SetScriptTime0(C_WeaponX* self, f32 timeVal)
{
    if (!self->m_bIsPredicted)
    {
        const char* name = Entity_GetDebugName(self);
        Script_RaiseError("May not set ScriptTime0 on nonpredicted entity \"%s\" on the client", name);
        return;
    }
    self->m_scriptTime0 = timeVal;
}

// @decomp va=0x141012350 symbol=C_WeaponX_FireWeaponBullet_Script status=cleaned name=C_WeaponX::FireWeaponBullet_Script subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_FireWeaponBullet_Script(
    void* self,
    void* a2,
    void* a3,
    void* a4,
    u32 a5)
{
    WeaponX_FireWeaponBulletInternal(self, a2, a3, a4, a5, 0, 1, 0, 0, 0, 0, 0);
}

// @decomp va=0x14033dd20 symbol=CStudioHdr_LookupSequence status=cleaned name=CStudioHdr__LookupSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CStudioHdr_LookupSequence(CStudioHdr* self, const char* label)
{
    void* seq = self->m_pModel->FindSequence(self, label);
    if (!seq)
        return -1;
    return CStudioHdr_LookupSequenceIndex(self, seq);
}

// @decomp va=0x1409e5ae0 symbol=StopSoundAtPositionForLocalPlayer status=cleaned name=StopSoundAtPositionForLocalPlayer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StopSoundAtPositionForLocalPlayer(SoundStopEffect* self)
{
    SoundStopEffect_PreUpdate((u8*)self - 0x18);
    if (self->m_bActive)
    {
        if (self->m_szSoundName[0] == '\0')
        {
            Script_RaiseError("%s: Sound name was empty string!\n", "StopSoundAtPositionForLocalPlayer");
        }
        else
        {
            g_SoundEventType = 1;
            g_SoundEventPos.x = self->m_vPos.x;
            g_SoundEventPos.y = self->m_vPos.y;
            g_SoundEventPos.z = self->m_vPos.z;
            CSOM_AddEventToQueue(self->m_szSoundName);
            CSOM_DispatchEvent(2);
        }
    }
    BaseEffect_PostUpdate(self);
}

// @decomp va=0x140a50d70 symbol=C_WeaponX_GetWeaponInfoFileKeyFieldAsset status=cleaned name=C_WeaponX::GetWeaponInfoFileKeyFieldAsset subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char** C_WeaponX_GetWeaponInfoFileKeyFieldAsset(
    C_WeaponX* self,
    const char** pOutAsset,
    const char* pszKeyName)
{
    C_WeaponInfo* info = (C_WeaponInfo*)self->m_pWeaponInfo;
    KeyValues* kv = KeyValues_FindKey(info->m_pKeyValues, pszKeyName, false);
    if (kv)
    {
        switch (kv->m_iDataType)
        {
        case 1:
            *pOutAsset = KeyValues_GetString(kv, NULL, "");
            return pOutAsset;
        case 2:
            KeyValues_GetInt(kv, NULL, 0);
            Script_RaiseError("%s called with \"%s\" which is not a string.\n", "C_WeaponX::GetWeaponInfoFileKeyFieldAsset", pszKeyName);
            break;
        case 3:
            KeyValues_GetFloat(kv, NULL, 0.0f);
            Script_RaiseError("%s called with \"%s\" which is not a string.\n", "C_WeaponX::GetWeaponInfoFileKeyFieldAsset", pszKeyName);
            break;
        default:
            break;
        }
    }
    *pOutAsset = "";
    return pOutAsset;
}

// @decomp va=0x140a357c0 symbol=C_WeaponX_GetWeaponName status=cleaned name=C_WeaponX::vfunc_18 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char* C_WeaponX_GetWeaponName(C_WeaponX* self)
{
    const char* name = self->m_pszWeaponName;
    return name[0] ? name : NULL;
}

// @decomp va=0x140ff8b40 symbol=CWeaponX_GetWeaponName status=cleaned name=CWeaponX::vfunc_137 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char* CWeaponX_GetWeaponName(CWeaponX_Server* self)
{
    const char* name = self->m_pszWeaponName;
    return name[0] ? name : NULL;
}

// @decomp va=0x140fc86d0 symbol=CMissile_SetParams status=cleaned name=CMissile::vfunc_313 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_SetParams(CMissile* self, f32 p0, f32 p1)
{
    self->m_flParam0 = p0;
    self->m_flParam1 = p1;
}

// @decomp va=0x1409c9aa0 symbol=C_PredictedFirstPersonProxy_vfunc_109 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_109 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PredictedFirstPersonProxy_vfunc_109(void* self)
{
    FirstPersonProxy_SetTime(self, g_pGlobalsClient->curtime);
}

// @decomp va=0x1409e5aa0 symbol=C_BaseGrenade_GetDetonateTime status=cleaned name=C_BaseGrenade::vfunc_262 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 C_BaseGrenade_GetDetonateTime(C_BaseGrenade* self)
{
    f32 t = self->m_pData->m_flDetonateTime;
    if (t > 0.0f)
        return t;
    return 3.4028234663852886e+38f;
}

// @decomp va=0x140fac370 symbol=CBaseGrenade_GetDetonateTime status=cleaned name=CBaseGrenade::vfunc_306 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 CBaseGrenade_GetDetonateTime(CBaseGrenade_Server* self)
{
    f32 t = self->m_pData->m_flDetonateTime;
    if (t > 0.0f)
        return t;
    return 3.4028234663852886e+38f;
}

// @decomp va=0x140fbce10 symbol=CTurret_StopSoundsOnDestroy status=cleaned name=CTurret::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CTurret_StopSoundsOnDestroy(CTurret* self)
{
    if (!g_bServerShuttingDown)
    {
        const char* snd = self->m_pszTurretSound;
        if (snd && snd[0] != '\0')
        {
            Turret_StopSound(snd);
        }
    }
}

// @decomp va=0x1409e4d30 symbol=SoundEffect_SetTableSlot status=cleaned name=SoundEffect::SetTableSlot subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SoundEffect_SetTableSlot(SoundStopEffect* self, u32 idx)
{
    if (idx <= 4u)
    {
        self->m_nTableSlot = (s32)idx;
        return;
    }
    Script_RaiseError("Index must be in the range of [0,%d]", 4);
}

// @decomp va=0x1409e5ac0 symbol=SoundEffect_SetTableIndex status=cleaned name=SoundEffect::SetTableIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SoundEffect_SetTableIndex(SoundStopEffect* self, u32 idx)
{
    if (idx <= 255u)
    {
        self->m_nSoundIndex = (s32)idx;
        return;
    }
    Script_RaiseError("Invalid table index: %d", idx);
}

// @decomp va=0x1409e50d0 symbol=SoundEffect_ResetSoundIndex status=cleaned name=SoundEffect::ResetSoundIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SoundEffect_ResetSoundIndex(SoundStopEffect* self)
{
    self->m_bDirty = 1;
    self->m_nSoundIndex = 0;
}

// @decomp va=0x1409e50f0 symbol=SoundEffect_GetRemainingTime status=cleaned name=SoundEffect::GetRemainingTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 SoundEffect_GetRemainingTime(SoundStopEffect* self)
{
    GlobalVarsClient* g = g_pGlobalsClient;
    return (f32)(self->m_nEndTick - g->tickcount) * g->interval_per_tick;
}

// @decomp va=0x140a5b440 symbol=C_WeaponX_DecrementCounter status=cleaned name=C_WeaponX::DecrementCounter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_DecrementCounter(C_WeaponX* self)
{
    if (self->m_nCounter > 0)
    {
        self->m_nCounter--;
    }
}

// @decomp va=0x140a3c550 symbol=C_WeaponX_ClearCustomActivity status=cleaned name=C_WeaponX::ClearCustomActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_ClearCustomActivity(C_WeaponX* self)
{
    if (self->m_nCustomActivity == -1)
    {
        Script_RaiseError("Weapon is not in a custom activity");
        return;
    }
    self->m_nCustomActA = -1;
    self->m_nCustomActB = -1;
}

// @decomp va=0x140a43530 symbol=C_WeaponX_IsReloadingClient status=cleaned name=C_WeaponX::IsReloadingClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_WeaponX_IsReloadingClient(C_WeaponX* self)
{
    return self->m_weapState == 7 && g_pGlobalsClient->frametime_alt < self->m_flReloadEndTime;
}

// @decomp va=0x140a46ae0 symbol=C_WeaponX_CheckReloadCompleteClient status=cleaned name=C_WeaponX::CheckReloadCompleteClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_CheckReloadCompleteClient(C_WeaponX* self)
{
    if (self->m_weapState == 7 && g_pGlobalsClient->frametime_alt < self->m_flReloadEndTime)
    {
        WeaponX_OnReloadCompleteClient(self);
    }
}

// @decomp va=0x14100b790 symbol=CWeaponX_CheckReloadCompleteServer status=cleaned name=CWeaponX::CheckReloadCompleteServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_CheckReloadCompleteServer(CWeaponX_Server* self)
{
    if (self->m_weapState == 7 && g_pGlobalsServer->simtime < self->m_flReloadEndTime)
    {
        WeaponX_OnReloadCompleteServer(self);
    }
}

// @decomp va=0x141010cd0 symbol=CWeaponX_EmitSoundChecked status=cleaned name=CWeaponX::EmitSoundChecked subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_EmitSoundChecked(void* self, const char* soundName)
{
    if (!soundName || soundName[0] == '\0')
    {
        Script_RaiseError("Null string for sound");
        return;
    }
    WeaponX_EmitSoundInternal(self, soundName, true);
}

// @decomp va=0x140a50e90 symbol=C_WeaponX_HasActiveModFlag status=cleaned name=C_WeaponX::HasActiveModFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_WeaponX_HasActiveModFlag(C_WeaponX* self)
{
    s32 idx = self->m_nModIndex;
    if (idx >= 0 && ((u8*)self->m_pWeaponInfo)[((s64)idx << 8) + 0x581d8] != 0)
        return true;
    return self->m_uExtraFlags != 0;
}

// @decomp va=0x140fd3950 symbol=CCombatEntity_CanPerformAction status=cleaned name=CCombatEntity::CanPerformAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CCombatEntity_CanPerformAction(CCombatEntityFlags* self)
{
    if (!self->m_bFlag1050 || !self->m_pOwner || self->m_nState == 1)
        return false;
    return self->m_nHealth <= 0;
}

// @decomp va=0x140a58ef0 symbol=C_WeaponX_SetPairTime status=cleaned name=C_WeaponX::SetPairTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_SetPairTime(C_WeaponX* self, f32 t)
{
    self->m_flTimeA = t;
    self->m_flTimeB = t;
}
