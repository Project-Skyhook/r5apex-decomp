// Shared weapon and combat particle operator definitions, initializers, and debug renderers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"
#include <math.h>

struct IParticleOpAttr_WPO
{
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual u32 GetWrittenAttributesMask() = 0; // +0x38 (slot 7)
};

#define VTABLE_PAD_16_WPO(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IParticleRotInit_WPO
{
    VTABLE_PAD_16_WPO(r0_) VTABLE_PAD_16_WPO(r1_) VTABLE_PAD_16_WPO(r2_)
    virtual void r3_0() = 0;
    virtual s32 GetRotationAttribute() = 0; // +0x188 (slot 49)

    u8 pad_08[0x7c];
    f32 m_flDegreesMin;         // +0x84
    f32 m_flDegreesMax;         // +0x88
    f32 m_flPad8c;              // +0x8c
    f32 m_flExponent;           // +0x90
    u8 m_bRandomlyFlip;         // +0x94
};

struct CParticleCollection_WPO
{
    u8 pad_00[0x50];
    f32 m_flCurTime;            // +0x50
};

struct CMatrix3x4_WPO
{
    f32 m[3][4];
};

struct Color32_WPO
{
    u8 r, g, b, a;
};

struct C_INIT_RingWave_WPO
{
    u8 pad_00[0x78];
    s32 m_nControlPointNumber;  // +0x78
    f32 m_flParticlesPerOrbit;  // +0x7c
    f32 m_flPad80;              // +0x80
    f32 m_flInitialRadius;      // +0x84
    f32 m_flThickness;          // +0x88
    u8 pad_8c[0x18];
    s32 m_nOverrideCP;          // +0xa4
    s32 m_nOverrideCP2;         // +0xa8
};

struct C_INIT_CreateInEpitrochoid_WPO
{
    u8 pad_00[0x78];
    s32 m_nComponent1;          // +0x78
    s32 m_nComponent2;          // +0x7c
    s32 m_nControlPointNumber;  // +0x80
    s32 m_nScaleCP;             // +0x84
    f32 m_flParticleDensity;    // +0x88
};

struct C_INIT_CreateWithinSphere_WPO
{
    u8 pad_00[0x78];
    f32 m_fRadiusMin;           // +0x78
    f32 m_fRadiusMax;           // +0x7c
    Vector m_vecDistanceBias;   // +0x80
    Vector m_vecDistanceBiasAbs;// +0x8c
    s32 m_nControlPointNumber;  // +0x98
    s32 m_nScaleCP;             // +0x9c
    u8 pad_a0[0x0d];
    u8 m_bHasAbsBias;           // +0xad
    u8 m_bPadAe;                // +0xae
    u8 m_bHasDistBias;          // +0xaf
};

struct C_INIT_CreateWithinBox_WPO
{
    u8 pad_00[0x78];
    Vector m_vecMin;            // +0x78
    Vector m_vecMax;            // +0x84
    s32 m_nControlPointNumber;  // +0x90
};

struct C_INIT_VelocityRandom_WPO
{
    u8 pad_00[0x78];
    s32 m_nControlPointNumber;  // +0x78
    f32 m_fSpeedMin;            // +0x7c
    f32 m_fSpeedMax;            // +0x80
    Vector m_LocalCoordinateSystemSpeedMin; // +0x84
    Vector m_LocalCoordinateSystemSpeedMax; // +0x90
    u8 m_bHasLocalSpeed;        // +0x9c
};

struct C_INIT_ColorLitPerParticle_WPO
{
    u8 pad_00[0x78];
    f32 m_flColorMin[3];        // +0x78
    f32 m_flColorMax[3];        // +0x84
    u8 m_ColorMin[4];           // +0x90
    u8 m_ColorMax[4];           // +0x94
};

struct C_INIT_CreateAlongPath_WPO
{
    u8 pad_00[0x7c];
    s32 m_nStartCP;             // +0x7c
    s32 m_nEndCP;               // +0x80
};

