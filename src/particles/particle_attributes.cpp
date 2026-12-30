// @decomp-flags /fp:precise
// Particle operator attribute queries, parameter initialization, and SIMD simulation operators.

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include <stddef.h>
#include <xmmintrin.h>
#include <emmintrin.h>

struct Vector3 {
    f32 x, y, z;
};

struct FourVectors {
    __m128 x;
    __m128 y;
    __m128 z;
};

struct ModelRenderItem {
    u8* m_pCollection;
    u8* m_pRenderData;
    u16 m_nOperatorIdx;
    u16 m_nFlags;
    u32 m_nPad;
};

extern "C" {
extern const __m128 g_fltx4_Zero;
extern const __m128 g_fltx4_One;
extern const __m128 g_fltx4_Two;
extern const __m128 g_fltx4_Three;
extern const __m128 g_fltx4_Four;
extern const __m128 g_fltx4_Half;
extern const __m128 g_fltx4_FltEpsilon;
extern const __m128 g_fltx4_NegFltMax;
extern const __m128 g_fltx4_PosFltMax;
extern const __m128 g_fltx4_AbsMask;
extern const __m128 g_fltx4_SignMask;
extern const __m128 g_fltx4_Snap2Bias;
extern const __m128 g_fltx4_EvenMask;
extern const f32 g_pParticleRandomFloats[4096];
extern const char g_szEmptyModelName[];
extern Vector3 g_vecParticleOrigin;

struct IParticleSystemQuery {
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_0a() = 0;
    virtual void pad_0b() = 0;
    virtual void pad_0c() = 0;
    virtual void pad_0d() = 0;
    virtual void pad_0e() = 0;
    virtual void pad_0f() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual s32 GetHitboxSetId(const char* pszName) = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_1a() = 0;
    virtual void pad_1b() = 0;
    virtual void pad_1c() = 0;
    virtual void pad_1d() = 0;
    virtual void pad_1e() = 0;
    virtual void pad_1f() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual s32 FindModelSequence(void* pModel, const char* pszSeq) = 0;     // +0x110
    virtual s32 FindModelActivity(void* pModel, const char* pszAct) = 0;     // +0x118
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_2a() = 0;
    virtual void* LoadModelByName(const char* pszModelName) = 0;             // +0x158
};

struct CParticleSystemMgrStub {
    u8 pad0[0x1a0];
    IParticleSystemQuery* m_pQuery;
};

extern CParticleSystemMgrStub* g_pParticleSystemMgr;

void C_OP_InstantaneousEmitter_InitParams(void* self, void* pDef);
void CParticleCollection_SetControlPoint(void* pParticles, s32 nCP, const Vector3* pPos);
void CParticleCollection_GetCPDir(void* pParticles, s32 nCP, u8 bFlag, Vector3* pOut);
void C_OP_RenderRope_RenderHelper(void* pParticles, void* pContext, void* pRenderContext);
void ParticleRender_PrepareContext(void* pRenderCtx);
void C_OP_RenderModels_InitBatch(void* pOp, ModelRenderItem* pItem, void** ppCtx);
void C_OP_RenderModels_DrawBatch(void* pOp, void* pRenderData, void** ppCtx, void* pColl);
}

// ============================================================================
// Small leaf operator functions (6B - 21B)
// ============================================================================

// @decomp va=0x140ac8b80 symbol=C_OP_InstantaneousEmitter_vfunc_25 status=cleaned name=C_OP_InstantaneousEmitter::vfunc_25 subsys=particles
extern "C" void C_OP_InstantaneousEmitter_vfunc_25(void* self, void* pParticles, u8* pCtx, u8 bFlag) {
    if (!bFlag) {
        pCtx[0x14] = bFlag;
    }
}

// @decomp va=0x140ac90c0 symbol=C_OP_InstantaneousDistanceEmitter_vfunc_1 status=cleaned name=C_OP_InstantaneousDistanceEmitter::vfunc_1 subsys=particles
extern "C" void C_OP_InstantaneousDistanceEmitter_vfunc_1(u8* self, void* pDef) {
    self[0xa0] = 1;
    C_OP_InstantaneousEmitter_InitParams(self, pDef);
}

// @decomp va=0x140ac97a0 symbol=C_OP_NoiseEmitter_vfunc_1 status=cleaned name=C_OP_NoiseEmitter::vfunc_1 subsys=particles
extern "C" void C_OP_NoiseEmitter_vfunc_1(u8* self) {
    if (*(f32*)(self + 0x74) < 0.0f) {
        *(f32*)(self + 0x74) = 0.0f;
    }
}

// @decomp va=0x140ac9d70 symbol=C_OP_MaintainEmitter_vfunc_26 status=cleaned name=C_OP_MaintainEmitter::vfunc_26 subsys=particles
extern "C" void C_OP_MaintainEmitter_vfunc_26(void* self, void* pParticles, u8* pCtx) {
    pCtx[8] = 1;
}

// @decomp va=0x140ac9d80 symbol=C_OP_MaintainEmitter_vfunc_25 status=cleaned name=C_OP_MaintainEmitter::vfunc_25 subsys=particles
extern "C" void C_OP_MaintainEmitter_vfunc_25(void* self, void* pParticles, u8* pCtx) {
    pCtx[8] = 0;
}

// @decomp va=0x140ac9d90 symbol=C_OP_MaintainEmitter_vfunc_27 status=cleaned name=C_OP_MaintainEmitter::vfunc_27 subsys=particles
extern "C" void C_OP_MaintainEmitter_vfunc_27(void* self, u8* pParticles, u8* pCtx) {
    *(u32*)(pCtx + 4) = *(u32*)(pParticles + 0x50);
    pCtx[8] = 1;
}

// @decomp va=0x140ac9da0 symbol=C_OP_MaintainEmitter_vfunc_38 status=cleaned name=C_OP_MaintainEmitter::vfunc_38 subsys=particles
extern "C" u8 C_OP_MaintainEmitter_vfunc_38(void* self, void* pParticles, u8* pCtx) {
    return pCtx[8];
}

// @decomp va=0x140aca110 symbol=C_OP_DistanceEmitter_vfunc_5 status=cleaned name=C_OP_DistanceEmitter::vfunc_5 subsys=particles
extern "C" void C_OP_DistanceEmitter_vfunc_5(u8* self, void* pParticles, u8* pCtx) {
    *(f32*)(pCtx + 0xc) = *(f32*)(self + 0x70);
    *(f32*)(pCtx + 0x10) = 0.0f;
    *(f32*)(pCtx + 0x14) = 0.0f;
    pCtx[0x18] = 1;
    pCtx[0x19] = 0;
}

// @decomp va=0x140aca180 symbol=C_OP_DistanceEmitter_vfunc_25 status=cleaned name=C_OP_DistanceEmitter::vfunc_25 subsys=particles
extern "C" void C_OP_DistanceEmitter_vfunc_25(void* self, void* pParticles, u8* pCtx) {
    pCtx[0x18] = 0;
    *(u32*)(pCtx + 0x10) = 0;
}

// @decomp va=0x140aca1e0 symbol=C_OP_DistanceEmitter_vfunc_38 status=cleaned name=C_OP_DistanceEmitter::vfunc_38 subsys=particles
extern "C" u8 C_OP_DistanceEmitter_vfunc_38(void* self, void* pParticles, u8* pCtx) {
    return pCtx[0x18];
}

// @decomp va=0x140ace8c0 symbol=C_OP_FadeAndKillForTracers_vfunc_7 status=cleaned name=C_OP_FadeAndKillForTracers::vfunc_7 subsys=particles
extern "C" u32 C_OP_FadeAndKillForTracers_vfunc_7() {
    return 0x481;
}

