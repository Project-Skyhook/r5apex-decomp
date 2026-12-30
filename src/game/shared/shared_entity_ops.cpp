// Shared viewport panels, point push, weapon trace, and combat state query helpers.

#include "tier0/platform.h"

struct CGlobalVars_SEO
{
    u8 pad_00[0x10];
    f32 m_flCurTime;            // +0x10
};

#define VTABLE_PAD_16_SEO(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IVguiSurface_SEO
{
    VTABLE_PAD_16_SEO(s0_) VTABLE_PAD_16_SEO(s1_) VTABLE_PAD_16_SEO(s2_)
    virtual void s3_0() = 0; virtual void s3_1() = 0; virtual void s3_2() = 0; virtual void s3_3() = 0;
    virtual void s3_4() = 0;
    virtual void GetScreenSize(s32* wide, s32* tall) = 0; // +0x1a8 (slot 53)
};

struct IViewportPanel_SEO
{
    VTABLE_PAD_16_SEO(v0_) VTABLE_PAD_16_SEO(v1_) VTABLE_PAD_16_SEO(v2_)
    virtual void SetParentPanel(void* parent) = 0; // +0x180 (slot 48)
};

struct IViewportHud_SEO
{
    VTABLE_PAD_16_SEO(h0_) VTABLE_PAD_16_SEO(h1_) VTABLE_PAD_16_SEO(h2_) VTABLE_PAD_16_SEO(h3_)
    VTABLE_PAD_16_SEO(h4_) VTABLE_PAD_16_SEO(h5_) VTABLE_PAD_16_SEO(h6_) VTABLE_PAD_16_SEO(h7_)
    virtual void h8_0() = 0; virtual void h8_1() = 0; virtual void h8_2() = 0; virtual void h8_3() = 0;
    virtual void h8_4() = 0; virtual void h8_5() = 0; virtual void h8_6() = 0; virtual void h8_7() = 0;
    virtual void h8_8() = 0; virtual void h8_9() = 0; virtual void h8_a() = 0; virtual void h8_b() = 0;
    virtual void h8_c() = 0;
    virtual void SetHudVisible(u8 bVisible) = 0; // +0x468 (slot 141)

    u8 pad_08[0x274];
    u32 m_uLastThinkTime;       // +0x27c
    u8 pad_280[0x88];
    s32 m_nActiveCount;         // +0x308
};

struct CFullscreenViewport_SEO
{
    u8 pad_00[0x2e8];
    IViewportPanel_SEO* m_pBackGround; // +0x2e8
    u8 pad_2f0[0x58];
    u8 m_bHasParent;            // +0x348
    u8 pad_349[0x1f];
    IViewportHud_SEO* m_pHud;   // +0x368
};

struct CPortal_PointPush_SEO
{
    u8 pad_00[0x38];
    void* m_pThinkFunc;         // +0x38
    u8 pad_40[0xad0];
    u8 m_bEnabled;              // +0xb10
};

struct IClientStateOwner_SEO
{
    VTABLE_PAD_16_SEO(c0_) VTABLE_PAD_16_SEO(c1_) VTABLE_PAD_16_SEO(c2_) VTABLE_PAD_16_SEO(c3_)
    VTABLE_PAD_16_SEO(c4_) VTABLE_PAD_16_SEO(c5_) VTABLE_PAD_16_SEO(c6_) VTABLE_PAD_16_SEO(c7_)
    VTABLE_PAD_16_SEO(c8_) VTABLE_PAD_16_SEO(c9_) VTABLE_PAD_16_SEO(ca_) VTABLE_PAD_16_SEO(cb_)
    virtual void cc_0() = 0;
    virtual void* GetCombatState() = 0; // +0x608 (slot 193)
};

struct IServerStateOwner_SEO
{
    VTABLE_PAD_16_SEO(sv0_) VTABLE_PAD_16_SEO(sv1_) VTABLE_PAD_16_SEO(sv2_) VTABLE_PAD_16_SEO(sv3_)
    virtual void sv4_0() = 0; virtual void sv4_1() = 0; virtual void sv4_2() = 0; virtual void sv4_3() = 0;
    virtual void sv4_4() = 0; virtual void sv4_5() = 0; virtual void sv4_6() = 0; virtual void sv4_7() = 0;
    virtual void sv4_8() = 0; virtual void sv4_9() = 0;
    virtual void* GetCombatState() = 0; // +0x250 (slot 74)
};

struct CTraceResult_SEO
{
    u8 pad_00[0x30];
    f32 m_flFraction;           // +0x30
    u8 pad_34[0x14c];
};                              // sizeof = 0x180

extern "C" IVguiSurface_SEO* g_pVguiSurface_SEO;
extern "C" CGlobalVars_SEO* g_pServerGlobals_SEO_14D4EC368;
extern "C" CGlobalVars_SEO* g_pClientGlobals_SEO_14171F448;

