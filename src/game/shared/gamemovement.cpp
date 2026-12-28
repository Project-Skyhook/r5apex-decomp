// Shared movement, window hint, wallrun curve, projectile, weapon, and particle initializer methods.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CGlobalVars_GM
{
    u8 pad_00[0x44];
    f32 interval_per_tick;      // +0x44
};

struct C_PredictedFirstPersonProxy_GM
{
    void* vtable0;              // +0x00
    void* pad_08;               // +0x08
    void* vtable1;              // +0x10
    void* vtable2;              // +0x18
    void* vtable3;              // +0x20
    void* vtable4;              // +0x28
    u8 pad_30[0x750];
    u8 m_bFlag780;              // +0x780
};

struct C_CrossbowBolt_GM
{
    u8 pad_00[0x2808];
    u8 m_bHasTicks;             // +0x2808
    u8 pad_2809[0x07];
    s32 m_nTick0;               // +0x2810
    u32 pad_2814;
    s32 m_nTick1;               // +0x2818
    u32 pad_281c;
    s32 m_nTick2;               // +0x2820
};

struct CCrossbowBolt_Server_GM
{
    u8 pad_00[0x338];
    u32 m_nSrcBounds[6];        // +0x338..+0x34c
    u8 pad_350[0x2158];
    u8 m_bHasTicks;             // +0x24a8
    u8 pad_24a9[0x07];
    s32 m_nTick0;               // +0x24b0
    u32 pad_24b4;
    s32 m_nTick1;               // +0x24b8
    u32 pad_24bc;
    s32 m_nTick2;               // +0x24c0
    u8 pad_24c4[0x34];
    u32 m_nSavedBounds[6];      // +0x24f8..+0x250c
};

struct C_WeaponX_GM
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void OnHandleChanged(s32 arg) = 0; // +0x20

    u8 pad_08[0x88];
    u16 m_uHandleSlot;          // +0x90
    u8 pad_92[0x36];
    u8* m_pOwnerData;           // +0xc8
    u8 pad_d0[0x1364];
    s32 m_nModIndex;            // +0x1434
    u8 pad_1438[0x244];
    f32 m_flSpreadTime;         // +0x167c
    u8 pad_1680;
    u8 m_uSpreadSeed;           // +0x1681
    u8 pad_1682[0x36];
    u8* m_pWeaponInfo;          // +0x16b8
    u8 pad_16c0[0x1144];
    u16 m_uStringOffset;        // +0x2804
    u8 pad_2806[0x27a];
    void* m_pSecondaryProxy;    // +0x2a80
};

struct CWeaponX_Server_GM
{
    u8 pad_00[0x1324];
    s32 m_nModIndex;            // +0x1324
    u8 pad_1328[0x280];
    u8* m_pWeaponInfo;          // +0x15a8
    u8 pad_15b0[0x11c4];
    u16 m_uStringOffset;        // +0x2774
    u8 pad_2776[0x1ce];
    s32 m_nDefaultAmmoType;     // +0x2944
};

struct KeyFieldOut_GM
{
    u64 m_qValue;               // +0x00
    u32 m_uPad08;               // +0x08
    u32 m_uType;                // +0x0c
};

struct IViewportSub_GM
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void SetVisible(bool bVisible) = 0; // +0x40
};

struct FullscreenViewport_GM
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
    virtual void v4c() = 0; virtual void v4d() = 0;
    virtual void SetHudActive(bool bActive) = 0; // +0x270
};

struct IParticleSystemQuery_GM
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0;
    virtual void ReleaseTraceData(void* pData, s64 count) = 0; // +0x68
    virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual s32 GetCollisionGroupFromName(const char* name) = 0; // +0xa0
};

struct CParticleSystemMgr_GM
{
    u8 pad_00[0x1a0];
    IParticleSystemQuery_GM* m_pQuery; // +0x1a0
};

struct C_OP_WorldTraceConstraint_GM
{
    u8 pad_00[0x70];
    s32 m_nCollisionMode;       // +0x70
};