// @decomp va=0x140ace8d0 symbol=C_OP_FadeAndKillForTracers_vfunc_8 status=cleaned name=C_OP_FadeAndKillForTracers::vfunc_8 subsys=particles
extern "C" u32 C_OP_FadeAndKillForTracers_vfunc_8() {
    return 0x507;
}

// @decomp va=0x140acf9a0 symbol=C_OP_GraphVector_vfunc_7 status=cleaned name=C_OP_GraphVector::vfunc_7 subsys=particles
extern "C" u32 C_OP_GraphVector_vfunc_7(u8* self) {
    return 1u << *(s32*)(self + 0x17c);
}

// @decomp va=0x140acfbd0 symbol=C_OP_GraphScalar_vfunc_7 status=cleaned name=C_OP_GraphScalar::vfunc_7 subsys=particles
extern "C" u32 C_OP_GraphScalar_vfunc_7(u8* self) {
    return 1u << *(s32*)(self + 0xfc);
}

// @decomp va=0x140ad1680 symbol=C_OP_SoundMeterScalar_vfunc_4 status=cleaned name=C_OP_SoundMeterScalar::vfunc_4 subsys=particles
extern "C" u32 C_OP_SoundMeterScalar_vfunc_4() {
    return 0x800;
}

// @decomp va=0x140ad1ab0 symbol=C_OP_LerpEndCapVector_vfunc_5 status=cleaned name=C_OP_LerpEndCapVector::vfunc_5 subsys=particles
extern "C" void C_OP_LerpEndCapVector_vfunc_5(void* self, void* pParticles, u32* pCtx) {
    *pCtx = 0xff7fffffu;
}

// @decomp va=0x140ad2320 symbol=C_OP_RemapModelVolumetoCP_vfunc_1 status=cleaned name=C_OP_RemapModelVolumetoCP::vfunc_1 subsys=particles
extern "C" void C_OP_RemapModelVolumetoCP_vfunc_1(u8* self) {
    if (*(s32*)(self + 0x70) == *(s32*)(self + 0x7c)) {
        *(s32*)(self + 0x7c) = -1;
    }
}

// @decomp va=0x140ad3ee0 symbol=C_OP_AlphaDecay_vfunc_8 status=cleaned name=C_OP_AlphaDecay::vfunc_8 subsys=particles
extern "C" u32 C_OP_AlphaDecay_vfunc_8() {
    return 0x10080;
}

// @decomp va=0x140ad3ef0 symbol=C_OP_AlphaDecay_vfunc_1 status=cleaned name=C_OP_AlphaDecay::vfunc_1 subsys=particles
extern "C" void C_OP_AlphaDecay_vfunc_1(u8* self) {
    *(f32*)(self + 0x70) = (0.0f > *(f32*)(self + 0x70)) ? 0.0f : *(f32*)(self + 0x70);
}

// @decomp va=0x140ad4560 symbol=C_OP_AxisSpin_vfunc_7 status=cleaned name=C_OP_AxisSpin::vfunc_7 subsys=particles
extern "C" u32 C_OP_AxisSpin_vfunc_7() {
    return 0x101010;
}

// @decomp va=0x140adc7c0 symbol=C_OP_MovementPlaceOnGround_vfunc_7 status=cleaned name=C_OP_MovementPlaceOnGround::vfunc_7 subsys=particles
extern "C" u32 C_OP_MovementPlaceOnGround_vfunc_7() {
    return 0x8007;
}

// @decomp va=0x140ade2b0 symbol=C_OP_RotateVector_vfunc_8 status=cleaned name=C_OP_RotateVector::vfunc_8 subsys=particles
extern "C" u32 C_OP_RotateVector_vfunc_8(u8* self) {
    return (1u << *(s32*)(self + 0x70)) | 0x800u;
}

// @decomp va=0x140adf520 symbol=C_OP_LockToSavedSequentialPath_vfunc_8 status=cleaned name=C_OP_LockToSavedSequentialPath::vfunc_8 subsys=particles
extern "C" u32 C_OP_LockToSavedSequentialPath_vfunc_8() {
    return 0xc100;
}

// @decomp va=0x140adf620 symbol=C_OP_LockToSavedSequentialPath_vfunc_2 status=cleaned name=C_OP_LockToSavedSequentialPath::vfunc_2 subsys=particles
extern "C" u32 C_OP_LockToSavedSequentialPath_vfunc_2() {
    return 0x900;
}

// @decomp va=0x140ae0330 symbol=C_OP_RemapCPtoScalar_vfunc_7 status=cleaned name=C_OP_RemapCPtoScalar::vfunc_7 subsys=particles
extern "C" u32 C_OP_RemapCPtoScalar_vfunc_7(u8* self) {
    return 1u << *(s32*)(self + 0x88);
}

// @decomp va=0x140ae0a00 symbol=C_OP_RemapCPVelocityToVector_vfunc_9 status=cleaned name=C_OP_RemapCPVelocityToVector::vfunc_9 subsys=particles
extern "C" u64 C_OP_RemapCPVelocityToVector_vfunc_9(u8* self) {
    return 1ULL << *(s32*)(self + 0x74);
}

// @decomp va=0x140ae2400 symbol=C_OP_ProjectileArc_vfunc_7 status=cleaned name=C_OP_ProjectileArc::vfunc_7 subsys=particles
extern "C" u32 C_OP_ProjectileArc_vfunc_7() {
    return 0x81;
}

// @decomp va=0x140af3510 symbol=C_OP_RenderPoints_vfunc_9 status=cleaned name=C_OP_RenderPoints::vfunc_9 subsys=particles
extern "C" u64 C_OP_RenderPoints_vfunc_9(u8* self) {
    s32 cp = *(s32*)(self + 0xa8);
    u64 mask = 0;
    if (cp >= 0) {
        mask |= (1ULL << cp);
    }
    return mask;
}

// @decomp va=0x140af3530 symbol=C_OP_RenderPoints_vfunc_5 status=cleaned name=C_OP_RenderPoints::vfunc_5 subsys=particles
extern "C" void C_OP_RenderPoints_vfunc_5(void* self, void* pParticles, u8* pCtx) {
    pCtx[0x30] = 0;
    *(u32*)(pCtx + 0x34) = 0;
}

// @decomp va=0x140af3870 symbol=C_OP_RenderSprites_vfunc_2 status=cleaned name=C_OP_RenderSprites::vfunc_2 subsys=particles
extern "C" u32 C_OP_RenderSprites_vfunc_2() {
    return 0x58;
}

// @decomp va=0x140af38b0 symbol=C_OP_RenderSprites_vfunc_8 status=cleaned name=C_OP_RenderSprites::vfunc_8 subsys=particles
extern "C" u32 C_OP_RenderSprites_vfunc_8() {
    return 0x8023db;
}

// @decomp va=0x140af38c0 symbol=C_OP_RenderSprites_vfunc_20 status=cleaned name=C_OP_RenderSprites::vfunc_20 subsys=particles
extern "C" bool C_OP_RenderSprites_vfunc_20(u8* self) {
    return *(s32*)(self + 0xa8) >= 0;
}

// @decomp va=0x140af5cb0 symbol=C_OP_RenderSpritesTrail_vfunc_1 status=cleaned name=C_OP_RenderSpritesTrail::vfunc_1 subsys=particles
extern "C" void C_OP_RenderSpritesTrail_vfunc_1(u8* self, u8* pDef) {
    *(u32*)(pDef + 0x88) = *(u32*)(self + 0xb8);
}

// @decomp va=0x140af5cc0 symbol=C_OP_RenderSpritesTrail_vfunc_8 status=cleaned name=C_OP_RenderSpritesTrail::vfunc_8 subsys=particles
extern "C" u32 C_OP_RenderSpritesTrail_vfunc_8() {
    return 0x8007dd;
}