struct C_INIT_CreateInHierarchy_WPO
{
    u8 pad_00[0x8c];
    s32 m_nStartCP;             // +0x8c
    s32 m_nEndCP;               // +0x90
    u8 m_bAllChildren;          // +0x94
    u8 pad_95[0x03];
    Vector m_vecDistanceBias;   // +0x98
    Vector m_vecDistanceBiasAbs;// +0xa4
    u8 m_bHasDistBias;          // +0xb0
    u8 m_bHasAbsBias;           // +0xb1
};

extern "C" void* g_OpVtbl_WPO[16];
extern "C" Vector g_vecZero_WPO;
extern "C" Vector g_angZero_WPO;

extern "C" void Particle_GetCPTransform_WPO(CParticleCollection_WPO* pParticles, s32 nCP, f32 flTime, CMatrix3x4_WPO* pMat);
extern "C" void Particle_GetCPPos_WPO(CParticleCollection_WPO* pParticles, s32 nCP, f32 flTime, Vector* pOut);
extern "C" void MatrixAngles_WPO(const CMatrix3x4_WPO* pMat, Vector* pAngles);
extern "C" void AngleMatrix_WPO(const Vector* pAngles, CMatrix3x4_WPO* pMat);
extern "C" void RenderWireframeBox_WPO(const CMatrix3x4_WPO* pMat, const Vector* pMin, const Vector* pMax, Color32_WPO col, bool bZBuf);
extern "C" void RenderWireframeSphere_WPO(const Vector* pCenter, f32 flRadius, s32 nTheta, s32 nPhi, Color32_WPO col, bool bZBuf);
extern "C" void InitRandomScalar_WPO(void* pOp, s32 nAttr, f32 flMin, f32 flMax, f32 flExp, CParticleCollection_WPO* pParticles, s32 nStart, s32 nCount, bool bFlip, f32 flOffset);

static __forceinline s32 ClampCP_WPO(s32 x, s32 lo, s32 hi)
{
    s32 t = (x > hi) ? hi : x;
    return (t > lo) ? t : lo;
}

static __forceinline u32 RemapWrittenAttrMask_WPO(u32 m)
{
    u32 out = (m & 0x05u) ? 0x02u : 0u;
    if (m & 0x102u)
        out |= 0x04u;
    if (m & 0x101030u)
        out |= 0x10u;
    if (m & 0x1800408u)
        out |= 0x20u;
    if (m & 0x100c0u)
        out |= 0x40u;
    if (m & 0x2200u)
        out |= 0x80u;
    if (m & 0xc000u)
        out |= 0x100u;
    if (m & 0x280000u)
        out |= 0x200u;
    return out;
}

template <size_t N>
static __forceinline u32 QueryDefMask_WPO()
{
    struct DummyOp
    {
        void* vtbl;
        u8 pad[N - 8];
    };
    DummyOp tmp;
    tmp.vtbl = g_OpVtbl_WPO;
    typedef u32 (*GetMaskFn)(void*);
    GetMaskFn fn = (GetMaskFn)g_OpVtbl_WPO[7];
    return RemapWrittenAttrMask_WPO(fn(&tmp));
}

