// Particle simulation operator initialization and pure-leaf update routines.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <xmmintrin.h>
#include <math.h>
#include <float.h>
#include <emmintrin.h>
#include <intrin.h>

// --- part1_op_vfunc1 ---
namespace detail_part1_op_vfunc1
{
// C_OP_InterpolateRadius initialization routine.


extern "C" const __m128 g_FourTwos_14130c860; // {2.0f, ...}

struct InterpRadiusOp
{
    u8 _pad00[0x70];
    f32 m_flStartTime;  // +0x70
    f32 m_flEndTime;    // +0x74
    u8 _pad78[0x0c];
    f32 m_flBias;       // +0x84
    u8 _pad88[0x08];
    __m128 m_vBiasInv;  // +0x90
    f32 m_flTimeInv;    // +0xa0
};

// Clamps bias (defaulting 0.0 to 0.5, range [0.01, 0.99]), computes reciprocal bias terms, and computes 1/(end-start).
// @decomp va=0x140ad5070 symbol=C_OP_InterpolateRadius_Init_140ad5070 status=cleaned name=C_OP_InterpolateRadius::Init subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_InterpolateRadius_Init_140ad5070(InterpRadiusOp* pOp)
{
    f32 flBias = pOp->m_flBias;
    if (flBias == 0.0f)
        flBias = 0.5f;
    pOp->m_flBias = flBias;
    if (flBias < 0.01f)
        flBias = 0.01f;
    else if (flBias > 0.99f)
        flBias = 0.99f;
    __m128 vb = _mm_set1_ps(flBias);
    __m128 r = _mm_rcp_ps(vb);
    __m128 r2 = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), vb));
    pOp->m_vBiasInv = _mm_sub_ps(r2, g_FourTwos_14130c860);
    f32 dt = pOp->m_flEndTime - pOp->m_flStartTime;
    pOp->m_flTimeInv = (dt == 0.0f) ? 8388608.0f : (1.0f / dt);
}
} // namespace detail_part1_op_vfunc1

