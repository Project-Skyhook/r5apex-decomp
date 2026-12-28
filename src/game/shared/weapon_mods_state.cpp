// Shared WeaponX state transitions, predicted first-person proxy, dropped weapon manager, and NPC combat methods.

#include "tier0/platform.h"

#define VTABLE_PAD_16_WMS(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IEngineClient_WMS
{
    VTABLE_PAD_16_WMS(a0_) VTABLE_PAD_16_WMS(a1_) VTABLE_PAD_16_WMS(a2_) VTABLE_PAD_16_WMS(a3_)
    VTABLE_PAD_16_WMS(a4_) VTABLE_PAD_16_WMS(a5_) VTABLE_PAD_16_WMS(a6_) VTABLE_PAD_16_WMS(a7_)
    VTABLE_PAD_16_WMS(a8_) VTABLE_PAD_16_WMS(a9_) VTABLE_PAD_16_WMS(aa_) VTABLE_PAD_16_WMS(ab_)
    VTABLE_PAD_16_WMS(ac_) VTABLE_PAD_16_WMS(ad_) VTABLE_PAD_16_WMS(ae_) VTABLE_PAD_16_WMS(af_)
    VTABLE_PAD_16_WMS(b0_) VTABLE_PAD_16_WMS(b1_) VTABLE_PAD_16_WMS(b2_)
    virtual void b3_0() = 0; virtual void b3_1() = 0; virtual void b3_2() = 0; virtual void b3_3() = 0;
    virtual void b3_4() = 0; virtual void b3_5() = 0; virtual void b3_6() = 0; virtual void b3_7() = 0;
    virtual void b3_8() = 0; virtual void b3_9() = 0; virtual void b3_a() = 0; virtual void b3_b() = 0;
    virtual f32 GetLastTimeStamp() = 0; // slot 316 (+0x9e0)
};

struct C_PredProxyV_WMS
{
    VTABLE_PAD_16_WMS(p0_) VTABLE_PAD_16_WMS(p1_) VTABLE_PAD_16_WMS(p2_) VTABLE_PAD_16_WMS(p3_)
    VTABLE_PAD_16_WMS(p4_) VTABLE_PAD_16_WMS(p5_)
    virtual void p6_0() = 0; virtual void p6_1() = 0; virtual void p6_2() = 0; virtual void p6_3() = 0;
    virtual void p6_4() = 0; virtual void p6_5() = 0;
    virtual u8 CheckSkipEvent(s32 arg) = 0; // +0x330 (slot 102)
};

struct C_WeaponX_WMS
{
    u8 pad_00[0xa8];
    s16 m_nEntIndex;            // +0xa8
    u8 pad_aa[0x36];
    u8* m_pOwnerData;           // +0xe0
    u8 pad_e8[0x714];
    u8 m_bPredicted;            // +0x7fc
    u8 pad_7fd[0x03];
    f32 m_flPredictTime;        // +0x800
    u8 pad_804[0x728];
    s32 m_nActiveSlot;          // +0xf2c
    u8 pad_f30[0x774];
    s32 m_nSavedEntIndex;       // +0x16a4
    s32 m_nSavedSlot;           // +0x16a8
    u8 pad_16ac[0x13d4];
    u8* m_pWeaponClone;         // +0x2a80
};

struct CWeaponEvent_WMS
{
    s32 m_nEventId;             // +0x00
    u32 pad_04;
    void* m_pPayload;           // +0x08
    u8 pad_10[0x08];
    u32 m_nFlags;               // +0x18
};

struct CNPC_Titan_WMS
{
    u8 pad_00[0x6aa4];
    f32 m_flShieldHealth;       // +0x6aa4
};

struct CNPC_SentryTurret_WMS
{
    u8 pad_00[0x38];
    void* m_pThinkFunc;         // +0x38
    u8 pad_40[0x5b00];
    s32 m_nSettingsIndex;       // +0x5b40
    u8 pad_5b44[0xb27];
    u8 m_bSoundA;               // +0x666b
    u8 m_bSoundB;               // +0x666c
};

struct CTurretSettingsArray_WMS
{
    u8* m_pEntries;             // +0x00
    u8 pad_08[0x10];
    s32 m_nCount;               // +0x18
};