struct CParticleTraceCtx_GM
{
    void* m_pTraceBuf;          // +0x00
    u64 m_nTraceCount;          // +0x08
};

struct CParticleCollection_GM
{
    u8 pad_00[0xa0];
    s32 m_nMaxParticles;        // +0xa0
};

struct ParticleOpParamsA_Src
{
    u32 f00; u32 f04; u32 f08; u32 f0c;
    u32 f10; u32 f14; u32 f18;
    u8 b1c; u8 b1d;
};

struct ParticleOpParamsA_Dst
{
    u8 pad_00[0x70];
    u32 f70; u32 f74; u32 f78; u32 f7c;
    u32 f80; u32 f84; u32 f88;
    u8 b8c; u8 b8d;
};

struct ParticleOpParamsB_Src
{
    u32 f00; u32 f04; u32 f08; u32 f0c;
    u32 f10; u32 f14;
    u8 b18;
};

struct ParticleOpParamsB_Dst
{
    u8 pad_00[0x70];
    u32 f70; u32 f74; u32 f78; u32 f7c;
    u32 f80; u32 f84;
    u8 b88;
};

struct C_INIT_PositionPlaceOnGround_GM
{
    u8 pad_00[0x80];
    char m_szCollisionGroup[128];// +0x80
    s32 m_nCollisionGroupNumber;// +0x100
    s32 m_nTraceMask;           // +0x104
    u8 pad_108;
    u8 m_bIncludeWater;         // +0x109
};

struct C_INIT_RandomFloat_GM
{
    u8 pad_00[0x78];
    f32 m_flMin;                // +0x78
    f32 m_flMax;                // +0x7c
    f32 m_flExponent;           // +0x80
    s32 m_nFieldOutput;         // +0x84
};

struct C_INIT_RandomAlpha_GM
{
    u8 pad_00[0x80];
    f32 m_flMin;                // +0x80
    f32 m_flMax;                // +0x84
    f32 m_flExponent;           // +0x88
};

struct C_INIT_RandomRotation_GM
{
    u8 pad_00[0x78];
    f32 m_flDegreesMin;         // +0x78
    f32 m_flDegreesMax;         // +0x7c
    f32 m_flDegrees;            // +0x80
    f32 m_flRadiansMin;         // +0x84
    f32 m_flRadiansMax;         // +0x88
    f32 m_flRadians;            // +0x8c
};

struct C_INIT_InitialRepulsionVelocity_GM
{
    u8 pad_00[0x78];
    s32 m_nCollisionGroupNumber;// +0x78
    u8 pad_7c[0x18];
    char m_szCollisionGroup[128];// +0x94
    u8 pad_114[0x04];
    s32 m_nControlPointNumber;  // +0x118
};

struct CNavHintEntity_GM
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
    virtual void v5c() = 0; virtual void v5d() = 0; virtual void v5e() = 0; virtual void v5f() = 0;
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
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v9a() = 0; virtual void v9b() = 0;
    virtual void v9c() = 0; virtual void v9d() = 0; virtual void v9e() = 0; virtual void v9f() = 0;
    virtual void va0() = 0; virtual void va1() = 0; virtual void va2() = 0; virtual void va3() = 0;
    virtual void va4() = 0; virtual void va5() = 0; virtual void va6() = 0; virtual void va7() = 0;
    virtual void va8() = 0; virtual void va9() = 0; virtual void vaa() = 0; virtual void vab() = 0;
    virtual void vac() = 0; virtual void vad() = 0; virtual void vae() = 0; virtual void vaf() = 0;
    virtual void vb0() = 0; virtual void vb1() = 0; virtual void vb2() = 0; virtual void vb3() = 0;
    virtual void vb4() = 0; virtual void vb5() = 0; virtual void vb6() = 0; virtual void vb7() = 0;
    virtual void vb8() = 0; virtual void vb9() = 0; virtual void vba() = 0; virtual void vbb() = 0;
    virtual void vbc() = 0; virtual void vbd() = 0; virtual void vbe() = 0; virtual void vbf() = 0;
    virtual void vc0() = 0; virtual void vc1() = 0; virtual void vc2() = 0; virtual void vc3() = 0;
    virtual void vc4() = 0; virtual void vc5() = 0; virtual void vc6() = 0; virtual void vc7() = 0;
    virtual void vc8() = 0; virtual void vc9() = 0; virtual void vca() = 0; virtual void vcb() = 0;
    virtual void vcc() = 0; virtual void vcd() = 0; virtual void vce() = 0; virtual void vcf() = 0;
    virtual void vd0() = 0; virtual void vd1() = 0; virtual void vd2() = 0; virtual void vd3() = 0;
    virtual void vd4() = 0; virtual void vd5() = 0; virtual void vd6() = 0; virtual void vd7() = 0;
    virtual void vd8() = 0; virtual void vd9() = 0; virtual void vda() = 0; virtual void vdb() = 0;
    virtual void vdc() = 0; virtual void vdd() = 0; virtual void vde() = 0;
    virtual void NetworkStateChanged_Flags(void* pVar) = 0; // +0x6f8

    u8 pad_08[0x228];
    u32 m_fEffects;             // +0x230
    u32 m_iEFlags;              // +0x234
    u8 pad_238[0x3a8];
    u32 m_debugOverlays;        // +0x5e0
};