// --- particles_ops0 ---
namespace detail_particles_ops0
{
// Zero-call particle operators, control points, and STL heap helpers.


extern f32 g_flRandomFloatsO0[4096];
extern f32 g_flMinNormO0;

extern "C" {

// ---------------------------------------------------------------------------
// 0x140add0a0 (443B) C_OP_InheritFromParentParticles::vfunc_14
// ---------------------------------------------------------------------------
struct CParticleCollectionO0
{
    u8 _pad00[0x5c];
    s32 m_nActiveParticles;     // +0x5c
    u8 _pad60[0x38];
    void* m_pDef;               // +0x98
    u8 _padA0[0xac];
    s32 m_nMaxCP;               // +0x14c
    void* m_pCPs;               // +0x150
    u8 _pad158[0x40];
    CParticleCollectionO0* m_pParent; // +0x198
    u8 _pad1a0[0x88];
    f32* m_pAttrPtrs[24];       // +0x228
    u8 _pad2e8[0x08];
    s64 m_nAttrStrides[24];     // +0x2f0
    u8 _pad3b0[0x350];
    s32 m_nRandomOffset;        // +0x700
    s32 m_nRandomSeed;          // +0x704
};

struct C_OP_InheritFromParentO0
{
    void* vftable;
    u8 _pad08[0x68];
    s32 m_nFieldOutput;         // +0x70
    f32 m_flScale;              // +0x74
    u8 m_bRandomDistribution;   // +0x78
    u8 _pad79[0x03];
    s32 m_nIncrement;           // +0x7c
};


// ---------------------------------------------------------------------------
// 0x140af6fc0 (423B) C_OP_RenderRope::vfunc_5
// ---------------------------------------------------------------------------
struct RopeMatVtblO0
{
    u8 _pad00[0x30];
    s32 (*GetWidth)(void* pSelf);
    u8 _pad38[0x78];
    bool (*IsTranslucent)(void* pSelf);
    u8 _padB8[0x228];
    bool (*NeedsFlag)(void* pSelf);
};

struct RopeDefO0
{
    u8 _pad00[0x30];
    void* m_pMat1;          // +0x30
    u8 _pad38[0x08];
    void* m_pMat2;          // +0x40
    u8 _pad48[0x15f];
    u8 m_bFlag1a7;          // +0x1a7
    u8 m_bFlag1a8;          // +0x1a8
    u8 _pad1a9[0x22f];
    u8 m_nFlags3d8;         // +0x3d8
};

struct RopeCollO0
{
    u8 _pad00[0x98];
    RopeDefO0* m_pDef;      // +0x98
    u8 _padA0[0x660];
    s32 m_nRandomOffset;    // +0x700
    s32 m_nRandomSeed;      // +0x704
};

struct C_OP_RenderRopeO0
{
    struct {
        u8 _pad00[0xa0];
        bool (*HasOverride)(void* pSelf);
    }* vftable;
    u8 _pad08[0xa8];
    s32 m_nSubdiv;          // +0xb0
    u8 _padB4[0x04];
    f32 m_flTexScale;       // +0xb8
    u8 _padBC[0x28];
    f32 m_flFadeBias;       // +0xe4
    f32 m_flInvWidth;       // +0xe8
};

struct RopeContextO0
{
    s32 m_nCount;           // +0x00
    f32 m_flMin[3];         // +0x04
    f32 m_flMax[3];         // +0x10 (note: qword +0xc)
    u8 _pad1c[0x0c];
    s32 m_nLast;            // +0x28
    f32 m_flRand;           // +0x2c
    u8 m_nFlags;            // +0x30
    u8 _pad31[0x07];
    f32 m_flSubdivs[1];     // +0x38
};


// ---------------------------------------------------------------------------
// 0x140af39c0 (386B)
// ---------------------------------------------------------------------------
struct SortKeyOpO0
{
    u8 _pad00[0xa8];
    s32 m_nValA8;           // +0xa8
    u8 _padAC[0x14];
    s32 m_nMode;            // +0xc0
    u8 m_bByteC4;           // +0xc4
    u8 _padC5[0x0b];
    s32 m_nSubMode;         // +0xd0
    u8 _padD4[0x08];
    s32 m_nRefIndex;        // +0xdc
    u8 _padE0[0x10];
    f32 m_flAlpha;          // +0xf0
    u8 m_bFlagF4;           // +0xf4
};

struct SortKeyDefO0
{
    u8 _pad00[0x0b];
    u8 m_bFlag0b;           // +0x0b
    u8 _pad0c[0x03];
    u8 m_bFlag0f;           // +0x0f
    u8 _pad10[0x20];
    void* m_pMat;           // +0x30
    u8 _pad38[0x5b];
    u8 m_bFlag93;           // +0x93
    u8 _pad94[0x113];
    u8 m_bFlag1a7;          // +0x1a7
    u8 _pad1a8[0x26];
    u8 m_bFlag1ce;          // +0x1ce
    u8 _pad1cf[0x209];
    u8 m_nFlags3d8;         // +0x3d8
};

struct SortMatVtblO0
{
    u8 _pad00[0xb0];
    bool (*IsTranslucent)(void* pSelf);
};


// ---------------------------------------------------------------------------
// 0x140b17ca0 (362B)
// ---------------------------------------------------------------------------
struct Vec3O0 { f32 x, y, z; };

struct CPDataO0
{
    Vec3O0 m_vPos;          // +0x00
    Vec3O0 m_vPrevPos;      // +0x0c
    Vec3O0 m_v18;           // +0x18
    Vec3O0 m_vForward;      // +0x24
    u8 _pad30[0x40];
}; // 0x70

struct CPCollO0
{
    u8 _pad00[0x50];
    f32 m_flCurTime;        // +0x50
    u8 _pad54[0x18];
    f32 m_flDt;             // +0x6c
    u8 _pad70[0xdc];
    s32 m_nMaxCP;           // +0x14c
    CPDataO0* m_pCPs;       // +0x150
};


// ---------------------------------------------------------------------------
// 0x140b17e10 (310B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140af33d0 (309B)
// ---------------------------------------------------------------------------
struct FrustumPairO0
{
    s32 m_nCP;
    s32 m_nEndCP;
};

struct FrustumDefO0
{
    u8 _pad00[0x1a7];
    u8 m_bFlag1a7;          // +0x1a7
};

struct FrustumCollO0
{
    u8 _pad00[0x98];
    FrustumDefO0* m_pDef;   // +0x98
    u8 _padA0[0xac];
    s32 m_nMaxCP;           // +0x14c
    CPDataO0* m_pCPs;       // +0x150
};


// ---------------------------------------------------------------------------
// 0x140b081b0 (304B) std::sort_heap for 16-byte struct keyed by s32
// 0x140b08090 (286B) std::make_heap for 16-byte struct keyed by s32
// ---------------------------------------------------------------------------
struct HeapElem16O0
{
    s32 key;
    u32 b;
    u32 c;
    u32 d;
};

__forceinline void PushHeapHoleO0(HeapElem16O0* pFirst, ptrdiff_t nHole, ptrdiff_t nTop, HeapElem16O0&& val)
{
    for (ptrdiff_t nIdx = (nHole - 1) >> 1; nTop < nHole && pFirst[nIdx].key < val.key; nIdx = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = val;
}

__forceinline void AdjustHeapO0(HeapElem16O0* pFirst, ptrdiff_t nHole, ptrdiff_t nBottom, HeapElem16O0&& val)
{
    ptrdiff_t nTop = nHole;
    ptrdiff_t nIdx = nHole;
    ptrdiff_t nMaxSeq = (nBottom - 1) >> 1;
    while (nIdx < nMaxSeq)
    {
        nIdx = 2 * nIdx + 2;
        if (pFirst[nIdx].key < pFirst[nIdx - 1].key)
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nMaxSeq && nBottom % 2 == 0)
    {
        pFirst[nHole] = pFirst[nBottom - 1];
        nHole = nBottom - 1;
    }
    PushHeapHoleO0(pFirst, nHole, nTop, static_cast<HeapElem16O0&&>(val));
}


// @decomp va=0x140b08090 symbol=MakeHeap_Elem16O0 status=cleaned name=MakeHeap_Elem16O0 subsys=particles
void MakeHeap_Elem16O0(HeapElem16O0* pFirst, HeapElem16O0* pLast)
{
    ptrdiff_t nBottom = pLast - pFirst;
    for (ptrdiff_t nHole = nBottom >> 1; nHole > 0; )
    {
        --nHole;
        HeapElem16O0 val = pFirst[nHole];
        AdjustHeapO0(pFirst, nHole, nBottom, static_cast<HeapElem16O0&&>(val));
    }
}

// ---------------------------------------------------------------------------
// 0x140b12240 (259B)
// ---------------------------------------------------------------------------
struct BatchWriterVtblO0
{
    u8 _pad00[0x120];
    void (*WriteScalar)(void* pSelf, void* pCtx, s32 nStart, s32 nCount, s32 nArg, void* pPtr);
    void (*WriteSimd)(void* pSelf, void* pCtx, s32 nStart, s32 nCount, s32 nArg, void* pPtr);
};

// @decomp va=0x140b12240 symbol=Particle_DispatchBatchedWriteO0 status=cleaned name=Particle_DispatchBatchedWriteO0 subsys=particles
void Particle_DispatchBatchedWriteO0(void* pThis, void* pCtx, s32 nStart, s32 nCount, s32 nArg, void* pPtr)
{
    if (nCount < 16)
    {
        (*(BatchWriterVtblO0**)pThis)->WriteScalar(pThis, pCtx, nStart, nCount, nArg, pPtr);
        return;
    }

    s32 nRem = nStart & 3;
    if (nRem)
    {
        s32 nHead = 4 - nRem;
        if (nCount < nHead)
            nHead = nCount;
        (*(BatchWriterVtblO0**)pThis)->WriteScalar(pThis, pCtx, nStart, nHead, nArg, pPtr);
        nCount -= nHead;
        nStart += nHead;
    }

    s32 nBlocks = nCount / 4;
    if (nBlocks)
    {
        (*(BatchWriterVtblO0**)pThis)->WriteSimd(pThis, pCtx, nStart / 4, nBlocks, nArg, pPtr);
        s32 nDone = nBlocks * 4;
        nCount -= nDone;
        nStart += nDone;
    }

    if (nCount)
    {
        (*(BatchWriterVtblO0**)pThis)->WriteScalar(pThis, pCtx, nStart, nCount, nArg, pPtr);
    }
}

// ---------------------------------------------------------------------------
// 0x140b13d20 (328B)
// ---------------------------------------------------------------------------
struct OpVecO0
{
    void** m_pElems;        // +0x00
    u8 _pad08[0x10];
    s32 m_nCount;           // +0x18
    u8 _pad1c[0x04];
}; // 0x20

struct OpOffsetVecO0
{
    s64* m_pOffsets;        // +0x00
    u8 _pad08[0x18];
}; // 0x20

struct OpDestroyVtblO0
{
    u8 _pad00[0x30];
    void (*Destroy)(void* pOp, void* pColl, u8* pCtx);
};

struct OpDestroyDefO0
{
    u8 _pad00[0x60];
    struct OpDestroyCollO0* m_pHead; // +0x60
    u8 _pad68[0x34];
    s32 m_nRefCount;        // +0x9c
    u8 _padA0[0x168];
    OpVecO0 m_Ops[6];       // +0x208..0x2c8
    u8 _pad2c8[0x40];
    OpOffsetVecO0 m_Ofs[6]; // +0x308..0x3c8
};

struct OpDestroyCollO0
{
    u8 _pad00[0x98];
    OpDestroyDefO0* m_pDef; // +0x98
    u8 _padA0[0xc0];
    u8* m_pCtxBase;         // +0x160
    u8 _pad168[0x5d0];
    OpDestroyCollO0* m_pNext; // +0x738
    OpDestroyCollO0* m_pPrev; // +0x740
};


// ---------------------------------------------------------------------------
// 0x140af2e20 (122B)
// ---------------------------------------------------------------------------
struct MsgHdrO0
{
    u8 _pad00[0x02];
    u16 m_nArg9;            // +0x02
    u16 m_nSrcOfs;          // +0x04
    u8 _pad06[0x02];
    u16 m_nArg8Ofs;         // +0x08
    u8 _pad0a[0x16];
    u8 m_Block20[0x40];     // +0x20
};

struct TargetCopyO0
{
    u8 _pad00[0x08];
    u8 m_Block08[0x40];     // +0x08
    u8 _pad48[0x10];
    struct {
        struct {
            u8 _pad00[0x10];
            void (*Dispatch)(void* pSelf, void* pDst, void* pArg8, u32 nArg9);
        }* vftable;
    }* m_pHandler;          // +0x58
    u8 _pad60[0x10];
    u8 m_Block70[0x3c];     // +0x70
};

struct Copy3CO0 { u8 data[0x3c]; };
struct Copy40O0 { u8 data[0x40]; };

// @decomp va=0x140af2e20 symbol=Particle_CopyAndDispatchMsgO0 status=cleaned name=Particle_CopyAndDispatchMsgO0 subsys=particles
void Particle_CopyAndDispatchMsgO0(TargetCopyO0* pDst, MsgHdrO0* pMsg)
{
    *(Copy3CO0*)pDst->m_Block70 = *(Copy3CO0*)((u8*)pMsg + pMsg->m_nSrcOfs);
    *(Copy40O0*)pDst->m_Block08 = *(Copy40O0*)pMsg->m_Block20;
    pDst->m_pHandler->vftable->Dispatch(pDst->m_pHandler, pDst, (u8*)pMsg + pMsg->m_nArg8Ofs, pMsg->m_nArg9);
}

} // extern "C"
} // namespace detail_particles_ops0

// --- particles_ops_leaf1 ---
namespace detail_particles_ops_leaf1
{
// Pure-leaf particle simulation operators (SIMD cull, scalar/vector remap & lerp, decay).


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
} // namespace detail_particles_ops_leaf1

// --- particles_ops_leaf2 ---
namespace detail_particles_ops_leaf2
{
// Pure-leaf particle simulation operators (fade, clamp, oscillate, ramp, decay, vector ops).


extern "C" {
extern const __m128 g_FourZeros_14130d870;
extern const __m128 g_FourOnes_14130d930;
extern const __m128 g_FourTwos_14130c860;
extern const __m128 g_FourThrees_14130d8a0;
extern const __m128 g_FourFours_14130cd80;
extern const __m128 g_FourPointFives_14130d8b0;
extern const __m128 g_FourEps_14130d840;       // 1.1920929e-7f
extern const __m128 g_FourAbsMask_14130d8c0;   // 0x7fffffff
extern const __m128 g_FourSignBit_14130d780;   // 0x80000000
extern const __m128 g_FourMagic_14130d1d0;     // 8388608.0f
extern const __m128 g_FourEvenMask_14130d790;  // 0xfffffffe
}

struct CControlPointL2
{
    f32 m_flPos[3];      // +0x00
    f32 m_flPrevPos[3];  // +0x0c
    f32 m_flFwd[3];      // +0x18
    u8 _pad24[0x4c];
}; // size 0x70

struct CParticleCollL2
{
    u8 _pad00[0x30];
    __m128 m_fl4CurTime;          // +0x30
    u8 _pad40[0x0c];
    s32 m_nPaddedActiveParticles; // +0x4c
    f32 m_flCurTime;              // +0x50
    u8 _pad54[0x08];
    s32 m_nActiveParticles;       // +0x5c
    f32 m_flDt;                   // +0x60
    u8 _pad64[0xe8];
    s32 m_nHighestCP;             // +0x14c
    CControlPointL2* m_pCPs;      // +0x150
    u8 _pad158[0xd0];
    f32* m_pFloatAttrs[25];       // +0x228
    size_t m_nFloatStrides[25];   // +0x2f0
    f32* m_pInitFloatAttrs[25];   // +0x3b8
    size_t m_nInitFloatStrides[25]; // +0x480
    u8 _pad548[0x1e4];
    s32 m_nNumToDelete;           // +0x72c
    u32* m_pDeleteList;           // +0x730
};

static FORCEINLINE void KillParticleL2(CParticleCollL2* pParticles, s32 nParticle)
{
    pParticles->m_pDeleteList[pParticles->m_nNumToDelete] = static_cast<u32>(nParticle) & 0xffffffu;
    pParticles->m_nNumToDelete++;
}

static FORCEINLINE void KillParticlesMask4L2(CParticleCollL2* pParticles, s32 nBase, s32 nMask)
{
    if (nMask)
    {
        if (nMask & 1) KillParticleL2(pParticles, nBase + 0);
        if (nMask & 2) KillParticleL2(pParticles, nBase + 1);
        if (nMask & 4) KillParticleL2(pParticles, nBase + 2);
        if (nMask & 8) KillParticleL2(pParticles, nBase + 3);
    }
}

struct COP_FadeSimple
{
    u8 _pad00[0x70];
    f32 m_flFadeTime;    // +0x70
    f32 m_flInvFadeTime; // +0x74
};

struct COP_ClampScalar
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flMin;         // +0x74
    f32 m_flMax;         // +0x78
};

struct COP_ClampVector
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_vecMin[3];     // +0x74
    f32 m_vecMax[3];     // +0x80
};