// @decomp va=0x140af6fb0 symbol=C_OP_RenderRope_vfunc_8 status=cleaned name=C_OP_RenderRope::vfunc_8 subsys=particles
extern "C" u32 C_OP_RenderRope_vfunc_8() {
    return 0x8100d9;
}

// @decomp va=0x140af7170 symbol=C_OP_RenderRope_vfunc_2 status=cleaned name=C_OP_RenderRope::vfunc_2 subsys=particles
extern "C" u64 C_OP_RenderRope_vfunc_2(u8* self) {
    return (s64)(*(s32*)(self + 0xb0)) * 4 + 0x38;
}

// @decomp va=0x140af7240 symbol=C_OP_RenderRope_vfunc_52 status=cleaned name=C_OP_RenderRope::vfunc_52 subsys=particles
extern "C" void C_OP_RenderRope_vfunc_52(void* self, void* pParticles, void* pContext, void* pRenderContext) {
    C_OP_RenderRope_RenderHelper(pParticles, pContext, pRenderContext);
}

// @decomp va=0x140af90b0 symbol=C_OP_RenderScreenVelocityRotate_vfunc_8 status=cleaned name=C_OP_RenderScreenVelocityRotate::vfunc_8 subsys=particles
extern "C" u32 C_OP_RenderScreenVelocityRotate_vfunc_8() {
    return 0x15;
}

// @decomp va=0x140af9400 symbol=C_OP_RenderModels_vfunc_9 status=cleaned name=C_OP_RenderModels::vfunc_9 subsys=particles
extern "C" u64 C_OP_RenderModels_vfunc_9(u8* self) {
    return self[0x3d4] != 0;
}

// @decomp va=0x140afa6e0 symbol=C_OP_RenderLightSource_vfunc_8 status=cleaned name=C_OP_RenderLightSource::vfunc_8 subsys=particles
extern "C" u32 C_OP_RenderLightSource_vfunc_8(u8* self) {
    return self[0xb4] ? 0xc9u : 0x49u;
}

// @decomp va=0x140afa700 symbol=C_OP_RenderLightSource_vfunc_1 status=cleaned name=C_OP_RenderLightSource::vfunc_1 subsys=particles
extern "C" void C_OP_RenderLightSource_vfunc_1(void* self, u8* pDef) {
    pDef[0x3d8] |= 8;
}

// @decomp va=0x140afa970 symbol=C_OP_RenderDecal_vfunc_8 status=cleaned name=C_OP_RenderDecal::vfunc_8 subsys=particles
extern "C" u32 C_OP_RenderDecal_vfunc_8() {
    return 0xc001cd;
}

// @decomp va=0x140afa980 symbol=C_OP_RenderDecal_vfunc_7 status=cleaned name=C_OP_RenderDecal::vfunc_7 subsys=particles
extern "C" u32 C_OP_RenderDecal_vfunc_7() {
    return 0x400000;
}

// @decomp va=0x140afb380 symbol=C_OP_RenderScripts_vfunc_1 status=cleaned name=C_OP_RenderScripts::vfunc_1 subsys=particles
extern "C" void C_OP_RenderScripts_vfunc_1(u8* self, u8* pDef) {
    self[0xb1] = pDef[0x1d9];
    pDef[0x3d8] |= 0x10;
}

// @decomp va=0x140bc0d90 symbol=CParticleSystemQuery_vfunc_11 status=cleaned name=CParticleSystemQuery::vfunc_11 subsys=particles
extern "C" void CParticleSystemQuery_vfunc_11(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, u8* pTrace) {
    pTrace[0x39] = 0;
    *(f32*)(pTrace + 0x30) = 1.0f;
}

// ============================================================================
// Medium operator parameter init, query, and SIMD operators (96B - 282B)
// ============================================================================

// @decomp va=0x140ad0330 symbol=C_OP_OscillateScalarSimple_vfunc_1 status=cleaned name=C_OP_OscillateScalarSimple::vfunc_1 subsys=particles
extern "C" void C_OP_OscillateScalarSimple_vfunc_1(u8* self) {
    u32 bit = 1u << *(s32*)(self + 0x70);
    if (bit & 0x10080u) {
        _mm_storeu_ps((f32*)(self + 0x90), g_fltx4_Zero);
        _mm_storeu_ps((f32*)(self + 0xa0), g_fltx4_One);
    } else if (bit & 0x1800408u) {
        _mm_storeu_ps((f32*)(self + 0x90), g_fltx4_Zero);
        _mm_storeu_ps((f32*)(self + 0xa0), g_fltx4_PosFltMax);
    } else {
        _mm_storeu_ps((f32*)(self + 0x90), g_fltx4_NegFltMax);
        _mm_storeu_ps((f32*)(self + 0xa0), g_fltx4_PosFltMax);
    }
}

// @decomp va=0x140ad2d10 symbol=C_OP_RampScalarSpline_vfunc_1 status=cleaned name=C_OP_RampScalarSpline::vfunc_1 subsys=particles
extern "C" void C_OP_RampScalarSpline_vfunc_1(u8* self) {
    u32 bit = 1u << *(s32*)(self + 0x70);
    if (bit & 0x10080u) {
        _mm_storeu_ps((f32*)(self + 0xa0), g_fltx4_Zero);
        _mm_storeu_ps((f32*)(self + 0xb0), g_fltx4_One);
    } else if (bit & 0x1800408u) {
        _mm_storeu_ps((f32*)(self + 0xa0), g_fltx4_Zero);
        _mm_storeu_ps((f32*)(self + 0xb0), g_fltx4_PosFltMax);
    } else {
        _mm_storeu_ps((f32*)(self + 0xa0), g_fltx4_NegFltMax);
        _mm_storeu_ps((f32*)(self + 0xb0), g_fltx4_PosFltMax);
    }
}

// @decomp va=0x140ad3220 symbol=C_OP_RampScalarLinearSimple_vfunc_1 status=cleaned name=C_OP_RampScalarLinearSimple::vfunc_1 subsys=particles
extern "C" void C_OP_RampScalarLinearSimple_vfunc_1(u8* self) {
    u32 bit = 1u << *(s32*)(self + 0x70);
    if (bit & 0x10080u) {
        _mm_storeu_ps((f32*)(self + 0x80), g_fltx4_Zero);
        _mm_storeu_ps((f32*)(self + 0x90), g_fltx4_One);
    } else if (bit & 0x1800408u) {
        _mm_storeu_ps((f32*)(self + 0x80), g_fltx4_Zero);
        _mm_storeu_ps((f32*)(self + 0x90), g_fltx4_PosFltMax);
    } else {
        _mm_storeu_ps((f32*)(self + 0x80), g_fltx4_NegFltMax);
        _mm_storeu_ps((f32*)(self + 0x90), g_fltx4_PosFltMax);
    }
}

// @decomp va=0x140adbd70 symbol=C_OP_SetControlPointToCenter_vfunc_14 status=cleaned name=C_OP_SetControlPointToCenter::vfunc_14 subsys=particles
extern "C" void C_OP_SetControlPointToCenter_vfunc_14(u8* self, u8* pParticles) {
    Vector3 center;
    center.x = (*(f32*)(pParticles + 0x1dc) + *(f32*)(pParticles + 0x1d0)) * 0.5f + *(f32*)(self + 0x74);
    center.y = (*(f32*)(pParticles + 0x1e0) + *(f32*)(pParticles + 0x1d4)) * 0.5f + *(f32*)(self + 0x78);
    center.z = (*(f32*)(pParticles + 0x1e4) + *(f32*)(pParticles + 0x1d8)) * 0.5f + *(f32*)(self + 0x7c);
    CParticleCollection_SetControlPoint(pParticles, *(s32*)(self + 0x70), &center);
}

struct RopeRenderParams
{
    u8 reserved[0xb0];
    int subdivisions;
    int padding;
    float texelSizeInUnits;
    u8 reservedBC[8];
    int scaleCP1, scaleCP2;
    bool scaleByDistance, scaleScrollByDistance, scaleOffsetByDistance;
    u8 reservedCF[0x1d];
    float tStep;
    bool usesCPScaling;
};