// @decomp va=0x140ab40a0 symbol=C_INIT_VelocityRandom_InitParams_140ab40a0 status=cleaned name=C_INIT_VelocityRandom::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_VelocityRandom_InitParams_140ab40a0(C_INIT_VelocityRandom_WPO* self)
{
    self->m_nControlPointNumber = ClampCP_WPO(self->m_nControlPointNumber, 0, 63);
    self->m_bHasLocalSpeed = (
        g_vecZero_WPO.x != self->m_LocalCoordinateSystemSpeedMin.x ||
        g_vecZero_WPO.y != self->m_LocalCoordinateSystemSpeedMin.y ||
        g_vecZero_WPO.z != self->m_LocalCoordinateSystemSpeedMin.z ||
        g_vecZero_WPO.x != self->m_LocalCoordinateSystemSpeedMax.x ||
        g_vecZero_WPO.y != self->m_LocalCoordinateSystemSpeedMax.y ||
        g_vecZero_WPO.z != self->m_LocalCoordinateSystemSpeedMax.z
    ) ? 1 : 0;
    if (self->m_fSpeedMax < self->m_fSpeedMin)
    {
        f32 tmp = self->m_fSpeedMin;
        self->m_fSpeedMin = self->m_fSpeedMax;
        self->m_fSpeedMax = tmp;
    }
}

// @decomp va=0x140ab9a80 symbol=C_INIT_CreateInHierarchy_InitParams_140ab9a80 status=cleaned name=C_INIT_CreateInHierarchy::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_CreateInHierarchy_InitParams_140ab9a80(C_INIT_CreateInHierarchy_WPO* self)
{
    self->m_bHasDistBias = (self->m_vecDistanceBias.x != 1.0f || self->m_vecDistanceBias.y != 1.0f || self->m_vecDistanceBias.z != 1.0f) ? 1 : 0;
    self->m_bHasAbsBias = (self->m_vecDistanceBiasAbs.x != 0.0f || self->m_vecDistanceBiasAbs.y != 0.0f || self->m_vecDistanceBiasAbs.z != 0.0f) ? 1 : 0;
}

// @decomp va=0x140ab37f0 symbol=C_INIT_CreateWithinBox_Render_140ab37f0 status=cleaned name=C_INIT_CreateWithinBox::vfunc_41 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_CreateWithinBox_Render_140ab37f0(C_INIT_CreateWithinBox_WPO* self, CParticleCollection_WPO* pParticles)
{
    Vector center;
    Particle_GetCPPos_WPO(pParticles, self->m_nControlPointNumber, pParticles->m_flCurTime, &center);
    Color32_WPO c = { 192, 192, 0, 255 };
    CMatrix3x4_WPO renderMat;
    AngleMatrix_WPO(&g_angZero_WPO, &renderMat);
    renderMat.m[0][3] = center.x;
    renderMat.m[1][3] = center.y;
    renderMat.m[2][3] = center.z;
    RenderWireframeBox_WPO(&renderMat, &self->m_vecMin, &self->m_vecMax, c, false);
}


// ============================================================================
// Batch 3B: Particle Operators, SmartAmmo Struct Init, Marvin Spawn & Realtime Mods (10 funcs, 2,198B)
// ============================================================================

// --- 0x1409f4c40 (542B): SmartAmmo_State Ctor (zero branches, zero calls!) ---
extern "C" void* g_vt_SmartAmmoState_P3;

// --- 0x140a5e030 (224B): Bitfield struct copy operator ---
struct WeaponBitState_P3
{
    u32 f00; u32 f04; u32 f08; u32 f0c;
    u32 f10; u32 f14; u32 f18;
    u32 bf1c_0 : 14;
    u32 bf1c_1 : 2;
    u32 bf1c_2 : 13;
    u32 bf1c_3 : 1;
    u32 bf1c_4 : 1;
    u32 bf1c_5 : 1;
    u32 bf20_0 : 1;
    u32 bf20_1 : 14;
    u32 bf20_2 : 11;
    u32 bf20_pad : 6;
    u8 f24;
    u8 pad25[3];
    u32 f28; u32 f2c; u32 f30;
};