struct ISaveRestore_GM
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
    virtual void ReadHScript(void* pSlot) = 0;  // +0x140
    virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0; virtual void v2c() = 0;
    virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0; virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void WriteHScript(void* pSlot) = 0; // +0x190
};

struct SaveRestoreFieldDesc_GM
{
    u8* pData;                  // +0x00
};

struct CNPC_SentryTurret_GM
{
    u8 pad_00[0x5b40];
    s32 m_nTurretTypeIdx;       // +0x5b40
};

struct TurretSettingsEntry_GM
{
    u8 pad_00[0x1a30];
    s32 m_nAmmoType;            // +0x1a30
    u8 pad_1a34[0x3dc];
}; // stride 0x1e10

extern "C" CGlobalVars_GM* g_pGlobalsClientGM;
extern "C" CGlobalVars_GM* g_pGlobalsServerGM;
extern "C" void* g_vtable_FPProxy_0[];
extern "C" void* g_vtable_FPProxy_1[];
extern "C" void* g_vtable_FPProxy_2[];
extern "C" void* g_vtable_FPProxy_3[];
extern "C" void* g_vtable_FPProxy_4[];
extern "C" s32 g_nGlobalSeedCounter;
extern "C" IViewportSub_GM* g_pViewportOverlay;
extern "C" CParticleSystemMgr_GM* g_pParticleSystemMgrGM;
extern "C" TurretSettingsEntry_GM* g_pTurretSettingsTable;

extern "C" void BaseEntity_ComputeRenderOrigin(void* self, Vector* outOrigin);
extern "C" Vector* FPProxy_GetOffset(void* self, Vector* outTmp);
extern "C" void FPProxy_BaseCtor(C_PredictedFirstPersonProxy_GM* self);
extern "C" void C_BaseGrenade_AdjustTicksClient(void* self, f32 dt);
extern "C" void CBaseGrenade_AdjustTicksServer(void* self, f32 dt);
extern "C" void CBaseGrenade_InitBoundsServer(void* self, s32 arg);
extern "C" void C_BaseAnimating_UpdateAttachments(void* self, void* a2, void* a3);
extern "C" f32 C_WeaponX_ComputeSpreadTime(C_WeaponX_GM* self);
extern "C" void C_WeaponX_FireEventInternal(void* self, s32 a2, void* a3, s32 a4, u32 a5, s32 a6, u8 a7, u8 a8, s32 a9);
extern "C" void* KeyValues_FindKeyGM(void* kv, const char* keyName, bool bCreate);
extern "C" void KeyValues_ReadFieldToOut(void* kv, KeyFieldOut_GM* outVal);
extern "C" void C_WeaponX_UpdateOwnerSlot(void* adjustedSelf, u16 slot);
extern "C" void BaseViewport_OnModeChanged(FullscreenViewport_GM* self, void* arg);
extern "C" void Particle_RandomFloat_InitNew(
    void* self, s32 attr, f32 minVal, f32 maxVal, f32 expVal,
    void* pParticles, s32 startP, s32 count, u8 bFlip, f32 extra);