extern "C" void VguiPanel_SetBounds_SEO(void* self, s32 x, s32 y, s32 w, s32 h);
extern "C" void VguiFrame_PerformLayout_SEO(void* self);
extern "C" u8 Hud_ShouldUpdate_SEO(IViewportHud_SEO* hud);
extern "C" void Hud_SetActiveA_SEO(IViewportHud_SEO* hud, u8 bActive);
extern "C" void Hud_SetActiveB_SEO(IViewportHud_SEO* hud, u8 bActive);
extern "C" void Hud_UpdateFrame_SEO(IViewportHud_SEO* hud);
extern "C" void VguiBase_SetParent_SEO(CFullscreenViewport_SEO* self, void* parent);
extern "C" void VguiBase_SetVisible_SEO(CFullscreenViewport_SEO* self, u8 bVisible);
extern "C" void CPortal_PointPush_PushThink_SEO();
extern "C" void CBaseEntity_SetNextThink_SEO(void* self, f32 flTime, const char* pszContext);
extern "C" void Script_RaiseError_SEO(const char* fmt, ...);
extern "C" f32 Weapon_ComputeClipCount_Client_1409F5F60(void* state, void* target);
extern "C" f32 TargetingTime_1409F60A0(void* state, void* target);
extern "C" f32 Weapon_ComputeClipCount_Server_140FB88E0(void* state, void* target);
extern "C" f32 TargetingTime_140FB8A20(void* state, void* target);
extern "C" float TraceVertical_1408AF220(void* pObj, f32 flStart, f32 flEnd, CTraceResult_SEO* pTrace);
extern "C" float TraceVertical_140C427D0(void* pObj, f32 flStart, f32 flEnd, CTraceResult_SEO* pTrace);
extern "C" void MissileImpact_140A54400(void* self, void* a2, s32 a3, void* a4, s32 a5);
extern "C" void MissileImpact_141017800(void* self, void* a2, s32 a3, void* a4, s32 a5);

// @decomp va=0x140a6bdd0 symbol=CBackGroundPanel_PerformLayout status=cleaned name=CBaseViewport::CBackGroundPanel::vfunc_139 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CBackGroundPanel_PerformLayout(void* self)
{
    s32 wide;
    s32 tall;
    g_pVguiSurface_SEO->GetScreenSize(&wide, &tall);
    VguiPanel_SetBounds_SEO(self, 0, 0, wide, tall);
    VguiFrame_PerformLayout_SEO(self);
}

// @decomp va=0x140a6cf50 symbol=FullscreenViewport_OnThink status=cleaned name=FullscreenViewport::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FullscreenViewport_OnThink(CFullscreenViewport_SEO* self)
{
    IViewportHud_SEO* hud = self->m_pHud;
    hud->m_uLastThinkTime = *(u32*)&g_pClientGlobals_SEO_14171F448->m_flCurTime;
    if (Hud_ShouldUpdate_SEO(hud) && hud->m_nActiveCount != 0)
    {
        Hud_SetActiveA_SEO(hud, 1);
        Hud_SetActiveB_SEO(hud, 1);
        Hud_UpdateFrame_SEO(hud);
    }
    Hud_SetActiveA_SEO(hud, 0);
    Hud_SetActiveB_SEO(hud, 0);
}

// @decomp va=0x140a6d130 symbol=FullscreenViewport_SetParent status=cleaned name=FullscreenViewport::vfunc_48 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FullscreenViewport_SetParent(CFullscreenViewport_SEO* self, void* parent)
{
    VguiBase_SetParent_SEO(self, parent);
    VguiBase_SetVisible_SEO(self, 1);
    self->m_pBackGround->SetParentPanel(parent);
    self->m_pHud->SetHudVisible(1);
    self->m_bHasParent = (parent != NULL);
}

// @decomp va=0x140f822e0 symbol=CPortal_PointPush_Activate status=cleaned name=CPortal_PointPush::vfunc_29 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPortal_PointPush_Activate(CPortal_PointPush_SEO* self)
{
    if (self->m_bEnabled)
    {
        self->m_pThinkFunc = (void*)&CPortal_PointPush_PushThink_SEO;
        CBaseEntity_SetNextThink_SEO(self, g_pServerGlobals_SEO_14D4EC368->m_flCurTime + 0.05f, NULL);
    }
}

#pragma float_control(precise, on)
template <float (*Run)(void*, f32, f32, CTraceResult_SEO*), void (*OnClear)(void*, void*, s32, void*, s32)>
static __forceinline void WeaponTrace_CheckClear_SEO(u8* self, void* a2, s32 a3, void* a4, s32 a5)
{
    CTraceResult_SEO tr;
    f32 t = *(f32*)(self + 0x18);
    Run(self + 0x10, t, t + 100.0f, &tr);
    if (tr.m_flFraction == 1.0f)
        OnClear(self, a2, a3, a4, a5);
}

