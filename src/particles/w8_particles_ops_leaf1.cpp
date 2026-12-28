// Pure-leaf particle simulation operators (SIMD cull, scalar/vector remap & lerp, decay).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>

extern "C" {
extern const __m128 g_FourZeros_14130d870; // {0,0,0,0}
extern const __m128 g_FourOnes_14130d930;  // {1,1,1,1}
extern const __m128 g_FourTwos_14130c860;  // {2,2,2,2}
extern const __m128 g_FourThrees_14130d8a0;// {3,3,3,3}
extern const __m128 g_FourPointFives_14130d8b0; // {0.5,0.5,0.5,0.5}
}

struct CParticleDefLeaf
{
    u8 _pad00[0xe0];
    s32 m_nMaxParticles; // +0xe0
};

struct CControlPointLeaf
{
    f32 m_flPos[3];      // +0x00
    u8 _pad0c[0x64];
}; // size 0x70

struct CParticleCollLeaf
{
    u8 _pad00[0x30];
    __m128 m_fl4CurTime;          // +0x30
    u8 _pad40[0x0c];
    s32 m_nPaddedActiveParticles; // +0x4c
    f32 m_flCurTime;              // +0x50
    u8 _pad54[0x08];
    s32 m_nActiveParticles;       // +0x5c
    f32 m_flDt;                   // +0x60
    f32 _pad64;
    f32 m_flPreviousDt;           // +0x68
    u8 _pad6c[0x2c];
    CParticleDefLeaf* m_pDef;     // +0x98
    u8 _padA0[0xac];
    s32 m_nHighestCP;             // +0x14c
    CControlPointLeaf* m_pCPs;    // +0x150
    u8 _pad158[0xd0];
    f32* m_pFloatAttrs[25];       // +0x228
    size_t m_nFloatStrides[25];   // +0x2f0
    f32* m_pInitFloatAttrs[25];   // +0x3b8
    size_t m_nInitFloatStrides[25]; // +0x480
    u8 _pad548[0x1e4];
    s32 m_nNumToDelete;           // +0x72c
    u32* m_pDeleteList;           // +0x730

    FORCEINLINE s32 GetClampedCP(s32 nCP) const
    {
        s32 nMax = m_nHighestCP - 1;
        s32 nUpper = (nCP >= nMax) ? nMax : nCP;
        return (nUpper < 0) ? 0 : ((nCP < nMax) ? nCP : nMax);
    }

    FORCEINLINE __m128* GetVecAttrPtr(s32 nAttr, size_t* pOutStride) const
    {
        *pOutStride = (m_nFloatStrides[nAttr] / 12) * 3;
        return reinterpret_cast<__m128*>(m_pFloatAttrs[nAttr]);
    }
};

static FORCEINLINE void KillParticleLeaf(CParticleCollLeaf* pParticles, s32 nParticle)
{
    pParticles->m_pDeleteList[pParticles->m_nNumToDelete] = static_cast<u32>(nParticle) & 0xffffffu;
    pParticles->m_nNumToDelete++;
}

static FORCEINLINE void KillParticlesMask4(CParticleCollLeaf* pParticles, s32 nBase, s32 nMask)
{
    if (nMask)
    {
        if (nMask & 1) KillParticleLeaf(pParticles, nBase + 0);
        if (nMask & 2) KillParticleLeaf(pParticles, nBase + 1);
        if (nMask & 4) KillParticleLeaf(pParticles, nBase + 2);
        if (nMask & 8) KillParticleLeaf(pParticles, nBase + 3);
    }
}

static FORCEINLINE f32 Min1Leaf(f32 x)
{
    f32 one = 1.0f;
    return one < x ? one : x;
}

static FORCEINLINE f32 RemapClamp01(f32 t)
{
    f32 hi = 1.0f;
    f32 lo = 0.0f;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(lo)), _mm_set_ss(hi)));
}

static FORCEINLINE f32 ClampLeaf(f32 x, f32 lo, f32 hi)
{
    __m128 vx = _mm_set_ss(x);
    vx = _mm_max_ss(vx, _mm_set_ss(lo));
    vx = _mm_min_ss(vx, _mm_set_ss(hi));
    return _mm_cvtss_f32(vx);
}