extern "C" void Particle_RandomFloat_InitSingle(
    void* self, s32 attr, f32 minVal, f32 maxVal, f32 expVal,
    void* pParticles, s32 startP, s32 count, f32 extra);
extern "C" void CWindowHint_UpdateLinks(CNavHintEntity_GM* self);
extern "C" void CWallrunCurve_UpdateLinks(CNavHintEntity_GM* self);
extern "C" void CBaseEntity_DrawDebugOverlaysBase(CNavHintEntity_GM* self);
extern "C" void CWindowHint_DrawOverlay(CNavHintEntity_GM* self, s32 r, s32 g, s32 b, f32 duration);
extern "C" u8 CWeaponX_ShouldSuppressSoundFlag(void* self);
extern "C" void CWeaponX_EmitSoundWithFlag(void* self, void* a2, void* a3, bool bFlag);
extern "C" void CWeaponX_ProcessVectorInternal(void* self, void* a2, const Vector* pVec, void* a4, void* a5);
extern "C" void CNPC_Turret_BaseOnWeaponEquip(void* self, void* weapon);

// @decomp va=0x1409c92d0 symbol=C_PredictedFirstPersonProxy_GetRenderOrigin status=cleaned name=C_PredictedFirstPersonProxy::vfunc_46 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PredictedFirstPersonProxy_GetRenderOrigin(void* self, Vector* outOrigin)
{
    BaseEntity_ComputeRenderOrigin(self, outOrigin);
    Vector tmp;
    Vector* offset = FPProxy_GetOffset(self, &tmp);
    outOrigin->x += offset->x;
    outOrigin->y += offset->y;
    outOrigin->z += offset->z;
}

// @decomp va=0x1409cab80 symbol=C_PredictedFirstPersonProxy_Ctor status=cleaned name=C_PredictedFirstPersonProxy::C_PredictedFirstPersonProxy subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE C_PredictedFirstPersonProxy_GM* C_PredictedFirstPersonProxy_Ctor(C_PredictedFirstPersonProxy_GM* self)
{
    FPProxy_BaseCtor(self);
    self->m_bFlag780 = 1;
    self->vtable0 = g_vtable_FPProxy_0;
    self->vtable1 = g_vtable_FPProxy_1;
    self->vtable2 = g_vtable_FPProxy_2;
    self->vtable3 = g_vtable_FPProxy_3;
    self->vtable4 = g_vtable_FPProxy_4;
    return self;
}

// @decomp va=0x1409ff270 symbol=C_CrossbowBolt_ShiftTickCounters status=cleaned name=C_CrossbowBolt::vfunc_259 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_CrossbowBolt_ShiftTickCounters(C_CrossbowBolt_GM* self, f32 dt)
{
    if (self->m_bHasTicks)
    {
        s32 deltaTicks = (s32)(dt / g_pGlobalsClientGM->interval_per_tick + 0.5f);
        self->m_nTick0 += deltaTicks;
        self->m_nTick1 += deltaTicks;
        self->m_nTick2 += deltaTicks;
    }
    C_BaseGrenade_AdjustTicksClient(self, dt);
}

// @decomp va=0x140fc3f00 symbol=CCrossbowBolt_ShiftTickCounters status=cleaned name=CCrossbowBolt::vfunc_303 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CCrossbowBolt_ShiftTickCounters(CCrossbowBolt_Server_GM* self, f32 dt)
{
    if (self->m_bHasTicks)
    {
        s32 deltaTicks = (s32)(dt / g_pGlobalsServerGM->interval_per_tick + 0.5f);
        self->m_nTick0 += deltaTicks;
        self->m_nTick1 += deltaTicks;
        self->m_nTick2 += deltaTicks;
    }
    CBaseGrenade_AdjustTicksServer(self, dt);
}