struct COP_OscScalarSimple
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flRate;        // +0x74
    f32 m_flFrequency;   // +0x78
    f32 m_flOscRate;     // +0x7c
    f32 m_flPhase;       // +0x80
    u8 _pad84[0x0c];
    __m128 m_fl4Min;     // +0x90
    __m128 m_fl4Max;     // +0xa0
};

struct COP_RampLinearSimple
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flRate;        // +0x74
    f32 m_flStartTime;   // +0x78
    f32 m_flEndTime;     // +0x7c
    __m128 m_fl4Min;     // +0x80
    __m128 m_fl4Max;     // +0x90
};

struct COP_AlphaRadiusDecay
{
    u8 _pad00[0x70];
    f32 m_flMinValue;    // +0x70
};

struct COP_NormalizeVec
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flScale;       // +0x74
};

struct COP_RemapCPDirToVec
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    s32 m_nCP;           // +0x74
    f32 m_flScale;       // +0x78
};


// @decomp va=0x140acf6a0 symbol=COP_FadeOutSimple_Operate status=cleaned name=C_OP_FadeOutSimple::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_FadeOutSimple_Operate(COP_FadeSimple* pOp, CParticleCollL2* pParticles)
{
    size_t nCreateStep = pParticles->m_nFloatStrides[8] / 4;
    size_t nLifeStep = pParticles->m_nFloatStrides[1] / 4;
    size_t nInitAlphaStep = pParticles->m_nInitFloatStrides[7] / 4;
    size_t nAlphaStep = pParticles->m_nFloatStrides[7] / 4;
    __m128* pCreate = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[8]);
    __m128* pLife = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[1]);
    __m128* pInitAlpha = reinterpret_cast<__m128*>(pParticles->m_pInitFloatAttrs[7]);
    __m128* pAlpha = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[7]);

    __m128 fl4Start = _mm_set1_ps(1.0f - pOp->m_flFadeTime);
    __m128 fl4CurTime = pParticles->m_fl4CurTime;
    s32 nBlocks = pParticles->m_nPaddedActiveParticles;
    __m128 fl4InvFade = _mm_set1_ps(pOp->m_flInvFadeTime);

    do
    {
        __m128 fl4IsZero = _mm_cmpeq_ps(_mm_setzero_ps(), *pLife);
        __m128 fl4Denom = _mm_or_ps(_mm_and_ps(fl4IsZero, g_FourEps_14130d840), *pLife);
        __m128 fl4Frac = _mm_mul_ps(_mm_rcp_ps(fl4Denom), _mm_sub_ps(fl4CurTime, *pCreate));
        __m128 fl4Mask = _mm_cmplt_ps(fl4Start, fl4Frac);
        if (_mm_movemask_ps(fl4Mask))
        {
            __m128 fl4One = g_FourOnes_14130d930;
            __m128 t = _mm_min_ps(fl4One, _mm_max_ps(g_FourZeros_14130d870, _mm_mul_ps(_mm_sub_ps(fl4Frac, fl4Start), fl4InvFade)));
            __m128 s = _mm_sub_ps(fl4One, _mm_mul_ps(_mm_sub_ps(g_FourThrees_14130d8a0, _mm_mul_ps(g_FourTwos_14130c860, t)), _mm_mul_ps(t, t)));
            __m128 val = _mm_min_ps(_mm_mul_ps(s, *pInitAlpha), *pAlpha);
            *pAlpha = _mm_or_ps(_mm_and_ps(val, fl4Mask), _mm_andnot_ps(fl4Mask, *pAlpha));
        }
        pCreate += nCreateStep;
        pLife += nLifeStep;
        pInitAlpha += nInitAlphaStep;
        pAlpha += nAlphaStep;
    } while (--nBlocks);
}