struct CNPC_Marvin_WMS
{
    u8 pad_00[0x68];
    const char* m_pszModelName; // +0x68
};

extern "C" IEngineClient_WMS* g_pEngineClient_WMS;
extern "C" CTurretSettingsArray_WMS g_TurretSettings_WMS;

extern "C" void C_BaseEntity_BaseV57_WMS(void* self);
extern "C" u8 C_WeaponX_IsLocalCarried_WMS(C_WeaponX_WMS* self);
extern "C" void* C_BaseEntity_GetModel_WMS(C_WeaponX_WMS* self);
extern "C" void C_BaseEntity_SetSequence_WMS(C_WeaponX_WMS* self, s32 seq);
extern "C" void C_BaseEntity_BaseV87_WMS(void* self);
extern "C" u8 CWeaponX_HandleWeaponEvent_WMS(void* self, s32 eventId, void* payload);
extern "C" void CBaseAnimating_HandleEvent_WMS(void* self, CWeaponEvent_WMS* evt, s32 arg);
extern "C" void C_BaseAnimating_BaseV232_WMS(void* self, void* a2, void* a3, s32 a4, void* a5, void* a6, void* a7);
extern "C" void DroppedWeapon_ClearList_WMS(void* list);
extern "C" void CNPC_RegisterField_WMS(void* self, void* field);
extern "C" void CNPC_Marvin_InitBase_WMS(CNPC_Marvin_WMS* self);
extern "C" void CNPC_Marvin_PrecacheModel_WMS(const char* pszModel);
extern "C" void CNPC_Marvin_PostPrecache_WMS(CNPC_Marvin_WMS* self);
extern "C" void* CNPC_Titan_FindTarget_WMS(CNPC_Titan_WMS* self);
extern "C" void CNPC_Titan_OnTargetFound_WMS(CNPC_Titan_WMS* self, void* target);
extern "C" void CNPC_Titan_ResetTimer_WMS(CNPC_Titan_WMS* self, f32 val);
extern "C" void CNPC_SentryTurret_StopSound_WMS(CNPC_SentryTurret_WMS* self, const char* pszSound);
extern "C" void CAI_TestHull_BaseV134_WMS(CNPC_SentryTurret_WMS* self);

// @decomp va=0x140a5be60 symbol=C_WeaponX_SyncPredictedSlot status=cleaned name=C_WeaponX::vfunc_57 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_SyncPredictedSlot(C_WeaponX_WMS* self)
{
    C_BaseEntity_BaseV57_WMS(self);
    if (self->m_bPredicted && C_WeaponX_IsLocalCarried_WMS(self) && C_BaseEntity_GetModel_WMS(self))
    {
        if (self->m_nSavedEntIndex == self->m_nEntIndex)
            self->m_nActiveSlot = self->m_nSavedSlot;
    }
}

// @decomp va=0x140a5bec0 symbol=C_WeaponX_SetPredictedState status=cleaned name=C_WeaponX::vfunc_127 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_SetPredictedState(C_WeaponX_WMS* self, u8 bPredicted)
{
    self->m_bPredicted = bPredicted;
    if (bPredicted)
    {
        self->m_flPredictTime = g_pEngineClient_WMS->GetLastTimeStamp();
        if (self->m_nSavedEntIndex == self->m_nEntIndex)
        {
            C_BaseEntity_SetSequence_WMS(self, self->m_nSavedSlot);
            return;
        }
    }
    u8* ownerData = *(u8**)(self->m_pOwnerData + 0x80);
    C_BaseEntity_SetSequence_WMS(self, *(s32*)(ownerData + 0x1c));
}

// @decomp va=0x140a3b3e0 symbol=C_WeaponX_OnCloneRefresh status=cleaned name=C_WeaponX::vfunc_87 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_OnCloneRefresh(C_WeaponX_WMS* self)
{
    if (self->m_pWeaponClone)
    {
        C_BaseEntity_BaseV87_WMS(self->m_pWeaponClone);
        *(u8*)(self->m_pWeaponClone + 0x1300) = 1;
    }
    C_BaseEntity_BaseV87_WMS(self);
}