// @decomp va=0x140fc4180 symbol=CCrossbowBolt_SaveCollisionBounds status=cleaned name=CCrossbowBolt::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CCrossbowBolt_SaveCollisionBounds(CCrossbowBolt_Server_GM* self)
{
    CBaseGrenade_InitBoundsServer(self, 0);
    self->m_nSavedBounds[0] = self->m_nSrcBounds[0];
    self->m_nSavedBounds[1] = self->m_nSrcBounds[1];
    self->m_nSavedBounds[2] = self->m_nSrcBounds[2];
    self->m_nSavedBounds[3] = self->m_nSrcBounds[3];
    self->m_nSavedBounds[4] = self->m_nSrcBounds[4];
    self->m_nSavedBounds[5] = self->m_nSrcBounds[5];
}

// @decomp va=0x140a3b420 symbol=C_WeaponX_UpdateAttachmentsProxy status=cleaned name=C_WeaponX::vfunc_46 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_UpdateAttachmentsProxy(C_WeaponX_GM* self, void* a2, void* a3)
{
    void* proxy = self->m_pSecondaryProxy;
    if (proxy)
    {
        C_BaseAnimating_UpdateAttachments(proxy, a2, a3);
    }
    C_BaseAnimating_UpdateAttachments(self, a2, a3);
}

// @decomp va=0x140a49df0 symbol=C_WeaponX_UpdateSpreadSeed status=cleaned name=C_WeaponX::UpdateSpreadSeed subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_UpdateSpreadSeed(C_WeaponX_GM* self)
{
    s32 n = g_nGlobalSeedCounter;
    self->m_uSpreadSeed = (u8)((n / 255) + n);
    self->m_flSpreadTime = C_WeaponX_ComputeSpreadTime(self);
}

// @decomp va=0x140a4e630 symbol=C_WeaponX_FireEventDefault status=cleaned name=C_WeaponX::FireEventDefault subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_FireEventDefault(void* self, void* a2, u32 a3)
{
    C_WeaponX_FireEventInternal(self, 0, a2, -1, a3, -1, 1, 0, 0);
}

// @decomp va=0x140a50d20 symbol=C_WeaponX_GetWeaponInfoKeyFieldClient status=cleaned name=C_WeaponX::GetWeaponInfoKeyFieldClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE KeyFieldOut_GM* C_WeaponX_GetWeaponInfoKeyFieldClient(
    C_WeaponX_GM* self,
    KeyFieldOut_GM* outVal,
    const char* keyName)
{
    u8* info = self->m_pWeaponInfo;
    outVal->m_uType = 0;
    outVal->m_qValue = 0;
    void* kv = KeyValues_FindKeyGM(*(void**)(info + 0x4560), keyName, false);
    if (kv)
    {
        KeyValues_ReadFieldToOut(kv, outVal);
    }
    return outVal;
}

// @decomp va=0x141013910 symbol=CWeaponX_GetWeaponInfoKeyFieldServer status=cleaned name=CWeaponX::GetWeaponInfoKeyFieldServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE KeyFieldOut_GM* CWeaponX_GetWeaponInfoKeyFieldServer(
    CWeaponX_Server_GM* self,
    KeyFieldOut_GM* outVal,
    const char* keyName)
{
    u8* info = self->m_pWeaponInfo;
    outVal->m_uType = 0;
    outVal->m_qValue = 0;
    void* kv = KeyValues_FindKeyGM(*(void**)(info + 0x4578), keyName, false);
    if (kv)
    {
        KeyValues_ReadFieldToOut(kv, outVal);
    }
    return outVal;
}

// @decomp va=0x140a50e50 symbol=C_WeaponX_GetModStringClient status=cleaned name=C_WeaponX::GetModStringClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char* C_WeaponX_GetModStringClient(C_WeaponX_GM* self)
{
    s32 modIdx = self->m_nModIndex;
    u8* info = self->m_pWeaponInfo;
    if (modIdx >= 0)
    {
        const char* modStr = (const char*)(info + ((s64)modIdx << 8) + 0x579d8);
        if (modStr[0] != '\0')
            return modStr;
    }
    return (const char*)(info + self->m_uStringOffset + 0x6e4);
}