// @decomp va=0x140af7180 symbol=C_OP_RenderRope_InitParams status=cleaned name=C_OP_RenderRope::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_RenderRope_InitParams(RopeRenderParams* self, void*)
{
    if (self->subdivisions <= 0)
        self->subdivisions = 1;
    if (self->texelSizeInUnits <= 0)
        self->texelSizeInUnits = 1.0f;
    self->tStep = float(1.0 / self->subdivisions);
    if ((self->scaleByDistance || self->scaleScrollByDistance || self->scaleOffsetByDistance)
        && self->scaleCP1 > -1 && self->scaleCP2 > -1)
        self->usesCPScaling = true;
    else
        self->usesCPScaling = false;
}

// @decomp va=0x140bc0e70 symbol=CParticleSystemQuery_vfunc_24 status=cleaned name=CParticleSystemQuery::vfunc_24 subsys=particles
extern "C" void CParticleSystemQuery_vfunc_24(void* self, void* a2, void* a3, Vector3* pOut1, Vector3* pOut2, Vector3* pOut3) {
    pOut1->x = g_vecParticleOrigin.x;
    pOut1->y = g_vecParticleOrigin.y;
    pOut1->z = g_vecParticleOrigin.z;
    pOut2->x = g_vecParticleOrigin.x;
    pOut2->y = g_vecParticleOrigin.y;
    pOut2->z = g_vecParticleOrigin.z;
    pOut3->x = g_vecParticleOrigin.x;
    pOut3->y = g_vecParticleOrigin.y;
    pOut3->z = g_vecParticleOrigin.z;
}

// ============================================================================
// Small Entity Handle, Script Object, Collision & Operator Query Helpers
// ============================================================================

struct EntHandleEntryAttr {
    void* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad0c;
    u64 m_nPad10[4];
}; // sizeof = 0x30

struct IMemAllocAttr {
    virtual void _p0() = 0;
    virtual void* Alloc(s64 nSize) = 0; // +0x08
};

struct IEntVCallAttr {
    virtual void _p00() = 0; virtual void _p01() = 0; virtual void _p02() = 0; virtual void _p03() = 0;
    virtual void _p04() = 0; virtual void _p05() = 0; virtual void _p06() = 0; virtual void _p07() = 0;
    virtual void _p08() = 0; virtual void _p09() = 0; virtual void _p10() = 0; virtual void _p11() = 0;
    virtual void _p12() = 0; virtual void _p13() = 0; virtual void _p14() = 0; virtual void _p15() = 0;
    virtual void _p16() = 0; virtual void _p17() = 0; virtual void _p18() = 0; virtual void _p19() = 0;
    virtual void _p20() = 0; virtual void _p21() = 0; virtual void _p22() = 0; virtual void _p23() = 0;
    virtual void _p24() = 0; virtual void _p25() = 0; virtual void _p26() = 0; virtual void _p27() = 0;
    virtual void DispatchE0(void* pArg, void* pTag, s32 nOne) = 0; // +0xe0 (slot 28)
};

struct IVCall0Attr {
    virtual void Call0() = 0;
};

struct SQRefObjAttr {
    void* m_pVtable;
    u32 m_nRefCount;
};

struct SQSlotAttr {
    u64 m_nType;
    SQRefObjAttr* m_pObj;
};

extern "C" {
extern u8 g_EntDispatchTagAttr[];
extern u8* g_pPartRenderStateAttr;
extern IMemAllocAttr* g_pMemAllocAttr;
extern EntHandleEntryAttr g_arrEntHandlesAttr[];
extern u8* g_pPlayerDataArrAttr;
extern u32 g_nPlayerStateOffAttr;
extern u8* g_pGlobalsAttr2;

void SQ_ClearStackAttr(void* v);
IMemAllocAttr* GetMemAllocAttr();
u8* CBaseEntity_GetParentAttr(u8* self);
void* CCollisionProperty_LookupAttr(void* pColl, void* pArg);
void* CPlayer_GetActiveWeaponAttr(u8* self);
void CBaseEntity_DispatchTriggerAttr(u8* self, void* pArg, s32 nZero, s32 nVal);
void CBaseEntity_SendNotifyAttr(void* pSink, u8* self);
}

// @decomp va=0x140b5c3a0 symbol=CBaseEntity_DispatchE0 status=cleaned name=sub_140b5c3a0 subsys=particles
extern "C" void CBaseEntity_DispatchE0(IEntVCallAttr* self, void* pArg) {
    self->DispatchE0(pArg, g_EntDispatchTagAttr, 1);
}

// @decomp va=0x140b1d1d0 symbol=SQObject_InitTypeA status=cleaned name=sub_140b1d1d0 subsys=particles
extern "C" SQSlotAttr* SQObject_InitTypeA(SQSlotAttr* self, SQRefObjAttr* pObj) {
    self->m_nType = 0xa000020ull;
    self->m_pObj = pObj;
    pObj->m_nRefCount++;
    return self;
}

// @decomp va=0x140b1d1f0 symbol=SQObject_InitTypeB status=cleaned name=sub_140b1d1f0 subsys=particles
extern "C" SQSlotAttr* SQObject_InitTypeB(SQSlotAttr* self, SQRefObjAttr* pObj) {
    self->m_nType = 0x8000040ull;
    self->m_pObj = pObj;
    pObj->m_nRefCount++;
    return self;
}

// @decomp va=0x140b2b880 symbol=SQObject_InitTypeC status=cleaned name=sub_140b2b880 subsys=particles
extern "C" SQSlotAttr* SQObject_InitTypeC(SQSlotAttr* self, SQRefObjAttr* pObj) {
    self->m_nType = 0x8200000ull;
    self->m_pObj = pObj;
    pObj->m_nRefCount++;
    return self;
}

// @decomp va=0x140f77680 symbol=dxJoint_ClearPairA0 status=cleaned name=sub_140f77680 subsys=particles
extern "C" void dxJoint_ClearPairA0(u8* self) {
    *(u64*)(self + 0xa0) = 0;
    *(u64*)(self + 0xa8) = 0;
}

// @decomp va=0x140b1df70 symbol=SQ_ClearAndReturnZero status=cleaned name=sub_140b1df70 subsys=particles
extern "C" s32 SQ_ClearAndReturnZero(void* v) {
    SQ_ClearStackAttr(v);
    return 0;
}

// @decomp va=0x140af4640 symbol=ParticleRender_IsValidState status=cleaned name=sub_140af4640 subsys=particles
extern "C" bool ParticleRender_IsValidState() {
    return *(s32*)(g_pPartRenderStateAttr + 8) != -2;
}

// @decomp va=0x140b19a90 symbol=C_DefaultParticleSystemQuery_vfunc_28 status=cleaned name=C_DefaultParticleSystemQuery::vfunc_28 subsys=particles
extern "C" void C_DefaultParticleSystemQuery_vfunc_28(void* self, f32* pA, f32* pB) {
    *pA = 1.0f;
    *pB = 1.0f;
}

// @decomp va=0x140b44680 symbol=shared_vfunc_b44680 status=cleaned name=shared_vfunc_b44680 subsys=particles
extern "C" u64* shared_vfunc_b44680(u8* self, u64* pOut) {
    *pOut = *(u64*)(self + 0xb0);
    return pOut;
}

// @decomp va=0x140b446a0 symbol=shared_vfunc_b446a0 status=cleaned name=shared_vfunc_b446a0 subsys=particles
extern "C" u64* shared_vfunc_b446a0(u8* self, u64* pOut) {
    *pOut = *(u64*)(self + 0xb8);
    return pOut;
}