// --- 0x14102cd90 (272B): CNPC_Marvin::vfunc_23 (Spawn) ---
extern "C" void NPC_BaseSpawn_e97bd0_P3(u8* self);
extern "C" void PrecacheModel_cfdcc0_P3(const char* name);
extern "C" void NPC_PostPrecache_ede510_P3(u8* self);
extern "C" void Ent_SetModel_b61ab0_P3(u8* self, const char* name);
extern "C" void Collide_SetType_b72690_P3(u8* col, s32 type);
extern "C" void Collide_SetFlags_b72a90_P3(u8* col, u32 flags);
extern "C" void Ent_SetMoveType_cfa4a0_P3(u8* self, s32 mt, s32 mc);
extern "C" void NPC_InitCapabilities_cdf910_P3(u8* self);

// --- 0x141001db0 (146B) & 0x141001e50 (146B): Script_RealtimeMod_Add & Remove ---
extern "C" bool LookupModIdx_c77910_P3(const char* mod, void* info, u32* outIdx);
extern "C" u32 Weapon_GetRealtimeMods_1002860_P3(u8* self);
extern "C" void Weapon_ApplyAddMod_10019b0_P3(u8* self, u32 idx);
extern "C" void Weapon_ApplyRemoveMod_1001b50_P3(u8* self, u32 idx);
extern "C" void ScriptWarnFmt3_P3(const char* fmt, const char* fn, const char* mod, const char* wpn);
extern "C" void ScriptWarnFmt2_P3(const char* fmt, const char* fn, const char* mod);

// --- 0x140ab9a20 (95B): C_INIT_CreateInHierarchy::vfunc_9 ---
// --- 0x140abd120 (169B): C_INIT_DistanceToCPInit::vfunc_1 ---
struct IParticleMgr_P3
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void va() = 0; virtual void vb() = 0;
    virtual void vc() = 0; virtual void vd() = 0; virtual void ve() = 0; virtual void vf() = 0;
    virtual void v10() = 0; virtual void v11() = 0;
    virtual f32 GetRadiusScale() = 0; // +0x90 (slot 18)
    virtual void v13() = 0;
    virtual s32 FindGroup(const char* name) = 0; // +0xa0 (slot 20)
};

struct ParticleEnv_P3
{
    u8 pad_00[0x1a0];
    IParticleMgr_P3* m_pMgr; // +0x1a0
};

extern "C" ParticleEnv_P3* g_pParticleEnv_P3;

// --- 0x140ab5490 (188B) & 0x140ab53d0 (183B): C_INIT_RandomRadius::vfunc_37 / vfunc_36 ---
extern "C" void Particle_RandomScalarA_aaf160_P3(u8* self, s32 attr, f32 fmin, f32 fmax, f32 exp, void* parts, s32 start, s32 count, bool flag, f32 scale);
extern "C" void Particle_RandomScalarB_aaef20_P3(u8* self, s32 attr, f32 fmin, f32 fmax, f32 exp, void* parts, s32 start, s32 count, f32 scale);

// --- 0x140ab5c80 (233B): C_INIT_ColorLitPerParticle::vfunc_1 ---


// ============================================================================
// Batch 5C: Pure leaf particle operator (C_INIT_* / C_OP_*) functions
// ============================================================================

struct Vec3_PT5 { f32 x, y, z; };
extern "C" f32 g_ParticleRandTable_PT5[4096];
extern "C" Vec3_PT5 g_VecZero_PT5;