// @decomp va=0x14101f300 symbol=CWeaponX_HandleAnimEvent status=cleaned name=CWeaponX::vfunc_288 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_HandleAnimEvent(void* self, CWeaponEvent_WMS* evt, s32 arg)
{
    s32 id = (evt->m_nFlags & 0x400) ? *(u16*)((u8*)evt + 2) : evt->m_nEventId;
    if (!CWeaponX_HandleWeaponEvent_WMS(self, id, evt->m_pPayload))
        CBaseAnimating_HandleEvent_WMS(self, evt, arg);
}

// @decomp va=0x1409c9bf0 symbol=C_PredictedFirstPersonProxy_ForwardEvent status=cleaned name=C_PredictedFirstPersonProxy::vfunc_232 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PredictedFirstPersonProxy_ForwardEvent(
    C_PredProxyV_WMS* self,
    void* a2,
    void* a3,
    s32 a4,
    void* a5,
    void* a6,
    void* a7)
{
    if (a4 == 0x78 && self->CheckSkipEvent(0))
        return;
    C_BaseAnimating_BaseV232_WMS(self, a2, a3, a4, a5, a6, a7);
}

// @decomp va=0x140feb410 symbol=DroppedWeaponManager_ClearAll status=cleaned name=DroppedWeaponManager::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DroppedWeaponManager_ClearAll(u8* self)
{
    DroppedWeapon_ClearList_WMS(self + 0x18);
    DroppedWeapon_ClearList_WMS(self + 0x48);
}

// @decomp va=0x14102cd00 symbol=CNPC_Marvin_RegisterFields status=cleaned name=CNPC_Marvin::vfunc_417 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8 CNPC_Marvin_RegisterFields(u8* self)
{
    CNPC_RegisterField_WMS(self, self + 0x6790);
    CNPC_RegisterField_WMS(self, self + 0x6878);
    CNPC_RegisterField_WMS(self, self + 0x69b0);
    CNPC_RegisterField_WMS(self, self + 0x6a00);
    return 1;
}

// @decomp va=0x14102cd50 symbol=CNPC_Marvin_Precache status=cleaned name=CNPC_Marvin::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Marvin_Precache(CNPC_Marvin_WMS* self)
{
    CNPC_Marvin_InitBase_WMS(self);
    const char* name = self->m_pszModelName ? self->m_pszModelName : "";
    CNPC_Marvin_PrecacheModel_WMS(name);
    CNPC_Marvin_PostPrecache_WMS(self);
}

#pragma float_control(precise, on)
// @decomp va=0x14102ddb0 symbol=CNPC_Titan_OnStateEvent status=cleaned name=CNPC_Titan::vfunc_418 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Titan_OnStateEvent(CNPC_Titan_WMS* self, void* unused, s32 state)
{
    (void)unused;
    if (state == 6)
    {
        if (self->m_flShieldHealth > 0.0f)
        {
            void* target = CNPC_Titan_FindTarget_WMS(self);
            if (target)
                CNPC_Titan_OnTargetFound_WMS(self, target);
        }
    }
    else if (state == 3)
    {
        return;
    }
    CNPC_Titan_ResetTimer_WMS(self, 0.0f);
}
#pragma float_control(precise, off)

// @decomp va=0x14103cef0 symbol=CNPC_SentryTurret_UpdateOnRemove status=cleaned name=CNPC_SentryTurret::vfunc_134 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_SentryTurret_UpdateOnRemove(CNPC_SentryTurret_WMS* self)
{
    self->m_pThinkFunc = NULL;
    if (g_TurretSettings_WMS.m_nCount > 0)
    {
        u8* entry = g_TurretSettings_WMS.m_pEntries + (s64)self->m_nSettingsIndex * 0x1e10;
        if (self->m_bSoundA)
        {
            const char* sndA = (const char*)(entry + 0x1bcc);
            if (*sndA)
                CNPC_SentryTurret_StopSound_WMS(self, sndA);
        }
        if (self->m_bSoundB)
        {
            const char* sndB = (const char*)(entry + 0x1c1c);
            if (*sndB)
                CNPC_SentryTurret_StopSound_WMS(self, sndB);
        }
    }
    CAI_TestHull_BaseV134_WMS(self);
}