// @decomp va=0x140acf820 symbol=COP_ClampScalar_Operate status=cleaned name=C_OP_ClampScalar::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_ClampScalar_Operate(COP_ClampScalar* pOp, CParticleCollL2* pParticles, f32 flStrength)
{
    for (s32 i = 0; i < pParticles->m_nActiveParticles; ++i)
    {
        s32 nField = pOp->m_nField;
        f32* pVal = &pParticles->m_pFloatAttrs[nField][(i / 4) * pParticles->m_nFloatStrides[nField] + (i & 3)];
        f32 cur = *pVal;
        f32 clamped = (pOp->m_flMin > cur) ? pOp->m_flMin : ((pOp->m_flMax < cur) ? pOp->m_flMax : cur);
        *pVal = cur + (clamped - cur) * flStrength;
    }
}

// @decomp va=0x140acf8a0 symbol=COP_ClampVector_Operate status=cleaned name=C_OP_ClampVector::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_ClampVector_Operate(COP_ClampVector* pOp, CParticleCollL2* pParticles, f32 flStrength)
{
    for (s32 i = 0; i < pParticles->m_nActiveParticles; ++i)
    {
        s32 nField = pOp->m_nField;
        f32* pVec = &pParticles->m_pFloatAttrs[nField][(i / 4) * pParticles->m_nFloatStrides[nField] + (i & 3)];
        f32 x = pVec[0];
        f32 y = pVec[4];
        f32 z = pVec[8];
        f32 cx = (pOp->m_vecMin[0] > x) ? pOp->m_vecMin[0] : ((pOp->m_vecMax[0] < x) ? pOp->m_vecMax[0] : x);
        f32 cy = (pOp->m_vecMin[1] > y) ? pOp->m_vecMin[1] : ((pOp->m_vecMax[1] < y) ? pOp->m_vecMax[1] : y);
        f32 cz = (pOp->m_vecMin[2] > z) ? pOp->m_vecMin[2] : ((pOp->m_vecMax[2] < z) ? pOp->m_vecMax[2] : z);
        pVec[0] = x + (cx - x) * flStrength;
        pVec[4] = y + (cy - y) * flStrength;
        pVec[8] = z + (cz - z) * flStrength;
    }
}