// --- 0x140ab98b0 (364B): C_INIT_SequenceLifeTime::vfunc_36 ---
// @decomp va=0x140ab98b0 symbol=C_INIT_SequenceLifeTime_Init_140ab98b0 status=cleaned name=C_INIT_SequenceLifeTime::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_SequenceLifeTime_Init_140ab98b0(u8* self, u8* parts, s32 start, s32 count)
{
    if (*(f32*)(self + 0x78) == 0.0f)
        return;
    u8* sheetA = *(u8**)(*(u8**)(parts + 0x98) + 0xc0);
    if (sheetA)
    {
        if (count == 0) return;
        u8* seqArr = *(u8**)sheetA;
        do
        {
            --count;
            f32* lifeBase = *(f32**)(parts + 0x230);
            s64 block = (s64)(start / 4);
            s32 lane = start & 3;
            s64 seqOff = block * *(s64*)(parts + 0x338) + lane;
            s64 lifeOff = s64(start / 4) * *(s64*)(parts + 0x2f8) + lane;
            s32 seqIdx = (s32)(*(f32**)(parts + 0x270))[seqOff];
            f32 frames = *(f32*)(seqArr + (s64)seqIdx * 12 + 4);
            f32 lt = (frames == 0.0f) ? 1.0f : (frames / *(f32*)(self + 0x78));
            ++start;
            lifeBase[lifeOff] = lt;
        } while (count != 0);
        return;
    }
    u8* sheetB = *(u8**)(parts + 0x20);
    if (sheetB && count != 0)
    {
        u8* seqArr = *(u8**)(sheetB + 8);
        do
        {
            --count;
            f32* lifeBase = *(f32**)(parts + 0x230);
            s64 block = (s64)(start / 4);
            s32 lane = start & 3;
            s64 lifeOff = s64(start / 4) * *(s64*)(parts + 0x2f8) + lane;
            s64 seqOff = block * *(s64*)(parts + 0x338) + lane;
            s32 seqIdx = (s32)(*(f32**)(parts + 0x270))[seqOff];
            f32 frames = *(f32*)(seqArr + (s64)seqIdx * 16 + 0xc);
            f32 lt = (frames == 0.0f) ? 1.0f : (frames / *(f32*)(self + 0x78));
            ++start;
            lifeBase[lifeOff] = lt;
        } while (count != 0);
    }
}

// --- 0x140ab9190 (355B): C_INIT_InheritVelocity::vfunc_36 ---
static DECOMP_FORCEINLINE s32 ClampCP_PT5(s32 idx, s32 maxCp)
{
    s32 hi = (idx < maxCp) ? idx : maxCp;
    if (hi < 0) return 0;
    return (idx < maxCp) ? idx : maxCp;
}

// --- 0x140ab52a0 (299B): C_INIT_RandomVectorComponent::vfunc_36 ---
// --- 0x140aa8bc0 (284B): CParticleCollection_TransformVecByCP ---
// --- 0x140ab5140 (283B): C_INIT_RandomVector::vfunc_36 ---
// --- 0x140ab6e60 (252B): C_INIT_RandomSequence::vfunc_5 ---
// --- 0x140ab5c80 (233B): C_INIT_ColorLitPerParticle::vfunc_1 ---
// --- 0x140aba7e0 (197B): C_INIT_CreateSequentialPath::vfunc_5 ---
// --- 0x140abbaa0 (192B): C_INIT_RandomSecondSequence::vfunc_36 ---
// --- 0x140ab0100 (157B): C_INIT_CreateInEpitrochoid::vfunc_1 ---
static DECOMP_FORCEINLINE s32 ClampInt_PT5(s32 v, s32 lo, s32 hi)
{
    if (v > hi) v = hi;
    return (v > lo) ? v : lo;
}

// --- 0x140abf3c0 (152B): C_INIT_RemapSpeedToScalar::vfunc_1 ---
// --- 0x140aaf7e0 (133B): C_INIT_RingWave::vfunc_1 ---
// --- 0x140abbb60 (123B): C_INIT_RemapCPtoScalar::vfunc_1 ---
// --- 0x140ab7160 (96B): C_INIT_SequenceFromCP::vfunc_7 ---
// --- 0x140ab9a20 (95B): C_INIT_CreateInHierarchy::vfunc_9 ---
// --- 0x140aba8f0 (89B): C_INIT_CreateSequentialPath::vfunc_1 ---
// --- 0x140aaa100 (72B): C_OP_WorldTraceConstraint::vfunc_5 ---
struct IParticleMgrTrace_PT5
{
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
    virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
    virtual void v8()=0; virtual void v9()=0; virtual void va()=0; virtual void vb()=0;
    virtual void InitTraceCtx(u8* buf, s64 count) = 0; // +0x60 (slot 12)
};

