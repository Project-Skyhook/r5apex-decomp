// Particle Operators, Emitters & Parameter Copy Helpers
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cmath>

struct CParticleCollectionOp
{
    u8 _pad00[0x50];
    f32 m_flCurTime;             // +0x50
    u8 _pad54[0x0c];
    f32 m_flDt;                  // +0x60
    u8 _pad64[0x69c];
    u32 m_nRandomCounter;        // +0x700
    u32 m_nRandomSeed;           // +0x704
};

struct CParticleEmitterCtx
{
    u8 _pad00[0x0c];
    f32 m_flStartTime;           // +0x0c
    u8 m_bEmit;                  // +0x10
};

struct CDistanceEmitterCtx
{
    u8 _pad00[0x10];
    f32 m_flEmitAccum;           // +0x10
    u8 _pad14[0x04];
    u8 m_bFirstUpdate;           // +0x18
    u8 m_bHasControlPoint;       // +0x19
};

struct CRestartDurationCtx
{
    f32 m_flElapsed;             // +0x00
    f32 m_flDuration;            // +0x04
};

struct COP_ContinuousEmitter
{
    u8 _pad00[0x70];
    f32 m_flStartTime;           // +0x70
    f32 m_flEmitRate;            // +0x74
    f32 m_flEmitDuration;        // +0x78
    u8 _pad7c[0x10];
    u8 m_bScalePerParticle;      // +0x8c
};

struct COP_NoiseEmitter
{
    u8 _pad00[0x70];
    f32 m_flStartTime;           // +0x70
    f32 m_flEmitDuration;        // +0x74
};

struct COP_DistanceEmitter
{
    u8 _pad00[0x78];
    s32 m_nControlPoint;         // +0x78
};

struct COP_RestartAfterDuration
{
    u8 _pad00[0x70];
    f32 m_flDurationMin;         // +0x70
    f32 m_flDurationMax;         // +0x74
};

struct COP_ColorInterpolate
{
    u8 _pad00[0x70];
    Color32 m_ColorFade;         // +0x70
    u8 _pad74[0x10];
    Vector m_vecFadeColor;       // +0x84
};

struct COP_RemapSpeed
{
    u8 _pad00[0x70];
    f32 m_flInputMin;            // +0x70
    f32 m_flInputMax;            // +0x74
};

struct COP_SpinOp
{
    u8 _pad00[0x74];
    f32 m_flSpinRateMin;         // +0x74
    u8 _pad78[0x04];
    u8 m_bSpinDir;               // +0x7c
    u8 _pad7d[0x03];
    f32 m_flSpinRateMax;         // +0x80
    f32 m_flSpinRateExp;         // +0x84
};

struct COP_CPPair70
{
    u8 _pad00[0x84];
    s32 m_nCPStart;              // +0x84
    s32 m_nCPEnd;                // +0x88
};

struct COP_CPPair94
{
    u8 _pad00[0x94];
    s32 m_nCPStart;              // +0x94
    s32 m_nCPEnd;                // +0x98
};

struct COP_SetCPPositions
{
    u8 _pad00[0x70];
    s32 m_nCP1;                  // +0x70
    u8 _pad74[0x10];
    s32 m_nCP2;                  // +0x84
    u8 _pad88[0x10];
    s32 m_nCP3;                  // +0x98
    u8 _pad9c[0x10];
    s32 m_nCP4;                  // +0xac
    u8 _padb0[0x10];
    u8 m_bUseLocal;              // +0xc0
    u8 _padc1[0x03];
    s32 m_nHeadLocation;         // +0xc4
};

struct COP_LockToPath
{
    u8 _pad00[0x84];
    u8 m_bUseEndCP;              // +0x84
    u8 _pad85[0x03];
    s32 m_nPointCount;           // +0x88
    s32 m_nStartCP;              // +0x8c
    s32 m_nEndCP;                // +0x90
};

struct SQueryTraceOut
{
    f32 m_flFraction;            // +0x00
    u8 m_bStartSolid;            // +0x04
    u8 _pad05[0x03];
    Vector m_vecEndPos;          // +0x08
};

struct SOpCopy24 { u8 m_data[0x18]; };
struct SOpCopy44 { u8 m_data[0x2c]; };
struct SOpCopy56 { u8 m_data[0x38]; };
struct SOpCopy60 { u8 m_data[0x3c]; };
struct SOpCopy68 { u8 m_data[0x44]; };

struct SOpTargetB0_24 { u8 _pad00[0xb0]; SOpCopy24 m_data; };
struct SOpTarget70_44 { u8 _pad00[0x70]; SOpCopy44 m_data; };
struct SOpTargetB0_56 { u8 _pad00[0xb0]; SOpCopy56 m_data; };
struct SOpTarget78_60 { u8 _pad00[0x78]; SOpCopy60 m_data; };
struct SOpTargetB8_68 { u8 _pad00[0xb8]; SOpCopy68 m_data; };