// @decomp va=0x140b44740 symbol=shared_vfunc_b44740 status=cleaned name=shared_vfunc_b44740 subsys=particles
extern "C" u64* shared_vfunc_b44740(u8* self, u64* pOut) {
    *pOut = *(u64*)(self + 0xd0);
    return pOut;
}

// @decomp va=0x140f773c0 symbol=dxJoint_GetInfo6 status=cleaned name=sub_140f773c0 subsys=particles
extern "C" void dxJoint_GetInfo6(void* self, s32* pInfo) {
    pInfo[0] = 6;
    pInfo[1] = 6;
}

// @decomp va=0x140b19990 symbol=C_DefaultParticleSystemQuery_vfunc_11 status=cleaned name=C_DefaultParticleSystemQuery::vfunc_11 subsys=particles
extern "C" void C_DefaultParticleSystemQuery_vfunc_11(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, u8* pTrace) {
    *(f32*)(pTrace + 0x30) = 1.0f;
}

// @decomp va=0x140b44760 symbol=shared_vfunc_b44760 status=cleaned name=shared_vfunc_b44760 subsys=particles
extern "C" bool shared_vfunc_b44760(u8* self, u32 nBit) {
    return (*(u32*)(self + 0xd8) & (1u << nBit)) != 0;
}

// @decomp va=0x140b72e60 symbol=CCollisionProperty_vfunc_31 status=cleaned name=CCollisionProperty::vfunc_31 subsys=particles
extern "C" f32 CCollisionProperty_vfunc_31(u8* self) {
    return *(f32*)(*(u8**)(self + 8) + 0xd10);
}

// @decomp va=0x140b445c0 symbol=shared_vfunc_b445c0 status=cleaned name=shared_vfunc_b445c0 subsys=particles
extern "C" u8 shared_vfunc_b445c0(u8* self) {
    return (*(u32*)(self + 0x12c8) >> 4) & 1u;
}

// @decomp va=0x140b72680 symbol=CCollisionProperty_vfunc_28 status=cleaned name=CCollisionProperty::vfunc_28 subsys=particles
extern "C" void* CCollisionProperty_vfunc_28(u8* self) {
    return *(void**)(*(u8**)(self + 8) + 0x3b8);
}

// @decomp va=0x140b73820 symbol=CCollisionProperty_vfunc_13 status=cleaned name=CCollisionProperty::vfunc_13 subsys=particles
extern "C" s32 CCollisionProperty_vfunc_13(u8* self) {
    return *(short*)(*(u8**)(self + 8) + 0xde);
}

// @decomp va=0x140bc23c0 symbol=EHandle_AssignEnt status=cleaned name=sub_140bc23c0 subsys=particles
extern "C" void EHandle_AssignEnt(u32* pHandle, u8* pEnt) {
    if (pEnt) {
        *pHandle = *(u32*)(pEnt + 8);
    } else {
        *pHandle = 0xffffffffu;
    }
}

// @decomp va=0x140ad25a0 symbol=shared_vfunc_ad25a0 status=cleaned name=shared_vfunc_ad25a0 subsys=particles
extern "C" u64 shared_vfunc_ad25a0(u8* self) {
    s32 nCP = *(s32*)(self + 0x78);
    u64 mask = 0;
    if (nCP != -1) {
        mask |= (1ull << (s64)nCP);
    }
    return mask;
}

// @decomp va=0x140bc18e0 symbol=shared_vfunc_bc18e0 status=cleaned name=shared_vfunc_bc18e0 subsys=particles
extern "C" void shared_vfunc_bc18e0(void* self, IVCall0Attr* pObj) {
    if (pObj) {
        pObj->Call0();
    }
}

// @decomp va=0x140b38580 symbol=shared_vfunc_b38580 status=cleaned name=shared_vfunc_b38580 subsys=particles
extern "C" void shared_vfunc_b38580(u8* self) {
    void (*pfn)(void*) = *(void (**)(void*))(self + 0x30);
    if (pfn) {
        pfn(self);
    }
}

// @decomp va=0x140b5cca0 symbol=shared_vfunc_b5cca0 status=cleaned name=shared_vfunc_b5cca0 subsys=particles
extern "C" void shared_vfunc_b5cca0(u8* self) {
    void (*pfn)(void*) = *(void (**)(void*))(self + 0x38);
    if (pfn) {
        pfn(self);
    }
}

// @decomp va=0x140f7d780 symbol=CAnimState_RemapAct2C status=cleaned name=sub_140f7d780 subsys=particles
extern "C" s32 CAnimState_RemapAct2C(u8* self, s32 nAct) {
    u8* pEnt = *(u8**)(self + 0x1c0);
    if (pEnt && CPlayer_GetActiveWeaponAttr(pEnt)) {
        if (((nAct - 0x2c) & ~2) == 0) {
            nAct = 0xf0;
        }
    }
    return nAct;
}

// @decomp va=0x140b5e670 symbol=shared_vfunc_b5e670 status=cleaned name=shared_vfunc_b5e670 subsys=particles
extern "C" void shared_vfunc_b5e670(u8* self, void* pSink) {
    if (*(u32*)(self + 0x4a8) <= 0u && self[0x4a4] != 0) {
        CBaseEntity_SendNotifyAttr(pSink, self);
    }
}

// @decomp va=0x140ac8d30 symbol=C_OP_InstantaneousEmitter_vfunc_38 status=cleaned name=C_OP_InstantaneousEmitter::vfunc_38 subsys=particles
extern "C" bool C_OP_InstantaneousEmitter_vfunc_38(void* self, void* pColl, u8* pCtx) {
    return pCtx[0x14] != 0 && *(s32*)pCtx > 0;
}

// @decomp va=0x140ae1740 symbol=C_OP_RemapDirectionToCPToVector_vfunc_21 status=cleaned name=C_OP_RemapDirectionToCPToVector::vfunc_21 subsys=particles
extern "C" bool C_OP_RemapDirectionToCPToVector_vfunc_21(u8* self, u8 bFlag) {
    return *(s32*)(self + 0x74) != 0 && bFlag == 0;
}

// --- Wave 5 Batch A: Small Zero-Float Helpers, Thunks & Queries ---

struct IVFunc0Attr2 {
    virtual void Call0() = 0;
};

struct IVFuncCollAttr2 {
    virtual void p0() = 0; virtual void p1() = 0; virtual void p2() = 0; virtual void p3() = 0;
    virtual void p4() = 0; virtual void p5() = 0; virtual void p6() = 0; virtual void p7() = 0;
    virtual void p8() = 0; virtual void p9() = 0;
    virtual void Call50() = 0; // +0x50
    virtual void Call58() = 0; // +0x58
    virtual void Call60() = 0; // +0x60
    virtual void Call68() = 0; // +0x68
};

struct IVFunc1B0Attr2 {
    virtual void p00() = 0; virtual void p01() = 0; virtual void p02() = 0; virtual void p03() = 0;
    virtual void p04() = 0; virtual void p05() = 0; virtual void p06() = 0; virtual void p07() = 0;
    virtual void p08() = 0; virtual void p09() = 0; virtual void p10() = 0; virtual void p11() = 0;
    virtual void p12() = 0; virtual void p13() = 0; virtual void p14() = 0; virtual void p15() = 0;
    virtual void p16() = 0; virtual void p17() = 0; virtual void p18() = 0; virtual void p19() = 0;
    virtual void p20() = 0; virtual void p21() = 0; virtual void p22() = 0; virtual void p23() = 0;
    virtual void p24() = 0; virtual void p25() = 0; virtual void p26() = 0; virtual void p27() = 0;
    virtual void p28() = 0; virtual void p29() = 0; virtual void p30() = 0; virtual void p31() = 0;
    virtual void p32() = 0; virtual void p33() = 0; virtual void p34() = 0; virtual void p35() = 0;
    virtual void p36() = 0; virtual void p37() = 0; virtual void p38() = 0; virtual void p39() = 0;
    virtual void p40() = 0; virtual void p41() = 0; virtual void p42() = 0; virtual void p43() = 0;
    virtual void p44() = 0; virtual void p45() = 0; virtual void p46() = 0; virtual void p47() = 0;
    virtual void p48() = 0; virtual void p49() = 0; virtual void p50() = 0; virtual void p51() = 0;
    virtual void p52() = 0; virtual void p53() = 0;
    virtual void Call1B0() = 0; // +0x1b0 (slot 54)
};