// @decomp va=0x140ad3bc0 symbol=COP_Decay_Operate status=cleaned name=C_OP_Decay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_Decay_Operate(void* pOp, CParticleCollL2* pParticles)
{
    (void)pOp;
    s32 nCount = pParticles->m_nPaddedActiveParticles << 2;
    size_t nCreateStep = pParticles->m_nFloatStrides[8] / 4;
    size_t nLifeStep = pParticles->m_nFloatStrides[1] / 4;
    __m128 fl4CurTime = pParticles->m_fl4CurTime;
    __m128* pCreate = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[8]);
    __m128* pLife = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[1]);

    for (s32 i = 0; i < nCount; i += 4)
    {
        __m128 fl4Life = *pLife;
        __m128 fl4Age = _mm_sub_ps(fl4CurTime, *pCreate);
        __m128 fl4Dead = _mm_or_ps(_mm_cmple_ps(fl4Life, fl4Age), _mm_cmple_ps(fl4Life, g_FourZeros_14130d870));
        KillParticlesMask4L2(pParticles, i, _mm_movemask_ps(fl4Dead));
        pCreate += nCreateStep;
        pLife += nLifeStep;
    }
}


// @decomp va=0x140ad4050 symbol=COP_RadiusDecay_Operate status=cleaned name=C_OP_RadiusDecay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RadiusDecay_Operate(COP_AlphaRadiusDecay* pOp, CParticleCollL2* pParticles)
{
    __m128 fl4Min = _mm_set1_ps(pOp->m_flMinValue);
    s32 nCount = pParticles->m_nPaddedActiveParticles << 2;
    size_t nRadStep = pParticles->m_nFloatStrides[3] / 4;
    __m128* pRad = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[3]);

    for (s32 i = 0; i < nCount; i += 4)
    {
        KillParticlesMask4L2(pParticles, i, _mm_movemask_ps(_mm_cmple_ps(*pRad, fl4Min)));
        pRad += nRadStep;
    }
}
} // namespace detail_particles_ops_leaf2