struct SOpFields16 { u32 f0, f1, f2, f3; };
struct SOpTarget70_16 { u8 _pad00[0x70]; u32 f0, f1, f2, f3; };

struct SOpFields21 { u32 f0, f1, f2, f3, f4; u8 b5; };
struct SOpTarget70_21 { u8 _pad00[0x70]; u32 f0, f1, f2, f3, f4; u8 b5; };

struct SOpFieldsB2U4 { u8 b0, b1; u16 _pad2; u32 f0, f1, f2, f3; };
struct SOpTarget78_B2U4 { u8 _pad00[0x78]; u8 b0, b1; u16 _pad2; u32 f0, f1, f2, f3; };

struct SOpFieldsU7 { u32 f0, f1, f2, f3, f4, f5, f6; };
struct SOpTarget70_U7 { u8 _pad00[0x70]; u32 f0, f1, f2, f3, f4, f5, f6; };

struct SOpFieldsB2U6 { u8 b0, b1; u16 _pad2; u32 f0, f1, f2, f3, f4, f5; };
struct SOpTarget70_B2U6 { u8 _pad00[0x70]; u8 b0, b1; u16 _pad2; u32 f0, f1, f2, f3, f4, f5; };

struct SOpFieldsU2B1U5 { u32 f0, f1; u8 b2; u8 _pad9[3]; u32 f3, f4, f5, f6, f7; };
struct SOpTarget70_U2B1U5 { u8 _pad00[0x70]; u32 f0, f1; u8 b2; u8 _pad9[3]; u32 f3, f4, f5, f6, f7; };

struct SOpFieldsU7B1 { u32 f0, f1, f2, f3, f4, f5, f6; u8 b7; };
struct SOpTarget78_U7B1 { u8 _pad00[0x78]; u32 f0, f1, f2, f3, f4, f5, f6; u8 b7; };

struct SOpFieldsU6B2 { u32 f0, f1, f2, f3, f4, f5; u8 b6, b7; };
struct SOpTarget78_U6B2 { u8 _pad00[0x78]; u32 f0, f1, f2, f3, f4, f5; u8 b6, b7; };

struct SOpFieldsU9 { u32 f0, f1, f2, f3, f4, f5, f6, f7, f8; };
struct SOpTarget70_U9 { u8 _pad00[0x70]; u32 f0, f1, f2, f3, f4, f5, f6, f7, f8; };

extern "C" {
extern const f32 g_ParticleRandTable[4096];
extern Vector g_vecZeroDefault;
extern Vector g_vecDefaultHitPos;

void CParticleCollection_GetCPPosAtTime(CParticleCollectionOp* pParticles, s32 nCP, f32 flTime, void* pOut);
void COP_SpinHelper(f32 flMax, f32 flExp, f32 flMin, u8 bDir, s32 nAttr, CParticleCollectionOp* pParticles, f32 flDt);
}

// @decomp va=0x140afc150 symbol=CParticleOpDef_Copy24 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy24(void* self, SOpTargetB0_24* pDst, const SOpCopy24* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae7510 symbol=CParticleOpDef_Copy16 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy16(void* self, SOpTarget70_16* pDst, const SOpFields16* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
}

// @decomp va=0x140ae6550 symbol=CParticleOpDef_Copy44 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy44(void* self, SOpTarget70_44* pDst, const SOpCopy44* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae6a60 symbol=CParticleOpDef_Copy21 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy21(void* self, SOpTarget70_21* pDst, const SOpFields21* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->b5 = pSrc->b5;
}

// @decomp va=0x140afc570 symbol=CParticleOpDef_Copy56 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy56(void* self, SOpTargetB0_56* pDst, const SOpCopy56* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ac5150 symbol=CParticleOpDef_CopyB2U4 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyB2U4(void* self, SOpTarget78_B2U4* pDst, const SOpFieldsB2U4* pSrc)
{
    pDst->b0 = pSrc->b0;
    pDst->b1 = pSrc->b1;
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
}

// @decomp va=0x140ac71a0 symbol=CParticleOpDef_Copy60 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy60(void* self, SOpTarget78_60* pDst, const SOpCopy60* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae9ed0 symbol=CParticleOpDef_CopyU7 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU7(void* self, SOpTarget70_U7* pDst, const SOpFieldsU7* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->f6 = pSrc->f6;
}