struct IVFunc2E8Attr2 {
    void* _p[93];
};

struct IVFunc2E8ObjAttr2 {
    virtual void p000() = 0; virtual void p001() = 0; virtual void p002() = 0; virtual void p003() = 0;
    virtual void p004() = 0; virtual void p005() = 0; virtual void p006() = 0; virtual void p007() = 0;
    virtual void p008() = 0; virtual void p009() = 0; virtual void p010() = 0; virtual void p011() = 0;
    virtual void p012() = 0; virtual void p013() = 0; virtual void p014() = 0; virtual void p015() = 0;
    virtual void p016() = 0; virtual void p017() = 0; virtual void p018() = 0; virtual void p019() = 0;
    virtual void p020() = 0; virtual void p021() = 0; virtual void p022() = 0; virtual void p023() = 0;
    virtual void p024() = 0; virtual void p025() = 0; virtual void p026() = 0; virtual void p027() = 0;
    virtual void p028() = 0; virtual void p029() = 0; virtual void p030() = 0; virtual void p031() = 0;
    virtual void p032() = 0; virtual void p033() = 0; virtual void p034() = 0; virtual void p035() = 0;
    virtual void p036() = 0; virtual void p037() = 0; virtual void p038() = 0; virtual void p039() = 0;
    virtual void p040() = 0; virtual void p041() = 0; virtual void p042() = 0; virtual void p043() = 0;
    virtual void p044() = 0; virtual void p045() = 0; virtual void p046() = 0; virtual void p047() = 0;
    virtual void p048() = 0; virtual void p049() = 0; virtual void p050() = 0; virtual void p051() = 0;
    virtual void p052() = 0; virtual void p053() = 0; virtual void p054() = 0; virtual void p055() = 0;
    virtual void p056() = 0; virtual void p057() = 0; virtual void p058() = 0; virtual void p059() = 0;
    virtual void p060() = 0; virtual void p061() = 0; virtual void p062() = 0; virtual void p063() = 0;
    virtual void p064() = 0; virtual void p065() = 0; virtual void p066() = 0; virtual void p067() = 0;
    virtual void p068() = 0; virtual void p069() = 0; virtual void p070() = 0; virtual void p071() = 0;
    virtual void p072() = 0; virtual void p073() = 0; virtual void p074() = 0; virtual void p075() = 0;
    virtual void p076() = 0; virtual void p077() = 0; virtual void p078() = 0; virtual void p079() = 0;
    virtual void p080() = 0; virtual void p081() = 0; virtual void p082() = 0; virtual void p083() = 0;
    virtual void p084() = 0; virtual void p085() = 0; virtual void p086() = 0; virtual void p087() = 0;
    virtual void p088() = 0; virtual void p089() = 0; virtual void p090() = 0; virtual void p091() = 0;
    virtual void p092() = 0;
    virtual void Call2E8() = 0; // +0x2e8 (slot 93)
};

struct LinkedNodeAttr2 {
    u8 pad[0x28];
    LinkedNodeAttr2* pPrev;
    LinkedNodeAttr2* pNext;
};

struct NodeVecAttr2 {
    LinkedNodeAttr2* pData;
    u8 pad[0x10];
    s32 nCount;
};

struct ZeroVec3Attr2 {
    u64 xy;
    u32 z;
};

struct ShortListAttr2 {
    u16 arr[40];
    s64 nCount;
};

struct EntInfoSlotAttr2 {
    void* pEnt;
    u32 nSerial;
    u32 pad[10];
};

extern "C" {
s32 SQ_ArrayOpAttr2(u8* pVM, s32 nIdx, s32 nFlag1, s32 nFlag2);
s32 SQ_StackOp1Attr2(u8* pVM, s32 nVal);
s32 SQ_StackOp2Attr2(u8* pVM, s32 nVal);
s32 SQ_NoArgOp1Attr2(u8* pVM);
s32 SQ_NoArgOp2Attr2(u8* pVM);
s32 SQ_NoArgOp3Attr2(u8* pVM);
s32 SQ_NoArgOp4Attr2(u8* pVM);
void OperatorDeleteAttr2(void* p, u64 nSize);
void SQClosure_DtorAttr2(void* self);
void SQNativeClosure_DtorAttr2(void* self);
void SQStructDef_DtorAttr2(void* self);
void SQTable_DtorAttr2(void* self);
void SharedObj1_DtorAttr2(void* self);
void SharedObj2_DtorAttr2(void* self);
void CBaseEntityList_DtorAttr2(void* self);
void CEnvWindShared_DtorAttr2(void* self);
void CGameStringPool_DtorAttr2(void* self);
void CCopyableUtlVector_DtorAttr2(void* self);
void PhysObjMgr_DtorAttr2(void* self);
void dxSpace_DtorAttr2(void* self);
void Entity_HandleSlotAttr2(void* self, u32 nSlot);
s32 CBaseEntity_TakeDamageAttr2(void* self, void* pInfo);
extern const char g_szSlotErrAttr2[];
extern const char g_szSlot2ErrAttr2[];
extern u16 g_arrShortTableAttr2[];
extern u8* g_pConVarAAttr2;
extern u8* g_pConVarBAttr2;
extern EntInfoSlotAttr2 g_arrEntListAttr2[];
}