// --- particles_ops_v1 ---
namespace detail_particles_ops_v1
{
// Pure-leaf particle operator initialization (vfunc_1) and emitter helpers.


extern "C" {
extern const __m128 g_FourZeros_14130d870;
extern const __m128 g_FourOnes_14130d930;
extern const __m128 g_FourTwos_14130c860;
extern const __m128 g_FourNegMax_14130d850;
extern const __m128 g_FourPosMax_14130d8e0;
extern const f32 g_flMinNormalizeLen_163fea524;
extern const f32 g_flRandomTable_14131bd50[];
extern const u64 g_FadeOutDispatch_1414d1cb0[];
extern const u64 g_FadeOutDispatchHalf_1414d1cb8[];
}

static FORCEINLINE __m128 FourRecip_V1(f32 x)
{
    __m128 v = _mm_set1_ps(x);
    __m128 r = _mm_rcp_ps(v);
    return _mm_sub_ps(_mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), v)), g_FourTwos_14130c860);
}

static FORCEINLINE s32 ClampIntV1(s32 x, s32 lo, s32 hi)
{
    if (x > hi) return hi;
    if (x < lo) return lo;
    return x;
}

static FORCEINLINE f32 ClampFloatV1(f32 x, f32 lo, f32 hi)
{
    if (x < lo) return lo;
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(hi), _mm_set_ss(x)));
}

static FORCEINLINE void NormalizeVecV1(f32* pVec)
{
    f32 x = pVec[0];
    f32 y = pVec[1];
    f32 z = pVec[2];
    f32 len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
    __m128 d = _mm_max_ss(_mm_set_ss(len), _mm_set_ss(g_flMinNormalizeLen_163fea524));
    f32 inv = 1.0f / _mm_cvtss_f32(d);
    pVec[0] = x * inv;
    pVec[1] = y * inv;
    pVec[2] = z * inv;
}

struct CParticleDefV1
{
    u8 _pad00[0xe0];
    s32 m_nMaxParticles; // +0xe0
};

