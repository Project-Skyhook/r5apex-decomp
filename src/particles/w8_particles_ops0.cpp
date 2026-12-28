// Wave 8 zero-call particle operators, control points, and STL heap helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <math.h>
#include <float.h>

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