struct IVFunc7E8Attr2 {
    virtual void v000() = 0; virtual void v001() = 0; virtual void v002() = 0; virtual void v003() = 0;
    virtual void v004() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void v007() = 0;
    virtual void v008() = 0; virtual void v009() = 0; virtual void v010() = 0; virtual void v011() = 0;
    virtual void v012() = 0; virtual void v013() = 0; virtual void v014() = 0; virtual void v015() = 0;
    virtual void v016() = 0; virtual void v017() = 0; virtual void v018() = 0; virtual void v019() = 0;
    virtual void v020() = 0; virtual void v021() = 0; virtual void v022() = 0; virtual void v023() = 0;
    virtual void v024() = 0; virtual void v025() = 0; virtual void v026() = 0; virtual void v027() = 0;
    virtual void v028() = 0; virtual void v029() = 0; virtual void v030() = 0; virtual void v031() = 0;
    virtual void v032() = 0; virtual void v033() = 0; virtual void v034() = 0; virtual void v035() = 0;
    virtual void v036() = 0; virtual void v037() = 0; virtual void v038() = 0; virtual void v039() = 0;
    virtual void v040() = 0; virtual void v041() = 0; virtual void v042() = 0; virtual void v043() = 0;
    virtual void v044() = 0; virtual void v045() = 0; virtual void v046() = 0; virtual void v047() = 0;
    virtual void v048() = 0; virtual void v049() = 0; virtual void v050() = 0; virtual void v051() = 0;
    virtual void v052() = 0; virtual void v053() = 0; virtual void v054() = 0; virtual void v055() = 0;
    virtual void v056() = 0; virtual void v057() = 0; virtual void v058() = 0; virtual void v059() = 0;
    virtual void v060() = 0; virtual void v061() = 0; virtual void v062() = 0; virtual void v063() = 0;
    virtual void v064() = 0; virtual void v065() = 0; virtual void v066() = 0; virtual void v067() = 0;
    virtual void v068() = 0; virtual void v069() = 0; virtual void v070() = 0; virtual void v071() = 0;
    virtual void v072() = 0; virtual void v073() = 0; virtual void v074() = 0; virtual void v075() = 0;
    virtual void v076() = 0; virtual void v077() = 0; virtual void v078() = 0; virtual void v079() = 0;
    virtual void v080() = 0; virtual void v081() = 0; virtual void v082() = 0; virtual void v083() = 0;
    virtual void v084() = 0; virtual void v085() = 0; virtual void v086() = 0; virtual void v087() = 0;
    virtual void v088() = 0; virtual void v089() = 0; virtual void v090() = 0; virtual void v091() = 0;
    virtual void v092() = 0; virtual void v093() = 0; virtual void v094() = 0; virtual void v095() = 0;
    virtual void v096() = 0; virtual void v097() = 0; virtual void v098() = 0; virtual void v099() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0;
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0;
    virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0;
    virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0;
    virtual void v168() = 0; virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0;
    virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0;
    virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0;
    virtual void v184() = 0; virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0;
    virtual void v188() = 0; virtual void v189() = 0; virtual void v190() = 0; virtual void v191() = 0;
    virtual void v192() = 0; virtual void v193() = 0; virtual void v194() = 0; virtual void v195() = 0;
    virtual void v196() = 0; virtual void v197() = 0; virtual void v198() = 0; virtual void v199() = 0;
    virtual void v200() = 0; virtual void v201() = 0; virtual void v202() = 0; virtual void v203() = 0;
    virtual void v204() = 0; virtual void v205() = 0; virtual void v206() = 0; virtual void v207() = 0;
    virtual void v208() = 0; virtual void v209() = 0; virtual void v210() = 0; virtual void v211() = 0;
    virtual void v212() = 0; virtual void v213() = 0; virtual void v214() = 0; virtual void v215() = 0;
    virtual void v216() = 0; virtual void v217() = 0; virtual void v218() = 0; virtual void v219() = 0;
    virtual void v220() = 0; virtual void v221() = 0; virtual void v222() = 0; virtual void v223() = 0;
    virtual void v224() = 0; virtual void v225() = 0; virtual void v226() = 0; virtual void v227() = 0;
    virtual void v228() = 0; virtual void v229() = 0; virtual void v230() = 0; virtual void v231() = 0;
    virtual void v232() = 0; virtual void v233() = 0; virtual void v234() = 0; virtual void v235() = 0;
    virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0; virtual void v239() = 0;
    virtual void v240() = 0; virtual void v241() = 0; virtual void v242() = 0; virtual void v243() = 0;
    virtual void v244() = 0; virtual void v245() = 0; virtual void v246() = 0; virtual void v247() = 0;
    virtual void v248() = 0; virtual void v249() = 0; virtual void v250() = 0; virtual void v251() = 0;
    virtual void v252() = 0;
    virtual void Call7E8() = 0; // +0x7e8 (slot 253)
};

// @decomp va=0x140b385c0 symbol=Thunk_Sub499_V7E8 status=cleaned name=sub_140b385c0 subsys=particles
extern "C" void Thunk_Sub499_V7E8(u8* self) {
    ((IVFunc7E8Attr2*)(self - 0x499))->Call7E8();
}

// @decomp va=0x140acf810 symbol=shared_vfunc_acf810 status=cleaned name=shared_vfunc_acf810 subsys=particles
extern "C" u32 shared_vfunc_acf810(u8* self) {
    return 1u << *(u32*)(self + 0x70);
}

// @decomp va=0x140ad1aa0 symbol=shared_vfunc_ad1aa0 status=cleaned name=shared_vfunc_ad1aa0 subsys=particles
extern "C" u32 shared_vfunc_ad1aa0(u8* self) {
    return 1u << *(u32*)(self + 0x74);
}

// @decomp va=0x140b1d1c0 symbol=SQRef_AddRefReturn status=cleaned name=sub_140b1d1c0 subsys=particles
extern "C" void* SQRef_AddRefReturn(u8* self) {
    (*(s32*)(*(u8**)(self + 8) + 8))++;
    return self;
}

// @decomp va=0x140b37c50 symbol=ZeroPtr_ReturnSelf status=cleaned name=sub_140b37c50 subsys=particles
extern "C" void* ZeroPtr_ReturnSelf(u64* self) {
    *self = 0;
    return self;
}

// @decomp va=0x140b44770 symbol=shared_vfunc_b44770 status=cleaned name=shared_vfunc_b44770 subsys=particles
extern "C" void shared_vfunc_b44770(u8* self, u64* pSrc) {
    *(u64*)(self + 0xe4) = *pSrc;
}

// @decomp va=0x140b564a0 symbol=shared_vfunc_b564a0 status=cleaned name=shared_vfunc_b564a0 subsys=particles
extern "C" bool shared_vfunc_b564a0(u8* self) {
    return *(s32*)(self + 0x17fc) == 0;
}

// @decomp va=0x140b72600 symbol=CCollisionProperty_vfunc_21 status=cleaned name=CCollisionProperty::vfunc_21 subsys=particles
extern "C" s32 CCollisionProperty_vfunc_21(u8* self) {
    return *(s32*)(*(u8**)(self + 8) + 0x3a4);
}

// @decomp va=0x140b73850 symbol=CCollisionProperty_vfunc_9 status=cleaned name=CCollisionProperty::vfunc_9 subsys=particles
extern "C" void CCollisionProperty_vfunc_9(u8* self) {
    (*(IVFuncCollAttr2**)(self + 8))->Call58();
}

// @decomp va=0x140b73860 symbol=CCollisionProperty_vfunc_12 status=cleaned name=CCollisionProperty::vfunc_12 subsys=particles
extern "C" void CCollisionProperty_vfunc_12(u8* self) {
    (*(IVFuncCollAttr2**)(self + 8))->Call68();
}

// @decomp va=0x140b73870 symbol=CCollisionProperty_vfunc_8 status=cleaned name=CCollisionProperty::vfunc_8 subsys=particles
extern "C" void CCollisionProperty_vfunc_8(u8* self) {
    (*(IVFuncCollAttr2**)(self + 8))->Call50();
}

// @decomp va=0x140b73880 symbol=CCollisionProperty_vfunc_11 status=cleaned name=CCollisionProperty::vfunc_11 subsys=particles
extern "C" void CCollisionProperty_vfunc_11(u8* self) {
    (*(IVFuncCollAttr2**)(self + 8))->Call60();
}

// @decomp va=0x140bcbba0 symbol=Thunk_Sub40_V0 status=cleaned name=sub_140bcbba0 subsys=particles
extern "C" void Thunk_Sub40_V0(u8* self) {
    ((IVFunc0Attr2*)(self - 0x40))->Call0();
}

// @decomp va=0x140b3d3c0 symbol=CActivityDataOps_vfunc_2 status=cleaned name=CActivityDataOps::vfunc_2 subsys=particles
extern "C" bool CActivityDataOps_vfunc_2(void* self, s32** ppAct) {
    return **ppAct == 0;
}

// @decomp va=0x140b3d3d0 symbol=CActivityDataOps_vfunc_3 status=cleaned name=CActivityDataOps::vfunc_3 subsys=particles
extern "C" void CActivityDataOps_vfunc_3(void* self, s32** ppAct) {
    **ppAct = 0;
}

// @decomp va=0x140b61c70 symbol=Thunk_V1B0 status=cleaned name=sub_140b61c70 subsys=particles
extern "C" void Thunk_V1B0(IVFunc1B0Attr2* self) {
    self->Call1B0();
}

// @decomp va=0x140b60a10 symbol=Entity_CheckSlot2 status=cleaned name=sub_140b60a10 subsys=particles
extern "C" void Entity_CheckSlot2(void* self, u32 nSlot) {
    if (nSlot <= 2u) {
        Entity_HandleSlotAttr2(self, nSlot);
        return;
    }
    DevWarning_8ddb70(g_szSlot2ErrAttr2);
}