// @decomp va=0x140a546e0 symbol=ClientWeaponTrace_CheckClear status=cleaned name=ClientWeaponTrace_CheckClear subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeaponTrace_CheckClear(u8* self, void* a2, s32 a3, void* a4, s32 a5)
{
    WeaponTrace_CheckClear_SEO<TraceVertical_1408AF220, MissileImpact_140A54400>(self, a2, a3, a4, a5);
}

// @decomp va=0x141017b00 symbol=ServerWeaponTrace_CheckClear status=cleaned name=ServerWeaponTrace_CheckClear subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeaponTrace_CheckClear(u8* self, void* a2, s32 a3, void* a4, s32 a5)
{
    WeaponTrace_CheckClear_SEO<TraceVertical_140C427D0, MissileImpact_141017800>(self, a2, a3, a4, a5);
}
#pragma float_control(precise, off)

template <f32 (*Evaluate)(void*, void*)>
static __forceinline f32 ClientCombatState_Eval_SEO(IClientStateOwner_SEO* ent, void* target, const char* msgNoEnt, const char* msgNotWeapon, const char* msgNoTarget)
{
    if (!ent)
    {
        Script_RaiseError_SEO(msgNoEnt);
        return 1.0f;
    }
    void* state = ent->GetCombatState();
    if (!state)
    {
        Script_RaiseError_SEO(msgNotWeapon);
        return 1.0f;
    }
    if (!target)
    {
        Script_RaiseError_SEO(msgNoTarget);
        return 1.0f;
    }
    return Evaluate(state, target);
}

template <f32 (*Evaluate)(void*, void*)>
static __forceinline f32 ServerCombatState_Eval_SEO(IServerStateOwner_SEO* ent, void* target, const char* msgNoEnt, const char* msgNotWeapon, const char* msgNoTarget)
{
    if (!ent)
    {
        Script_RaiseError_SEO(msgNoEnt);
        return 1.0f;
    }
    void* state = ent->GetCombatState();
    if (!state)
    {
        Script_RaiseError_SEO(msgNotWeapon);
        return 1.0f;
    }
    if (!target)
    {
        Script_RaiseError_SEO(msgNoTarget);
        return 1.0f;
    }
    return Evaluate(state, target);
}

// @decomp va=0x1409f2e90 symbol=ClientCombatState_EvalA status=cleaned name=ClientCombatState_EvalA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ClientCombatState_EvalA(IClientStateOwner_SEO* ent, void* target)
{
    return ClientCombatState_Eval_SEO<Weapon_ComputeClipCount_Client_1409F5F60>(
        ent,
        target,
        "SmartAmmo_GetTargetMaxLocks: Weapon given is not an entity\n",
        "SmartAmmo_GetTargetMaxLocks: Weapon given is not a WeaponX\n",
        "SmartAmmo_GetTargetMaxLocks: Target given is not an entity\n");
}

// @decomp va=0x1409f35d0 symbol=ClientCombatState_EvalB status=cleaned name=ClientCombatState_EvalB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ClientCombatState_EvalB(IClientStateOwner_SEO* ent, void* target)
{
    return ClientCombatState_Eval_SEO<TargetingTime_1409F60A0>(
        ent,
        target,
        "SmartAmmo_GetTargetingTime: Weapon given is not an entity\n",
        "SmartAmmo_GetTargetingTime: Weapon given is not a WeaponX\n",
        "SmartAmmo_GetTargetingTimeRange: Target given is not an entity\n");
}

// @decomp va=0x140fb5870 symbol=ServerCombatState_EvalA status=cleaned name=ServerCombatState_EvalA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ServerCombatState_EvalA(IServerStateOwner_SEO* ent, void* target)
{
    return ServerCombatState_Eval_SEO<Weapon_ComputeClipCount_Server_140FB88E0>(
        ent,
        target,
        "SmartAmmo_GetTargetMaxLocks: Weapon given is not an entity\n",
        "SmartAmmo_GetTargetMaxLocks: Weapon given is not a WeaponX\n",
        "SmartAmmo_GetTargetMaxLocks: Target given is not an entity\n");
}

// @decomp va=0x140fb5fd0 symbol=ServerCombatState_EvalB status=cleaned name=ServerCombatState_EvalB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ServerCombatState_EvalB(IServerStateOwner_SEO* ent, void* target)
{
    return ServerCombatState_Eval_SEO<TargetingTime_140FB8A20>(
        ent,
        target,
        "SmartAmmo_GetTargetingTime: Weapon given is not an entity\n",
        "SmartAmmo_GetTargetingTime: Weapon given is not a WeaponX\n",
        "SmartAmmo_GetTargetingTimeRange: Target given is not an entity\n");
}