// @decomp va=0x141013a20 symbol=CWeaponX_GetModStringServer status=cleaned name=CWeaponX::GetModStringServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char* CWeaponX_GetModStringServer(CWeaponX_Server_GM* self)
{
    s32 modIdx = self->m_nModIndex;
    u8* info = self->m_pWeaponInfo;
    if (modIdx >= 0)
    {
        const char* modStr = (const char*)(info + ((s64)modIdx << 8) + 0x570a4);
        if (modStr[0] != '\0')
            return modStr;
    }
    return (const char*)(info + self->m_uStringOffset + 0x6f8);
}

// @decomp va=0x140a5bb40 symbol=C_WeaponX_SyncOwnerSlot status=cleaned name=C_WeaponX::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_SyncOwnerSlot(C_WeaponX_GM* self)
{
    u16 slot = *(u16*)(self->m_pOwnerData + 0x60);
    self->m_uHandleSlot = slot;
    C_WeaponX_UpdateOwnerSlot((u8*)self - 0x18, slot);
    self->OnHandleChanged(0);
}

// @decomp va=0x140a6d2b0 symbol=FullscreenViewport_OnModeChanged status=cleaned name=FullscreenViewport::vfunc_94 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FullscreenViewport_OnModeChanged(FullscreenViewport_GM* self, void* arg)
{
    g_pViewportOverlay->SetVisible(false);
    self->SetHudActive(false);
    BaseViewport_OnModeChanged(self, arg);
}

// @decomp va=0x140aaa150 symbol=C_OP_WorldTraceConstraint_ReleaseContext status=cleaned name=C_OP_WorldTraceConstraint::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_OP_WorldTraceConstraint_ReleaseContext(
    C_OP_WorldTraceConstraint_GM* self,
    CParticleCollection_GM* pParticles,
    CParticleTraceCtx_GM* pCtx)
{
    if (self->m_nCollisionMode == 0)
    {
        void* buf = pCtx->m_pTraceBuf;
        pCtx->m_nTraceCount = 0;
        if (buf)
        {
            g_pParticleSystemMgrGM->m_pQuery->ReleaseTraceData(buf, pParticles->m_nMaxParticles);
            pCtx->m_pTraceBuf = NULL;
        }
    }
}

// @decomp va=0x140aac650 symbol=CParticleOpDef_CopyParamsA status=cleaned name=CParticleOperatorDefinition::CopyParamsA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyParamsA(void* self, ParticleOpParamsA_Dst* dst, const ParticleOpParamsA_Src* src)
{
    (void)self;
    dst->f70 = src->f00;
    dst->f74 = src->f04;
    dst->f78 = src->f08;
    dst->f7c = src->f0c;
    dst->f80 = src->f10;
    dst->f84 = src->f14;
    dst->f88 = src->f18;
    dst->b8c = src->b1c;
    dst->b8d = src->b1d;
}

// @decomp va=0x140aac910 symbol=CParticleOpDef_CopyParamsB status=cleaned name=CParticleOperatorDefinition::CopyParamsB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyParamsB(void* self, ParticleOpParamsB_Dst* dst, const ParticleOpParamsB_Src* src)
{
    (void)self;
    dst->f70 = src->f00;
    dst->f74 = src->f04;
    dst->f78 = src->f08;
    dst->f7c = src->f0c;
    dst->f80 = src->f10;
    dst->f84 = src->f14;
    dst->b88 = src->b18;
}

// @decomp va=0x140ab3dd0 symbol=C_INIT_PositionPlaceOnGround_InitializeParams status=cleaned name=C_INIT_PositionPlaceOnGround::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_PositionPlaceOnGround_InitializeParams(C_INIT_PositionPlaceOnGround_GM* self)
{
    self->m_nCollisionGroupNumber =
        g_pParticleSystemMgrGM->m_pQuery->GetCollisionGroupFromName(self->m_szCollisionGroup);
    self->m_nTraceMask = !self->m_bIncludeWater ? 0x640400b : 0x640403b;
}