// @decomp va=0x140bd5dc0 symbol=CPhysObjSaveRestoreOps_vfunc_2 status=cleaned name=CPhysObjSaveRestoreOps::vfunc_2 subsys=particles
extern "C" bool CPhysObjSaveRestoreOps_vfunc_2(void* self, u8* pSaveData) {
    u8* pDesc = *(u8**)(pSaveData + 0x10);
    void** ppObjs = *(void***)pSaveData;
    s64 nCount = *(u16*)(pDesc + 0x14);
    if (nCount != 0) {
        s64 i = 0;
        do {
            if (ppObjs[i] != 0) {
                return false;
            }
            ++i;
        } while (i < nCount);
    }
    return true;
}

// @decomp va=0x140b66680 symbol=CBaseGrenade_vfunc_128 status=cleaned name=CBaseGrenade::vfunc_128 subsys=particles
extern "C" void CBaseGrenade_vfunc_128(void* self, IVFunc2E8ObjAttr2* pTarget, void* pArg2, s32 nMode, u8 bFlags) {
    if ((bFlags & 1) && nMode == 3 && pTarget) {
        pTarget->Call2E8();
    }
}


// ============================================================================
// Additional Particle & Entity Attribute Accessors
// ============================================================================

struct SCopy16Attr4 { u8 b[16]; };

// @decomp va=0x140acad30 symbol=shared_vfunc_acad30 status=cleaned name=shared_vfunc_acad30 subsys=particles
extern "C" void shared_vfunc_acad30(void* self, u8* pDst, const SCopy16Attr4* pSrc) {
    *(SCopy16Attr4*)(pDst + 0x70) = *pSrc;
}

// @decomp va=0x140b38a30 symbol=shared_vfunc_b38a30 status=cleaned name=shared_vfunc_b38a30 subsys=particles
extern "C" f32 shared_vfunc_b38a30(const u8* self) {
    return *(const f32*)(self + 0xce0);
}

// @decomp va=0x140b445d0 symbol=shared_vfunc_b445d0 status=cleaned name=shared_vfunc_b445d0 subsys=particles
extern "C" void shared_vfunc_b445d0(u8* self, f32 val) {
    *(f32*)(self + 0x9c) = val;
}

// @decomp va=0x140b445e0 symbol=shared_vfunc_b445e0 status=cleaned name=shared_vfunc_b445e0 subsys=particles
extern "C" void shared_vfunc_b445e0(u8* self, f32 val) {
    *(f32*)(self + 0xa0) = val;
}

// @decomp va=0x140b445f0 symbol=shared_vfunc_b445f0 status=cleaned name=shared_vfunc_b445f0 subsys=particles
extern "C" void shared_vfunc_b445f0(u8* self, f32 val) {
    *(f32*)(self + 0xa4) = val;
}

// @decomp va=0x140b44600 symbol=shared_vfunc_b44600 status=cleaned name=shared_vfunc_b44600 subsys=particles
extern "C" f32 shared_vfunc_b44600(const u8* self) {
    return *(const f32*)(self + 0x9c);
}

// @decomp va=0x140b44610 symbol=shared_vfunc_b44610 status=cleaned name=shared_vfunc_b44610 subsys=particles
extern "C" f32 shared_vfunc_b44610(const u8* self) {
    return *(const f32*)(self + 0xa0);
}

// @decomp va=0x140b44620 symbol=shared_vfunc_b44620 status=cleaned name=shared_vfunc_b44620 subsys=particles
extern "C" f32 shared_vfunc_b44620(const u8* self) {
    return *(const f32*)(self + 0xa4);
}

// @decomp va=0x140b44630 symbol=shared_vfunc_b44630 status=cleaned name=shared_vfunc_b44630 subsys=particles
extern "C" f32 shared_vfunc_b44630(const u8* self) {
    return *(const f32*)(self + 0xa8);
}

// @decomp va=0x140b44640 symbol=shared_vfunc_b44640 status=cleaned name=shared_vfunc_b44640 subsys=particles
extern "C" void shared_vfunc_b44640(u8* self, f32 val) {
    *(f32*)(self + 0xe0) = val;
}

// @decomp va=0x140b44650 symbol=shared_vfunc_b44650 status=cleaned name=shared_vfunc_b44650 subsys=particles
extern "C" void shared_vfunc_b44650(u8* self, f32 val) {
    *(f32*)(self + 0xdc) = val;
}

// @decomp va=0x140b44660 symbol=shared_vfunc_b44660 status=cleaned name=shared_vfunc_b44660 subsys=particles
extern "C" f32 shared_vfunc_b44660(const u8* self) {
    return *(const f32*)(self + 0xe0);
}

// @decomp va=0x140b44670 symbol=shared_vfunc_b44670 status=cleaned name=shared_vfunc_b44670 subsys=particles
extern "C" f32 shared_vfunc_b44670(const u8* self) {
    return *(const f32*)(self + 0xdc);
}

// @decomp va=0x140b60a30 symbol=shared_vfunc_b60a30 status=cleaned name=shared_vfunc_b60a30 subsys=particles
extern "C" f32 shared_vfunc_b60a30(const u8* self) {
    return *(const f32*)(self + 0x5b8);
}

// @decomp va=0x140b62ec0 symbol=CBaseGrenade_vfunc_147 status=cleaned name=CBaseGrenade::vfunc_147 subsys=particles
extern "C" f32 CBaseGrenade_vfunc_147(const u8* self) {
    return *(const f32*)(self + 0x2548);
}

// @decomp va=0x140af4a80 symbol=ParticleStr_IsEmpty status=cleaned name=sub_140af4a80 subsys=particles
extern "C" bool ParticleStr_IsEmpty(const u16* self) {
    return *self == 0;
}

// @decomp va=0x140b385e0 symbol=Ent_GetFieldPtr554 status=cleaned name=sub_140b385e0 subsys=particles
extern "C" u8* Ent_GetFieldPtr554(u8* self) {
    return self + 0x554;
}

// @decomp va=0x140b385f0 symbol=Ent_GetFieldPtr560 status=cleaned name=sub_140b385f0 subsys=particles
extern "C" u8* Ent_GetFieldPtr560(u8* self) {
    return self + 0x560;
}

// @decomp va=0x140b38b70 symbol=CPlayer_vfunc_349 status=cleaned name=CPlayer::vfunc_349 subsys=particles
extern "C" u8 CPlayer_vfunc_349(const u8* self) {
    return self[0x67b8];
}

// @decomp va=0x140b44690 symbol=shared_vfunc_b44690 status=cleaned name=shared_vfunc_b44690 subsys=particles
extern "C" void shared_vfunc_b44690(u8* self, u64 val) {
    *(u64*)(self + 0xb8) = val;
}

// @decomp va=0x140b44730 symbol=shared_vfunc_b44730 status=cleaned name=shared_vfunc_b44730 subsys=particles
extern "C" void shared_vfunc_b44730(u8* self, u64 val) {
    *(u64*)(self + 0xd0) = val;
}

// @decomp va=0x140b51dc0 symbol=CProjectile_vfunc_307 status=cleaned name=CProjectile::vfunc_307 subsys=particles
extern "C" void CProjectile_vfunc_307(u8* self) {
    self[0x2401] = 1;
}

// @decomp va=0x140b51dd0 symbol=CProjectile_vfunc_308 status=cleaned name=CProjectile::vfunc_308 subsys=particles
extern "C" void CProjectile_vfunc_308(u8* self) {
    self[0x2401] = 0;
}

// @decomp va=0x140b52e50 symbol=shared_vfunc_b52e50 status=cleaned name=shared_vfunc_b52e50 subsys=particles
extern "C" u8* shared_vfunc_b52e50(u8* self) {
    return self + 0x1688;
}