// --- 0x140ab83f0 (68B): C_INIT_CreateAlongPath::vfunc_1 ---
// --- 0x140ab83b0 (60B): C_INIT_CreateAlongPath::vfunc_9 ---
// --- 0x140abc400 (23B): C_INIT_RemapWorldCPtoScreen::vfunc_9 ---
// @decomp va=0x140abc400 symbol=C_INIT_RemapWorldCPtoScreen_GetCPMask_140abc400 status=cleaned name=C_INIT_RemapWorldCPtoScreen::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_RemapWorldCPtoScreen_GetCPMask_140abc400(u8* self)
{
    return (1ull << *(s32*)(self + 0x78)) | (1ull << *(s32*)(self + 0x7c));
}


// ============================================================================
// Batch 6B: Straight-line particle operators, defs, and job queue functions
// ============================================================================

struct IPartOpV7_PT6
{
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
    virtual void v4()=0; virtual void v5()=0; virtual void v6()=0;
    virtual u32 GetWrittenAttrs() = 0; // +0x38 (slot 7)
};

static DECOMP_FORCEINLINE u32 ConvertParticleAttrMask_PT6(u32 m)
{
    u32 r = (m & 5u) ? 2u : 0u;
    if (m & 0x102u) r |= 4u;
    if (m & 0x101030u) r |= 0x10u;
    if (m & 0x1800408u) r |= 0x20u;
    if (m & 0x100c0u) r |= 0x40u;
    if (m & 0x2200u) r |= 0x80u;
    if (m & 0xc000u) r |= 0x100u;
    if (m & 0x280000u) r |= 0x200u;
    return r;
}

extern "C" void* g_OpVtbl_c1d0_PT6;
extern "C" void* g_OpVtbl_c350_PT6;
extern "C" void* g_OpVtbl_c480_PT6;
extern "C" void* g_OpVtbl_c5a0_PT6;
extern "C" void* g_OpVtbl_c710_PT6;
extern "C" void* g_OpVtbl_c860_PT6;
extern "C" u32 (*g_OpV7_c1d0_PT6)(void*);
extern "C" u32 (*g_OpV7_c350_PT6)(void*);
extern "C" u32 (*g_OpV7_c480_PT6)(void*);
extern "C" u32 (*g_OpV7_c5a0_PT6)(void*);
extern "C" u32 (*g_OpV7_c710_PT6)(void*);
extern "C" u32 (*g_OpV7_c860_PT6)(void*);

template <u32 BufSize, void*& Vtbl, u32 (*&Fn)(void*)>
static DECOMP_FORCEINLINE u32 ParticleOpDef_GetMask_PT6()
{
    struct OpStub { void* vptr; u8 pad[BufSize - 8]; } op;
    op.vptr = &Vtbl;
    return ConvertParticleAttrMask_PT6(Fn(&op));
}

// --- 0x140aa8a20 (146B): shared_vfunc_aa8a20 ---
// --- 0x140aa8880 (111B), 0x140aa8990 (81B), 0x140aa89f0 (44B): Particle Job Queue ---
struct JobRing_PT6 { u64 pad; u8* base; u32 writeOff; u32 readOff; };
extern "C" void* g_pPartJobCtx_PT6;
extern "C" JobRing_PT6* (*g_pAllocJob_PT6)(void* execFn, u32 sz, u32 align);
extern "C" void (*g_pCommitJob_PT6)(u32 sz);
extern "C" void JobExec_aa89f0_PT6(JobRing_PT6* q);
extern "C" void JobExec_1e9c20_PT6(JobRing_PT6* q);
extern "C" void JobBody_aa81e0_PT6(void*, void*, u32, void*);
extern "C" void JobBody_aa8150_PT6(void*, void*);