// @decomp va=0x140ab4fe0 symbol=C_INIT_RandomLifeTime_InitNewParticles status=cleaned name=C_INIT_RandomLifeTime::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomLifeTime_InitNewParticles(
    C_INIT_RandomFloat_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitNew(self, 1, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0, 0.0f);
}

// @decomp va=0x140ab5030 symbol=C_INIT_RandomLifeTime_InitSingleParticle status=cleaned name=C_INIT_RandomLifeTime::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomLifeTime_InitSingleParticle(
    C_INIT_RandomFloat_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitSingle(self, 1, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0.0f);
}

// @decomp va=0x140ab5090 symbol=C_INIT_RandomScalar_InitNewParticles status=cleaned name=C_INIT_RandomScalar::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomScalar_InitNewParticles(
    C_INIT_RandomFloat_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitNew(self, self->m_nFieldOutput, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0, 0.0f);
}

// @decomp va=0x140ab50e0 symbol=C_INIT_RandomScalar_InitSingleParticle status=cleaned name=C_INIT_RandomScalar::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomScalar_InitSingleParticle(
    C_INIT_RandomFloat_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitSingle(self, self->m_nFieldOutput, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0.0f);
}

// @decomp va=0x140ab55a0 symbol=C_INIT_RandomAlpha_InitNewParticles status=cleaned name=C_INIT_RandomAlpha::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomAlpha_InitNewParticles(
    C_INIT_RandomAlpha_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitNew(self, 7, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0, 0.0f);
}

// @decomp va=0x140ab55f0 symbol=C_INIT_RandomAlpha_InitSingleParticle status=cleaned name=C_INIT_RandomAlpha::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomAlpha_InitSingleParticle(
    C_INIT_RandomAlpha_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitSingle(self, 7, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0.0f);
}

// @decomp va=0x140ab5660 symbol=C_INIT_RandomRotation_InitializeParams status=cleaned name=C_INIT_RandomRotation::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomRotation_InitializeParams(C_INIT_RandomRotation_GM* self)
{
    const f64 kDegToRad = 0.017453292519943295;
    self->m_flRadians = (f32)(self->m_flDegrees * kDegToRad);
    self->m_flRadiansMin = (f32)(self->m_flDegreesMin * kDegToRad);
    self->m_flRadiansMax = (f32)(self->m_flDegreesMax * kDegToRad);
}

// @decomp va=0x140ab6db0 symbol=C_INIT_RandomTrailLength_InitNewParticles status=cleaned name=C_INIT_RandomTrailLength::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomTrailLength_InitNewParticles(
    C_INIT_RandomFloat_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitNew(self, 10, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0, 0.0f);
}

// @decomp va=0x140ab6e00 symbol=C_INIT_RandomTrailLength_InitSingleParticle status=cleaned name=C_INIT_RandomTrailLength::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomTrailLength_InitSingleParticle(
    C_INIT_RandomFloat_GM* self,
    void* pParticles,
    s32 startP,
    s32 count)
{
    Particle_RandomFloat_InitSingle(self, 10, self->m_flMin, self->m_flMax, self->m_flExponent, pParticles, startP, count, 0.0f);
}

// @decomp va=0x140abae80 symbol=C_INIT_InitialRepulsionVelocity_InitializeParams status=cleaned name=C_INIT_InitialRepulsionVelocity::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_InitialRepulsionVelocity_InitializeParams(C_INIT_InitialRepulsionVelocity_GM* self)
{
    self->m_nCollisionGroupNumber =
        g_pParticleSystemMgrGM->m_pQuery->GetCollisionGroupFromName(self->m_szCollisionGroup);
    s32 cp = self->m_nControlPointNumber;
    if (cp > 63)
        cp = 63;
    self->m_nControlPointNumber = (cp > 0) ? cp : 0;
}