struct CParticleCollV1
{
    u8 _pad00[0x700];
    u32 m_nRandState;    // +0x700
    u32 m_nRandSeed;     // +0x704
};

struct CEmitStateV1
{
    s32 m_nTotalToEmit;  // +0x00
    s32 m_nRemaining;    // +0x04
    u8 m_bEmitting;      // +0x08
    u8 _pad09[0x03];
    f32 m_flTime;        // +0x0c
    f32 m_flStartTime;   // +0x10
    u8 m_bStarted;       // +0x14
};

// @decomp va=0x140ac0320 symbol=CINIT_RemapCPDirToRot_Init status=cleaned name=C_INIT_RemapInitialCPDirectionToRotation::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void CINIT_RemapCPDirToRot_Init(u8* pSelf)
{
    s32 nAxis = *reinterpret_cast<s32*>(pSelf + 0x80);
    if (nAxis > 2) nAxis = 2;
    nAxis = nAxis > 0 ? nAxis : 0;
    *reinterpret_cast<s32*>(pSelf + 0x80) = nAxis;
    if (nAxis == 0)
    {
        *reinterpret_cast<s32*>(pSelf + 0x8c) = 1;
        *reinterpret_cast<s32*>(pSelf + 0x90) = 0;
    }
    else if (nAxis == 1)
    {
        *reinterpret_cast<s32*>(pSelf + 0x8c) = 2;
        *reinterpret_cast<s32*>(pSelf + 0x90) = 0;
    }
    else if (nAxis == 2)
    {
        *reinterpret_cast<s32*>(pSelf + 0x8c) = 2;
        *reinterpret_cast<s32*>(pSelf + 0x90) = 1;
    }
}





// @decomp va=0x140ad2850 symbol=COP_RampScalarLinear_Init status=cleaned name=C_OP_RampScalarLinear::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RampScalarLinear_Init(u8* pSelf)
{
    f32* p = reinterpret_cast<f32*>(pSelf);
    u8 bActive = (p[0x7c / 4] != 0.0f || p[0x80 / 4] != 0.0f || p[0x84 / 4] != 1.0f || p[0x88 / 4] != 1.0f || pSelf[0x8c] == 0);
    pSelf[0x90] = bActive;
    u32 bit = 1u << *reinterpret_cast<s32*>(pSelf + 0x70);
    if (bit & 0x10080)
    {
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xb0) = g_FourOnes_14130d930;
    }
    else if (bit & 0x1800408)
    {
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xb0) = g_FourPosMax_14130d8e0;
    }
    else
    {
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourNegMax_14130d850;
        *reinterpret_cast<__m128*>(pSelf + 0xb0) = g_FourPosMax_14130d8e0;
    }
}

// @decomp va=0x140ad33c0 symbol=COP_RampScalarSplineSimple_Init status=cleaned name=C_OP_RampScalarSplineSimple::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RampScalarSplineSimple_Init(u8* pSelf)
{
    u32 bit = 1u << *reinterpret_cast<s32*>(pSelf + 0x70);
    if (bit & 0x10080)
    {
        *reinterpret_cast<__m128*>(pSelf + 0x90) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourOnes_14130d930;
    }
    else if (bit & 0x1800408)
    {
        *reinterpret_cast<__m128*>(pSelf + 0x90) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourPosMax_14130d8e0;
    }
    else
    {
        *reinterpret_cast<__m128*>(pSelf + 0x90) = g_FourNegMax_14130d850;
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourPosMax_14130d8e0;
    }
    f32 start = *reinterpret_cast<f32*>(pSelf + 0x78);
    if (start == *reinterpret_cast<f32*>(pSelf + 0x7c))
        *reinterpret_cast<f32*>(pSelf + 0x7c) = start + 0.001f;
}
} // namespace detail_particles_ops_v1

// --- particles_cop_vf1 ---
namespace detail_particles_cop_vf1
{
extern "C" {
extern const f32 g_RandomFloatsW9[4096];
}

// @decomp va=0x140add4b0 symbol=COP_RestartAfterDuration_vf5W9 status=cleaned name=C_OP_RestartAfterDuration::vfunc_5 subsys=particles
extern "C" void COP_RestartAfterDuration_vf5W9(u8* pOp, u8* pColl, u8* pOut)
{
    f32 flMin = *reinterpret_cast<f32*>(pOp + 0x70);
    f32 flMax = *reinterpret_cast<f32*>(pOp + 0x74);
    u32 nIdx = (*reinterpret_cast<u32*>(pColl + 0x700))++;
    u32 nSlot = (*reinterpret_cast<u32*>(pColl + 0x704) + nIdx) & 0xFFFu;
    *reinterpret_cast<s32*>(pOut) = 0;
    *reinterpret_cast<f32*>(pOut + 4) = flMin + (flMax - flMin) * g_RandomFloatsW9[nSlot];
}
} // namespace detail_particles_cop_vf1