// @decomp va=0x140afc8b0 symbol=CParticleOpDef_Copy68 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy68(void* self, SOpTargetB8_68* pDst, const SOpCopy68* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae8ec0 symbol=CParticleOpDef_CopyB2U6 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyB2U6(void* self, SOpTarget70_B2U6* pDst, const SOpFieldsB2U6* pSrc)
{
    pDst->b0 = pSrc->b0;
    pDst->b1 = pSrc->b1;
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
}

// @decomp va=0x140ae5a30 symbol=CParticleOpDef_CopyU2B1U5 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU2B1U5(void* self, SOpTarget70_U2B1U5* pDst, const SOpFieldsU2B1U5* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->b2 = pSrc->b2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->f6 = pSrc->f6;
    pDst->f7 = pSrc->f7;
}

// @decomp va=0x140ac2cb0 symbol=CParticleOpDef_CopyU7B1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU7B1(void* self, SOpTarget78_U7B1* pDst, const SOpFieldsU7B1* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->f6 = pSrc->f6;
    pDst->b7 = pSrc->b7;
}

// @decomp va=0x140ac34c0 symbol=CParticleOpDef_CopyU6B2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU6B2(void* self, SOpTarget78_U6B2* pDst, const SOpFieldsU6B2* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->b6 = pSrc->b6;
    pDst->b7 = pSrc->b7;
}

// @decomp va=0x140ae9ac0 symbol=CParticleOpDef_CopyU9 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU9(void* self, SOpTarget70_U9* pDst, const SOpFieldsU9* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->f6 = pSrc->f6;
    pDst->f7 = pSrc->f7;
    pDst->f8 = pSrc->f8;
}

// @decomp va=0x140ad2030 symbol=COP_RemapSpeed_InitParams status=cleaned name=C_OP_RemapSpeed::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RemapSpeed_InitParams(COP_RemapSpeed* self)
{
    self->m_flInputMin = (f32)((0.001 > (f64)self->m_flInputMin) ? 0.001 : (f64)self->m_flInputMin);
    self->m_flInputMax = (f32)((0.001 > (f64)self->m_flInputMax) ? 0.001 : (f64)self->m_flInputMax);
}

// @decomp va=0x140ad4f30 symbol=COP_Spin_Operate status=cleaned name=C_OP_Spin::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_Spin_Operate(
    const COP_SpinOp* self, CParticleCollectionOp* pParticles, f32 flDt)
{
    COP_SpinHelper(self->m_flSpinRateMax, self->m_flSpinRateExp, self->m_flSpinRateMin,
                   self->m_bSpinDir, 4, pParticles, flDt);
}

// @decomp va=0x140ad4f90 symbol=COP_SpinYaw_Operate status=cleaned name=C_OP_SpinYaw::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_SpinYaw_Operate(
    const COP_SpinOp* self, CParticleCollectionOp* pParticles, f32 flDt)
{
    COP_SpinHelper(self->m_flSpinRateMax, self->m_flSpinRateExp, self->m_flSpinRateMin,
                   self->m_bSpinDir, 12, pParticles, flDt);
}

// @decomp va=0x140adf530 symbol=COP_LockToPath_GetCPMask status=cleaned name=C_OP_LockToSavedSequentialPath::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 COP_LockToPath_GetCPMask(const COP_LockToPath* self)
{
    u64 nStartMask = (1ULL << self->m_nStartCP) - 1ULL;
    u64 nEndMask = self->m_bUseEndCP ? ~0ULL : ((1ULL << (self->m_nEndCP + 1)) - 1ULL);
    return ~nStartMask & nEndMask;
}

// @decomp va=0x140adf630 symbol=COP_LockToPath_InitContext status=cleaned name=C_OP_LockToSavedSequentialPath::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void COP_LockToPath_InitContext(
    const COP_LockToPath* self, void* pParticles, Vector* pOutPoints)
{
    for (s32 i = 0; i < self->m_nPointCount; ++i)
    {
        pOutPoints[i].x = g_vecZeroDefault.x;
        pOutPoints[i].y = g_vecZeroDefault.y;
        pOutPoints[i].z = g_vecZeroDefault.z;
    }
}

// @decomp va=0x140b199a0 symbol=CDefaultParticleQuery_TraceLine status=cleaned name=C_DefaultParticleSystemQuery::vfunc_15 subsys=particles
extern "C" DECOMP_NOINLINE bool CDefaultParticleQuery_TraceLine(
    void* self, void* pUnused, SQueryTraceOut* pOut)
{
    pOut->m_flFraction = 1.0f;
    pOut->m_bStartSolid = 0;
    pOut->m_vecEndPos.x = g_vecDefaultHitPos.x;
    pOut->m_vecEndPos.y = g_vecDefaultHitPos.y;
    pOut->m_vecEndPos.z = g_vecDefaultHitPos.z;
    return true;
}