// --- 0x140ab34c0 (165B): C_INIT_CreateWithinControlPointBox::vfunc_41 ---
extern "C" void Part_GetCPTransform_b18150_PT6(u8* parts, s32 cp, f32 time, f32* outMat);
extern "C" void MatToAngles_42aaa0_PT6(const f32* mat, f32* outAng);
extern "C" void AnglesToMat_42cfc0_PT6(const f32* ang, f32* outMat);
extern "C" void RenderWireframeBox_3371e0_PT6(const f32* mat, const f32* mins, const f32* maxs, u32 color, bool zbuf);

// --- 0x140ab31c0 (134B): C_INIT_CreateWithinSphere::vfunc_41 ---
extern "C" void Part_GetCPPos_b17ca0_PT6(u8* parts, s32 cp, f32 time, f32* outPos);
extern "C" void RenderWireframeSphere_336ab0_PT6(const f32* pos, f32 rad, s32 nTheta, s32 nPhi, u32 color, bool zbuf);

// --- 0x140ab56c0 (141B): C_INIT_RandomRotation::vfunc_37 ---
struct IRotAttr_PT6
{
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
    virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
    virtual void v8()=0; virtual void v9()=0; virtual void va()=0; virtual void vb()=0;
    virtual void vc()=0; virtual void vd()=0; virtual void ve()=0; virtual void vf()=0;
    virtual void v10()=0; virtual void v11()=0; virtual void v12()=0; virtual void v13()=0;
    virtual void v14()=0; virtual void v15()=0; virtual void v16()=0; virtual void v17()=0;
    virtual void v18()=0; virtual void v19()=0; virtual void v1a()=0; virtual void v1b()=0;
    virtual void v1c()=0; virtual void v1d()=0; virtual void v1e()=0; virtual void v1f()=0;
    virtual void v20()=0; virtual void v21()=0; virtual void v22()=0; virtual void v23()=0;
    virtual void v24()=0; virtual void v25()=0; virtual void v26()=0; virtual void v27()=0;
    virtual void v28()=0; virtual void v29()=0; virtual void v2a()=0; virtual void v2b()=0;
    virtual void v2c()=0; virtual void v2d()=0; virtual void v2e()=0; virtual void v2f()=0;
    virtual void v30()=0;
    virtual s32 GetRotAttr() = 0; // +0x188 (slot 49)
};

// --- 0x140ab5490 (188B) & 0x140ab53d0 (183B): C_INIT_RandomRadius::vfunc_37 / vfunc_36 ---
// --- 0x140aaa1a0 (85B): C_OP_WorldTraceConstraint::vfunc_1 ---
// --- 0x140aa9ee0 (42B): C_OP_WorldCollideConstraint::vfunc_30 ---
extern "C" void Part_WorldCollideInner_aa9bb0_PT6(u8* arg3, void* arg2, s32 flag, s32 zero, void* pNull, f32 dt);


// ============================================================================
// Batch 8: Zero-Callee-Save Particle Operator Functions (/fp:precise)
// ============================================================================

struct ConVar6c_B8Pa
{
    u8  pad_00[0x6c];
    s32 m_nVal;
};

extern "C" ConVar6c_B8Pa* g_pPartTraceMode_B8Pa;
extern "C" void PartTrace_Fast_B8Pa(void* self, void* a2, void* a3, void* a4, void* a5, s32 a6);
extern "C" void PartTrace_Type3A_B8Pa(void* self, void* a2, void* a3, void* a4, u64 a5, s32 a6);
extern "C" void PartTrace_Type3B_B8Pa(void* self, void* a2, void* a3, void* a4, u64 a5, s32 a6);
extern "C" void PartTrace_OtherA_B8Pa(void* self, void* a2, void* a3, void* a4, u64 a5, s32 a6);
extern "C" void PartTrace_OtherB_B8Pa(void* self, void* a2, void* a3, void* a4, u64 a5, s32 a6);