// @decomp va=0x140f94130 symbol=CWindowHint_Activate status=cleaned name=CWindowHint::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWindowHint_Activate(CNavHintEntity_GM* self)
{
    u32 newFlags = self->m_iEFlags | 0x20000u;
    if (self->m_iEFlags != newFlags)
    {
        self->NetworkStateChanged_Flags(&self->m_iEFlags);
        self->m_iEFlags = newFlags;
    }
    self->m_fEffects |= 0x40000u;
    CWindowHint_UpdateLinks(self);
}

// @decomp va=0x140f94430 symbol=CWindowHint_DrawDebugGeometryOverlays status=cleaned name=CWindowHint::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWindowHint_DrawDebugGeometryOverlays(CNavHintEntity_GM* self)
{
    CBaseEntity_DrawDebugOverlaysBase(self);
    if (self->m_debugOverlays & 4)
    {
        CWindowHint_DrawOverlay(self, 255, 255, 255, 0.0f);
    }
}

// @decomp va=0x140f95fc0 symbol=CWallrunCurve_Activate status=cleaned name=CWallrunCurve::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWallrunCurve_Activate(CNavHintEntity_GM* self)
{
    u32 newFlags = self->m_iEFlags | 0x20000u;
    if (self->m_iEFlags != newFlags)
    {
        self->NetworkStateChanged_Flags(&self->m_iEFlags);
        self->m_iEFlags = newFlags;
    }
    self->m_fEffects |= 0x40000u;
    CWallrunCurve_UpdateLinks(self);
}

// @decomp va=0x140feb450 symbol=weaponScriptCB_HSCRIPTSaveRestoreOps_Save status=cleaned name=weaponScriptCB_HSCRIPTSaveRestoreOps::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void weaponScriptCB_HSCRIPTSaveRestoreOps_Save(
    void* self,
    SaveRestoreFieldDesc_GM* pFieldInfo,
    ISaveRestore_GM* pSave)
{
    (void)self;
    u8* ptr = pFieldInfo->pData;
    for (s32 i = 0; i < 45; i++)
    {
        pSave->WriteHScript(ptr);
        ptr += 8;
    }
}

// @decomp va=0x140feb4a0 symbol=weaponScriptCB_HSCRIPTSaveRestoreOps_Restore status=cleaned name=weaponScriptCB_HSCRIPTSaveRestoreOps::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void weaponScriptCB_HSCRIPTSaveRestoreOps_Restore(
    void* self,
    SaveRestoreFieldDesc_GM* pFieldInfo,
    ISaveRestore_GM* pRestore)
{
    (void)self;
    u8* ptr = pFieldInfo->pData;
    for (s32 i = 0; i < 45; i++)
    {
        pRestore->ReadHScript(ptr);
        ptr += 8;
    }
}

// @decomp va=0x141010570 symbol=CWeaponX_PlayWeaponSoundAutoFlag status=cleaned name=CWeaponX::PlayWeaponSoundAutoFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_PlayWeaponSoundAutoFlag(void* self, void* a2, void* a3)
{
    bool flag = (CWeaponX_ShouldSuppressSoundFlag(self) == 0);
    CWeaponX_EmitSoundWithFlag(self, a2, a3, flag);
}

// @decomp va=0x14101f240 symbol=CWeaponX_ForwardVectorArg status=cleaned name=CWeaponX::ForwardVectorArg subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_ForwardVectorArg(void* self, void* a2, const Vector* pVec, void* a4, void* a5)
{
    Vector v;
    v.x = pVec->x;
    v.y = pVec->y;
    v.z = pVec->z;
    CWeaponX_ProcessVectorInternal(self, a2, &v, a4, a5);
}

// @decomp va=0x14103a870 symbol=CNPC_SentryTurret_OnWeaponEquip status=cleaned name=CNPC_SentryTurret::vfunc_474 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_SentryTurret_OnWeaponEquip(CNPC_SentryTurret_GM* self, CWeaponX_Server_GM* weapon)
{
    CNPC_Turret_BaseOnWeaponEquip(self, weapon);
    if (weapon)
    {
        weapon->m_nDefaultAmmoType = g_pTurretSettingsTable[self->m_nTurretTypeIdx].m_nAmmoType;
    }
}