static FORCEINLINE f32 RemapValClampedLeaf(f32 val, f32 a, f32 b, f32 c, f32 d)
{
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    f32 t = (val - a) / (b - a);
    t = ClampLeaf(t, 0.0f, 1.0f);
    return c + (d - c) * t;
}

struct COP_RemapScalar
{
    u8 _pad00[0x70];
    s32 m_nFieldInput;   // +0x70
    f32 m_flInputMin;    // +0x74
    f32 m_flInputMax;    // +0x78
    s32 m_nFieldOutput;  // +0x7c
    f32 m_flOutputMin;   // +0x80
    f32 m_flOutputMax;   // +0x84
    u8 m_bUseAbs;        // +0x88
    u8 m_bScaleInitial;  // +0x89
};

struct COP_LerpScalar
{
    u8 _pad00[0x70];
    f32 m_flStartTime;   // +0x70
    f32 m_flEndTime;     // +0x74
    s32 m_nFieldOutput;  // +0x78
    f32 m_flOutput;      // +0x7c
};

struct COP_LerpVector
{
    u8 _pad00[0x70];
    f32 m_flStartTime;   // +0x70
    f32 m_flEndTime;     // +0x74
    s32 m_nFieldOutput;  // +0x78
    f32 m_vecOutput[3];  // +0x7c
};

struct COP_RampSplineSimple
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flRate;        // +0x74
    f32 m_flStartTime;   // +0x78
    f32 m_flEndTime;     // +0x7c
    u8 m_bEaseOut;       // +0x80
    u8 _pad81[0x0f];
    __m128 m_fl4Min;     // +0x90
    __m128 m_fl4Max;     // +0xa0
};

struct COP_VelDecay
{
    u8 _pad00[0x70];
    f32 m_flMinVel;      // +0x70
};

struct COP_PlaneCull
{
    u8 _pad00[0x70];
    s32 m_nPlaneControlPoint; // +0x70
    f32 m_flPlaneOffset;      // +0x74
    f32 m_vecPlaneNormal[3];  // +0x78
};

struct COP_DistanceCull
{
    u8 _pad00[0x70];
    s32 m_nControlPoint; // +0x70
    f32 m_flDistance;    // +0x74
    f32 m_vecOffset[3];  // +0x78
    u8 m_bCullInside;    // +0x84
};





// @decomp va=0x140ad3d40 symbol=COP_VelocityDecay_Operate status=cleaned name=C_OP_VelocityDecay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_VelocityDecay_Operate(COP_VelDecay* pOp, CParticleCollLeaf* pParticles)
{
    __m128 fl4Min = _mm_set1_ps(pOp->m_flMinVel);
    __m128 fl4InvDt = _mm_set1_ps(pParticles->m_flPreviousDt);
    size_t nPosStep;
    __m128* pPos = pParticles->GetVecAttrPtr(0, &nPosStep);
    size_t nPrevStep;
    __m128* pPrev = pParticles->GetVecAttrPtr(2, &nPrevStep);
    s32 nCount = pParticles->m_nPaddedActiveParticles << 2;
    for (s32 i = 0; i < nCount; i += 4)
    {
        __m128 dx = _mm_sub_ps(pPos[0], pPrev[0]);
        __m128 dy = _mm_sub_ps(pPos[1], pPrev[1]);
        __m128 dz = _mm_sub_ps(pPos[2], pPrev[2]);
        __m128 distSq = _mm_add_ps(_mm_add_ps(_mm_mul_ps(dy, dy), _mm_mul_ps(dx, dx)), _mm_mul_ps(dz, dz));
        __m128 spd = _mm_mul_ps(_mm_sqrt_ps(distSq), fl4InvDt);
        KillParticlesMask4(pParticles, i, _mm_movemask_ps(_mm_cmple_ps(spd, fl4Min)));
        pPos += nPosStep;
        pPrev += nPrevStep;
    }
}