// --- particles_leaves1 ---
namespace detail_particles_leaves1
{
struct CParticleSystemL1
{
    u8 m_pad00[0x1A0];
    void* m_pRenderer; // +0x1A0
};

struct COP_DistCPsToCPL1
{
    u8 m_pad00[0x78];
    s32 m_nOutCP;        // +0x78
    s32 m_nOutField;     // +0x7C
    u8 m_pad80[0x08];
    s32 m_nStartCP;      // +0x88
    s32 m_nEndCP;        // +0x8C
    u8 m_pad90;
    char m_szName[0x8B]; // +0x91
    s32 m_nNameId;       // +0x11C
};

struct COP_CPOffsetPctL1
{
    u8 m_pad00[0x7C];
    s32 m_nCP0;
    s32 m_nCP1;
    s32 m_nCP2;
    s32 m_nCP3;
    s32 m_nCP4;
};

struct CPoolNode16L1
{
    u8 m_pad00[0x08];
    u16 m_nPrev;
    u16 m_nNext;
    u8 m_pad0C[0x04];
};

extern "C" {
extern CParticleSystemL1* g_pParticleSysL1;
extern CPoolNode16L1* g_pPoolNodesL1;
extern u16 g_nPoolCapL1;
extern u16 g_nPoolHeadL1;
extern u16 g_nPoolTailL1;
extern u16 g_nPoolCountL1;
extern u16 g_nPoolMaxL1;
}

static __forceinline s32 ClampIntL1(s32 v, s32 lo, s32 hi)
{
    if (v <= hi)
    {
        if (v < lo)
        {
            _ReadWriteBarrier();
            return lo;
        }
        return v;
    }
    return hi;
}

// @decomp va=0x140ad93e0 symbol=COP_DistanceBetweenCPsToCP_InitW9 status=cleaned name=C_OP_DistanceBetweenCPsToCP::vfunc_1 subsys=particles
extern "C" void COP_DistanceBetweenCPsToCP_InitW9(COP_DistCPsToCPL1* pOp)
{
    void* pRenderer = g_pParticleSysL1->m_pRenderer;
    void** vtbl = *(void***)pRenderer;
    pOp->m_nNameId = ((s32 (*)(void*, const char*))vtbl[0xA0 / 8])(pRenderer, pOp->m_szName);
    pOp->m_nStartCP = ClampIntL1(pOp->m_nStartCP, 0, 63);
    pOp->m_nEndCP = ClampIntL1(pOp->m_nEndCP, 0, 63);
    pOp->m_nOutCP = ClampIntL1(pOp->m_nOutCP, 0, 63);
    pOp->m_nOutField = ClampIntL1(pOp->m_nOutField, 0, 2);
}

// @decomp va=0x140adb230 symbol=COP_CPOffsetToPercentageBetweenCPs_InitW9 status=cleaned name=C_OP_CPOffsetToPercentageBetweenCPs::vfunc_1 subsys=particles
extern "C" void COP_CPOffsetToPercentageBetweenCPs_InitW9(COP_CPOffsetPctL1* pOp)
{
    pOp->m_nCP0 = ClampIntL1(pOp->m_nCP0, 0, 63);
    pOp->m_nCP1 = ClampIntL1(pOp->m_nCP1, 0, 63);
    pOp->m_nCP2 = ClampIntL1(pOp->m_nCP2, 0, 63);
    pOp->m_nCP3 = ClampIntL1(pOp->m_nCP3, 0, 63);
    pOp->m_nCP4 = ClampIntL1(pOp->m_nCP4, 0, 63);
}

// @decomp va=0x140bcb2e0 symbol=PoolNode16_UnlinkW9 status=cleaned name=PoolNode16_Unlink subsys=particles
extern "C" void PoolNode16_UnlinkW9(void* /*pUnused*/, u16 nIdx)
{
    if (nIdx >= g_nPoolCapL1 || nIdx > g_nPoolMaxL1)
        return;

    CPoolNode16L1* pBase = g_pPoolNodesL1;
    u16 nPrev = pBase[nIdx].m_nPrev;
    CPoolNode16L1* pNode = &pBase[nIdx];
    if (nPrev == nIdx)
        return;

    u16 nNext = pNode->m_nNext;
    if (nPrev != 0xFFFFu)
    {
        pBase[nPrev].m_nNext = nNext;
        pBase = g_pPoolNodesL1;
    }
    else
    {
        g_nPoolHeadL1 = nNext;
    }

    u16 nNext2 = pNode->m_nNext;
    u16 nPrev2 = pNode->m_nPrev;
    if (nNext2 != 0xFFFFu)
        pBase[nNext2].m_nPrev = nPrev2;
    else
        g_nPoolTailL1 = nPrev2;

    pNode->m_nNext = nIdx;
    pNode->m_nPrev = nIdx;
    --g_nPoolCountL1;
}
} // namespace detail_particles_leaves1

