// Particle Operator Parameter Copy & Destructor Helpers
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <xmmintrin.h>
#include <emmintrin.h>

struct SDxSpaceRef
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void RemoveGeom(void* pGeom) = 0; // +0x28
};

struct SDxGeomBase
{
    void* m_pVTable;          // +0x00
    u8 _pad08[0x28];
    SDxSpaceRef* m_pSpace;    // +0x30
    u8 _pad38[0x88];
    void* m_pAABB;            // +0xc0
};

struct STraceFilterGameMove
{
    void* m_pVTable;          // +0x00
    u8 _pad08[0xd0];
    void** m_ppCached;        // +0xd8
};

struct SCopy16 { u8 b[16]; };
struct SCopy20 { u8 b[20]; };
struct SCopy24 { u8 b[24]; };
struct SCopy28 { u8 b[28]; };
struct SCopy32 { u8 b[32]; };
struct SCopy40 { u8 b[40]; };
struct SCopy48 { u8 b[48]; };

struct SOpFieldsU4 { u32 f0, f1, f2, f3; };
struct SOpFieldsU5 { u32 f0, f1, f2, f3, f4; };
struct SOpFieldsU3BU1 { u32 f0, f1, f2; u8 b3; u8 _pad[3]; u32 f4; };

struct SOpTarget70_U1 { u8 _pad[0x70]; u32 f0; };
struct SOpTarget70_U2 { u8 _pad[0x70]; u64 q0; };
struct SOpTarget70_28 { u8 _pad[0x70]; SCopy28 d; };
struct SOpTarget70_48 { u8 _pad[0x70]; SCopy48 d; };
struct SOpTarget70_U5 { u8 _pad[0x70]; u32 f0, f1, f2, f3, f4; };
struct SOpTarget70_U3BU1 { u8 _pad[0x70]; u32 f0, f1, f2; u8 b3; u8 _pad2[3]; u32 f4; };

struct SOpTarget78_F1 { u8 _pad[0x78]; f32 f0; };
struct SOpTarget78_U2 { u8 _pad[0x78]; u64 q0; };
struct SOpTarget78_16 { u8 _pad[0x78]; SCopy16 d; };
struct SOpTarget78_20 { u8 _pad[0x78]; SCopy20 d; };
struct SOpTarget78_24 { u8 _pad[0x78]; SCopy24 d; };
struct SOpTarget78_32 { u8 _pad[0x78]; SCopy32 d; };
struct SOpTarget78_40 { u8 _pad[0x78]; SCopy40 d; };
struct SOpTarget78_U4 { u8 _pad[0x78]; u32 f0, f1, f2, f3; };

struct SOpTargetB0_D1 { u8 _pad[0xb0]; f64 d0; };

struct SRenderDecalStringEntry
{
    const char* m_pData;      // +0x00
    u8 _pad08[0x10];
    size_t m_nLen;            // +0x18
};

struct SRenderDecalParamsSrc
{
    u32 m_nField00;           // +0x00
    u8 m_bField04;            // +0x04
    u8 m_bField05;            // +0x05
    u8 _pad06[2];
    SRenderDecalStringEntry m_Str[4]; // +0x08, +0x28, +0x48, +0x68
};

struct SRenderDecalParamsDst
{
    u8 _pad00[0xb0];
    u32 m_nFieldB0;           // +0xb0
    u8 m_bFieldB4;            // +0xb4
    u8 m_bFieldB5;            // +0xb5
    u8 _padB6[2];
    u8 m_Str0[0x20];          // +0xb8
    u8 m_Str1[0x20];          // +0xd8
    u8 m_Str2[0x20];          // +0xf8
    u8 m_Str3[0x20];          // +0x118
};

struct IMemAllocOp
{
    virtual void _v0() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void Free(void* pMem) = 0;     // +0x28
};

namespace ParticleParams
{
struct Params_140AC7250;
extern "C" Params_140AC7250* CopyParticleParams_140AC7250(Params_140AC7250* dst, const Params_140AC7250* src);

struct Params_140AC7700;
extern "C" Params_140AC7700* CopyParticleParams_140AC7700(Params_140AC7700* dst, const Params_140AC7700* src);

struct Params_140AC7BE0;
extern "C" Params_140AC7BE0* CopyParticleParams_140AC7BE0(Params_140AC7BE0* dst, const Params_140AC7BE0* src);

struct Params_140AC8050;
extern "C" Params_140AC8050* CopyParticleParams_140AC8050(Params_140AC8050* dst, const Params_140AC8050* src);

struct Params_140AEA670;
extern "C" Params_140AEA670* CopyParticleParams_140AEA670(Params_140AEA670* dst, const Params_140AEA670* src);

struct Params_140AEAAF0;
extern "C" Params_140AEAAF0* CopyParticleParams_140AEAAF0(Params_140AEAAF0* dst, const Params_140AEAAF0* src);

struct Params_140AEAC20;
extern "C" Params_140AEAC20* CopyParticleParams_140AEAC20(Params_140AEAC20* dst, const Params_140AEAC20* src);
}

extern "C" {
extern void* g_vtable_TraceFilter[];
extern void* g_vtable_DxGeom[];
extern void* g_vtable_DxConvex[];
extern void* g_vtable_CParticleOp[];
extern IMemAllocOp* g_pMemAllocOp;

IMemAllocOp* GetMemAllocOp();
void VectorDeleteOp(void* pMem, u32 nSize);
void ParticleStr_Assign(void* pDst, const char* pSrc, size_t nLen);
void ParticleObj_Destroy(void* pObj);
void DxConvex_Destroy(void* pObj);
}

// ============================================================================
// CParticleOperatorDefinition::CopyParams (vfunc_2)
// ============================================================================

// @decomp va=0x140ae6220 symbol=CParticleOpDef_CopyU1_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU1_70(void* pSelf, SOpTarget70_U1* pDst, const u32* pSrc)
{
    pDst->f0 = *pSrc;
}

// @decomp va=0x140ac3e40 symbol=CParticleOpDef_CopyU2_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU2_78(void* pSelf, SOpTarget78_U2* pDst, const u64* pSrc)
{
    pDst->q0 = *pSrc;
}

// @decomp va=0x140ae57e0 symbol=CParticleOpDef_CopyU2_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU2_70(void* pSelf, SOpTarget70_U2* pDst, const u64* pSrc)
{
    pDst->q0 = *pSrc;
}

// @decomp va=0x140ac37c0 symbol=CParticleOpDef_Copy16_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy16_78(void* pSelf, SOpTarget78_16* pDst, const SCopy16* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140ac3f70 symbol=CParticleOpDef_CopyF1_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyF1_78(void* pSelf, SOpTarget78_F1* pDst, const f32* pSrc)
{
    _mm_store_ss(&pDst->f0, _mm_load_ss(pSrc));
}

// @decomp va=0x140ac3630 symbol=CParticleOpDef_CopyThunk78_140ac3630 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk78_140ac3630(void* pSelf, u8* pDst, const ParticleParams::Params_140AC7250* pSrc)
{
    ParticleParams::CopyParticleParams_140AC7250(reinterpret_cast<ParticleParams::Params_140AC7250*>(pDst + 0x78), pSrc);
}

// @decomp va=0x140ac40a0 symbol=CParticleOpDef_CopyThunk78_140ac40a0 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk78_140ac40a0(void* pSelf, u8* pDst, const ParticleParams::Params_140AC7700* pSrc)
{
    ParticleParams::CopyParticleParams_140AC7700(reinterpret_cast<ParticleParams::Params_140AC7700*>(pDst + 0x78), pSrc);
}

// @decomp va=0x140ac6d00 symbol=CParticleOpDef_CopyThunk78_140ac6d00 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk78_140ac6d00(void* pSelf, u8* pDst, const ParticleParams::Params_140AC7BE0* pSrc)
{
    ParticleParams::CopyParticleParams_140AC7BE0(reinterpret_cast<ParticleParams::Params_140AC7BE0*>(pDst + 0x78), pSrc);
}

// @decomp va=0x140ac6f50 symbol=CParticleOpDef_CopyThunk78_140ac6f50 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk78_140ac6f50(void* pSelf, u8* pDst, const ParticleParams::Params_140AC8050* pSrc)
{
    ParticleParams::CopyParticleParams_140AC8050(reinterpret_cast<ParticleParams::Params_140AC8050*>(pDst + 0x78), pSrc);
}

// @decomp va=0x140ae60f0 symbol=CParticleOpDef_CopyThunk70_140ae60f0 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk70_140ae60f0(void* pSelf, u8* pDst, const ParticleParams::Params_140AEA670* pSrc)
{
    ParticleParams::CopyParticleParams_140AEA670(reinterpret_cast<ParticleParams::Params_140AEA670*>(pDst + 0x70), pSrc);
}

// @decomp va=0x140ae9dd0 symbol=CParticleOpDef_CopyThunk70_140ae9dd0 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk70_140ae9dd0(void* pSelf, u8* pDst, const ParticleParams::Params_140AEAAF0* pSrc)
{
    ParticleParams::CopyParticleParams_140AEAAF0(reinterpret_cast<ParticleParams::Params_140AEAAF0*>(pDst + 0x70), pSrc);
}

// @decomp va=0x140ae9e50 symbol=CParticleOpDef_CopyThunk70_140ae9e50 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyThunk70_140ae9e50(void* pSelf, u8* pDst, const ParticleParams::Params_140AEAC20* pSrc)
{
    ParticleParams::CopyParticleParams_140AEAC20(reinterpret_cast<ParticleParams::Params_140AEAC20*>(pDst + 0x70), pSrc);
}

// @decomp va=0x140afc440 symbol=CParticleOpDef_CopyD1_B0 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyD1_B0(void* pSelf, SOpTargetB0_D1* pDst, const f64* pSrc)
{
    _mm_store_sd(&pDst->d0, _mm_load_sd(pSrc));
}

// @decomp va=0x140ac4950 symbol=CParticleOpDef_Copy20_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy20_78(void* pSelf, SOpTarget78_20* pDst, const SCopy20* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140ac57c0 symbol=CParticleOpDef_Copy32_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy32_78(void* pSelf, SOpTarget78_32* pDst, const SCopy32* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140ac5c60 symbol=CParticleOpDef_Copy24_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy24_78(void* pSelf, SOpTarget78_24* pDst, const SCopy24* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140acb0e0 symbol=CParticleOpDef_Copy48_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy48_70(void* pSelf, SOpTarget70_48* pDst, const SCopy48* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140ae96a0 symbol=CParticleOpDef_Copy28_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy28_70(void* pSelf, SOpTarget70_28* pDst, const SCopy28* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140ac3aa0 symbol=CParticleOpDef_CopyU4_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU4_78(void* pSelf, SOpTarget78_U4* pDst, const SOpFieldsU4* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
}

// @decomp va=0x140ac3cf0 symbol=CParticleOpDef_Copy40_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy40_78(void* pSelf, SOpTarget78_40* pDst, const SCopy40* pSrc)
{
    pDst->d = *pSrc;
}

// @decomp va=0x140ae76f0 symbol=CParticleOpDef_CopyU5_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU5_70(void* pSelf, SOpTarget70_U5* pDst, const SOpFieldsU5* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
}

// @decomp va=0x140ae8990 symbol=CParticleOpDef_CopyU3BU1_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU3BU1_70(void* pSelf, SOpTarget70_U3BU1* pDst, const SOpFieldsU3BU1* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->b3 = pSrc->b3;
    pDst->f4 = pSrc->f4;
}

// @decomp va=0x140afbfa0 symbol=CParticleOpDef_CopyRenderDecal status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyRenderDecal(void* pSelf, SRenderDecalParamsDst* pDst, const SRenderDecalParamsSrc* pSrc)
{
    pDst->m_nFieldB0 = pSrc->m_nField00;
    pDst->m_bFieldB4 = pSrc->m_bField04;
    pDst->m_bFieldB5 = pSrc->m_bField05;
    ParticleStr_Assign(pDst->m_Str0, pSrc->m_Str[0].m_pData, pSrc->m_Str[0].m_nLen);
    ParticleStr_Assign(pDst->m_Str1, pSrc->m_Str[1].m_pData, pSrc->m_Str[1].m_nLen);
    ParticleStr_Assign(pDst->m_Str2, pSrc->m_Str[2].m_pData, pSrc->m_Str[2].m_nLen);
    ParticleStr_Assign(pDst->m_Str3, pSrc->m_Str[3].m_pData, pSrc->m_Str[3].m_nLen);
}

// ============================================================================
// Pool Free Thunks & Physics/Trace Deleting Destructors
// ============================================================================

// @decomp va=0x140b2a470 symbol=SQPool_FreeNode_30 status=cleaned name=SQPool_FreeNode_30 subsys=particles
extern "C" DECOMP_NOINLINE void SQPool_FreeNode_30(void* pSelf, void* pNode)
{
    operator_delete_sized(pNode, 0x30);
}

// @decomp va=0x140b2a480 symbol=SQPool_FreeNode_78 status=cleaned name=SQPool_FreeNode_78 subsys=particles
extern "C" DECOMP_NOINLINE void SQPool_FreeNode_78(void* pSelf, void* pNode)
{
    operator_delete_sized(pNode, 0x78);
}

// @decomp va=0x140b2a490 symbol=SQPool_FreeNode_60 status=cleaned name=SQPool_FreeNode_60 subsys=particles
extern "C" DECOMP_NOINLINE void SQPool_FreeNode_60(void* pSelf, void* pNode)
{
    operator_delete_sized(pNode, 0x60);
}

// @decomp va=0x140b2a4a0 symbol=SQPool_FreeNode_68 status=cleaned name=SQPool_FreeNode_68 subsys=particles
extern "C" DECOMP_NOINLINE void SQPool_FreeNode_68(void* pSelf, void* pNode)
{
    operator_delete_sized(pNode, 0x68);
}

// @decomp va=0x140b8a200 symbol=CTraceFilterGameMovement_DeletingDtor status=cleaned name=CTraceFilterGameMovement::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CTraceFilterGameMovement_DeletingDtor(STraceFilterGameMove* pThis, u32 nFlags)
{
    pThis->m_pVTable = g_vtable_TraceFilter;
    if (pThis->m_ppCached)
    {
        *pThis->m_ppCached = nullptr;
    }
    ParticleObj_Destroy(pThis);
    if (nFlags & 1)
    {
        operator_delete_sized(pThis, 0xe0);
    }
    return pThis;
}

// @decomp va=0x140f51e80 symbol=dxGeomPlaceholder_DeletingDtor status=cleaned name=dxGeomPlaceholder::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* dxGeomPlaceholder_DeletingDtor(SDxGeomBase* pThis, u32 nFlags)
{
    pThis->m_pVTable = g_vtable_DxGeom;
    if (pThis->m_pSpace)
    {
        pThis->m_pSpace->RemoveGeom(pThis);
    }
    if (pThis->m_pAABB)
    {
        operator_delete_sized(pThis->m_pAABB, 0xa0);
    }
    if (nFlags & 1)
    {
        operator_delete_sized(pThis, 0x2e90);
    }
    return pThis;
}

// @decomp va=0x140f5c210 symbol=dxPlane_DeletingDtor status=cleaned name=dxPlane::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* dxPlane_DeletingDtor(SDxGeomBase* pThis, u32 nFlags)
{
    pThis->m_pVTable = g_vtable_DxGeom;
    if (pThis->m_pSpace)
    {
        pThis->m_pSpace->RemoveGeom(pThis);
    }
    if (pThis->m_pAABB)
    {
        operator_delete_sized(pThis->m_pAABB, 0xa0);
    }
    if (nFlags & 1)
    {
        operator_delete_sized(pThis, 0x2ea0);
    }
    return pThis;
}

// @decomp va=0x140f67950 symbol=dxConvex_DeletingDtor status=cleaned name=dxConvex::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* dxConvex_DeletingDtor(SDxGeomBase* pThis, u32 nFlags)
{
    pThis->m_pVTable = g_vtable_DxConvex;
    DxConvex_Destroy(pThis);
    pThis->m_pVTable = g_vtable_DxGeom;
    if (pThis->m_pSpace)
    {
        pThis->m_pSpace->RemoveGeom(pThis);
    }
    if (pThis->m_pAABB)
    {
        operator_delete_sized(pThis->m_pAABB, 0xa0);
    }
    if (nFlags & 1)
    {
        operator_delete_sized(pThis, 0x2ef0);
    }
    return pThis;
}


// ============================================================================
// Batch I: Particle Operator InitParams, Operate, and Control Point Helpers
// ============================================================================

#define P_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define P_CLAMP_CP(cp, cnt) ((0 > P_MIN((cp), (cnt) - 1)) ? 0 : P_MIN((cp), (cnt) - 1))

struct PartVec3Op7
{
    f32 x, y, z;
};

struct PartVec4SimdOp7
{
    __m128 x, y, z;
};

struct PartCPOp7
{
    PartVec3Op7 pos;      // +0x00
    PartVec3Op7 prevPos;  // +0x0c
    PartVec3Op7 fwd;      // +0x18
    PartVec3Op7 up;       // +0x24
    PartVec3Op7 right;    // +0x30
    u8 _pad3c[0x34];
}; // size 0x70

struct PartCollectionOp7
{
    u8 _pad00[0x6c];
    f32 m_flDt;           // +0x6c
    u8 _pad70[0x28];
    u8* m_pDef;           // +0x98
    u8 _padA0[0xac];
    s32 m_nMaxCPs;        // +0x14c
    PartCPOp7* m_pCPs;    // +0x150
    u8 _pad158[0x78];
    PartVec3Op7 m_vecMin; // +0x1d0
    PartVec3Op7 m_vecMax; // +0x1dc
    u8 _pad1e8[0x518];
    s32 m_nRandIdx;       // +0x700
    s32 m_nRandSeed;      // +0x704
};

struct IParticleSysMgrOp7
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void _v2() = 0;
    virtual void _v3() = 0;
    virtual void _v4() = 0;
    virtual void _v5() = 0;
    virtual void _v6() = 0;
    virtual void _v7() = 0;
    virtual void _v8() = 0;
    virtual void _v9() = 0;
    virtual void _v10() = 0;
    virtual void _v11() = 0;
    virtual void _v12() = 0;
    virtual void _v13() = 0;
    virtual void _v14() = 0;
    virtual void _v15() = 0;
    virtual void _v16() = 0;
    virtual void _v17() = 0;
    virtual void _v18() = 0;
    virtual void _v19() = 0;
    virtual s32 LookupCollisionGroup(const char* pszName) = 0; // +0xa0
    virtual void _v21() = 0;
    virtual void _v22() = 0;
    virtual void _v23() = 0;
    virtual void GetModelBounds(void* pCollection, s32 nCP, PartVec3Op7* pMins, PartVec3Op7* pMaxs, PartVec3Op7* pOrigin, PartVec3Op7* pAngles) = 0; // +0xc0
    virtual void _v25() = 0;
    virtual void _v26() = 0;
    virtual void _v27() = 0;
    virtual void _v28() = 0;
    virtual void _v29() = 0;
    virtual void _v30() = 0;
    virtual void _v31() = 0;
    virtual void _v32() = 0;
    virtual void _v33() = 0;
    virtual void _v34() = 0;
    virtual void _v35() = 0;
    virtual void _v36() = 0;
    virtual void _v37() = 0;
    virtual void _v38() = 0;
    virtual void _v39() = 0;
    virtual void _v40() = 0;
    virtual void _v41() = 0;
    virtual void AddBoxOverlay(const PartVec3Op7* pOrigin, const PartVec3Op7* pMins, const PartVec3Op7* pMaxs, const PartVec3Op7* pAngles, s32 r, s32 g, s32 b, s32 a, u8 bNoDepth, f32 flDur) = 0; // +0x150
};

struct PartSysHostOp7
{
    u8 _pad00[0x1a0];
    IParticleSysMgrOp7* m_pQuery;
};

struct ConVarOp7
{
    u8 _pad00[0x6c];
    s32 m_nValue;
};

extern PartSysHostOp7* g_pPartSysOp7;
extern ConVarOp7* g_pCvarDebugPartOp7;
extern f32 g_arrRandFloatsOp7[4096];
extern f32 g_flMinSqrtEpsOp7;
extern "C" void PartCol_GetCPPosAtTimeOp7(PartCollectionOp7* pThis, s32 nCP, f32 flTime, PartVec3Op7* pOut);
extern "C" void PartCol_SetCPOp7(PartCollectionOp7* pThis, s32 nCP, const PartVec3Op7* pVal);
extern "C" f32 powf(f32 x, f32 y);

// @decomp va=0x140b18280 symbol=CParticleCollection_GetControlPointOrientation4 status=cleaned name=CParticleCollection::GetControlPointOrientation4 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleCollection_GetControlPointOrientation4(PartCollectionOp7* pThis, s32 nCP, f32 flTime, __m128* pOut)
{
    PartVec3Op7 vPos;
    PartCol_GetCPPosAtTimeOp7(pThis, nCP, flTime, &vPos);
    pOut[0] = _mm_set1_ps(vPos.x);
    pOut[1] = _mm_set1_ps(vPos.y);
    pOut[2] = _mm_set1_ps(vPos.z);

    s32 idx1 = P_CLAMP_CP(nCP, pThis->m_nMaxCPs);
    PartCPOp7* pCP1 = &static_cast<volatile PartCollectionOp7*>(pThis)->m_pCPs[idx1];
    pOut[3] = _mm_set1_ps(pCP1->fwd.x);
    pOut[4] = _mm_set1_ps(pCP1->fwd.y);
    pOut[5] = _mm_set1_ps(pCP1->fwd.z);

    s32 idx2 = P_CLAMP_CP(nCP, pThis->m_nMaxCPs);
    PartCPOp7* pCP2 = &static_cast<volatile PartCollectionOp7*>(pThis)->m_pCPs[idx2];
    pOut[6] = _mm_set1_ps(pCP2->up.x);
    pOut[7] = _mm_set1_ps(pCP2->up.y);
    pOut[8] = _mm_set1_ps(pCP2->up.z);

    s32 idx3 = P_CLAMP_CP(nCP, pThis->m_nMaxCPs);
    PartCPOp7* pCP3 = &static_cast<volatile PartCollectionOp7*>(pThis)->m_pCPs[idx3];
    pOut[9]  = _mm_set1_ps(pCP3->right.x);
    pOut[10] = _mm_set1_ps(pCP3->right.y);
    pOut[11] = _mm_set1_ps(pCP3->right.z);
}

struct InstantEmitCtxOp7
{
    s32 m_nToEmit;
    s32 m_nOrigToEmit;
    u8 m_bUnknown;
    u8 _pad09[3];
    s32 m_nUnused;
    f32 m_flStartTime;
    u8 m_bActive;
};

struct CInstantaneousEmitterOp7
{
    u8 _pad00[0x70];
    f32 m_flMinStart;
    f32 m_flMaxStart;
    s32 m_nMinEmit;
    s32 m_nMaxEmit;
    u8 _pad80[0x20];
    u8 m_bFlagA0;

    DECOMP_NOINLINE void InitEmit(PartCollectionOp7* pCol, InstantEmitCtxOp7* pCtx);
};

extern __m128 g_vZeroOp7;
extern __m128 g_vOneOp7;
extern __m128 g_vTwoOp7;
extern __m128 g_vNegFltMaxOp7;
extern __m128 g_vPosFltMaxOp7;



// ============================================================================
// Batch J: Particle Sprite Renderers, Handle Unpack & Script Query Helpers
// ============================================================================

#define VPAD1_OP8(n) virtual void p_##n() = 0;
#define VPAD4_OP8(n) VPAD1_OP8(n##_0) VPAD1_OP8(n##_1) VPAD1_OP8(n##_2) VPAD1_OP8(n##_3)
#define VPAD16_OP8(n) VPAD4_OP8(n##_0) VPAD4_OP8(n##_1) VPAD4_OP8(n##_2) VPAD4_OP8(n##_3)
#define VPAD64_OP8(n) VPAD16_OP8(n##_0) VPAD16_OP8(n##_1) VPAD16_OP8(n##_2) VPAD16_OP8(n##_3)

struct IMaterialOp8
{
    VPAD16_OP8(a) VPAD4_OP8(b) VPAD1_OP8(c0) VPAD1_OP8(c1)
    virtual bool IsTranslucent() = 0; // slot 22 = 0xb0
    VPAD16_OP8(d) VPAD4_OP8(e) VPAD1_OP8(f0)
    virtual bool NeedsFullFrameBuf() = 0; // slot 44 = 0x160
};

extern "C" u32 RenderSprites_BuildFlagsOp8(u8* pThis, u8* pDef);

struct PhysPoolOp8
{
    u8 _pad00[0x10];
    u8* m_pBuckets;    // +0x10
    u8 _pad18[0x5c];
    u32 m_nMaxBuckets; // +0x74
    u8 _pad78[0x08];
    u32 m_nGenBits;    // +0x80
    u32 m_nBktBits;    // +0x84
    u32 m_nEntBits;    // +0x88
};

struct PhysPoolHolderOp8
{
    PhysPoolOp8* m_pPool;
};

extern "C" u32 PhysTree_TestPairImplOp8(
    void* pThis, u32 hA, u8* pElemA, u8* pBktA,
    u32 hB, u8* pElemB, u8* pBktB, void* pZero, void* pArg6, void* pArg7);

struct ScriptVarOp8
{
    union
    {
        u64 raw;
        s32 i;
        f32 f;
        u8 b;
    } u;
    u32 pad;
    u16 flags;
    s16 type;
};

struct IUseEntOp8
{
    VPAD64_OP8(a) VPAD64_OP8(b)
    virtual void DoUse(void* pActivator, void* pCaller, s32 nUseType, s32 nVal, f32 flZero) = 0; // slot 128 = 0x400
};

extern void* g_pScriptUseCbOp8;
extern void* g_pScriptPairCbOp8;
extern void* g_pScriptMgrOp8;
extern "C" void* Script_GetEntHandleOp8(void* pEnt);
extern "C" void Script_CallOp8(void* pMgr, void* pFn, ScriptVarOp8* pArgs, s32 nArgs, ScriptVarOp8* pRet, void* pCtx);

extern "C" bool Player_CheckCondAOp8(u8* pPlayer);
extern "C" bool Player_CheckCondBOp8(u8* pPlayer);
extern "C" bool Player_CheckCondCOp8(u8* pPlayer);
extern "C" u8* Player_GetWeaponOp8(u8* pPlayer);

// @decomp va=0x140bf8030 symbol=CPlayer_CanStartWallrun status=cleaned name=CPlayer::CanStartWallrun subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_CanStartWallrun(u8* pPlayer)
{
    if (pPlayer[0x308] == 0xc || pPlayer[0x6ecc] != 0 || pPlayer[0xdc0] != 0)
    {
        return false;
    }
    if (Player_CheckCondAOp8(pPlayer) || Player_CheckCondBOp8(pPlayer) || Player_CheckCondCOp8(pPlayer))
    {
        return false;
    }
    s32 nState = *(s32*)(pPlayer + 0x6914);
    if (nState != 0 && nState != 5)
    {
        return false;
    }
    u8* pWep = Player_GetWeaponOp8(pPlayer);
    if (!pWep)
    {
        return false;
    }
    return !(*(f32*)(pWep + 0x2734) > *(f32*)(pPlayer + 0x5ad0));
}

// ============================================================================
// Particle Operators & CParticleCollection Helpers (Batch K)
// ============================================================================

#define OP9_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define OP9_CLAMP_CP(cp, cnt) ((0 > OP9_MIN((cp), (cnt) - 1)) ? 0 : OP9_MIN((cp), (cnt) - 1))

struct Vec3Op9 { f32 x, y, z; };
struct Vec3SimdOp9 { __m128 x, y, z; };

struct SAttrTblEntryOp9
{
    u8* pData;       // +0x00
    u16 nFlags;      // +0x08
    u16 nSingle;     // +0x0a
    u32 nPad;        // +0x0c
}; // sizeof = 0x10

struct SPartCPOp9
{
    Vec3Op9 m_Pos;        // +0x00
    Vec3Op9 m_PrevPos;    // +0x0c
    Vec3Op9 m_Dir;        // +0x18
    u8 _pad24[0x4c];
}; // sizeof = 0x70

extern "C" {
extern u8* g_pConVarPartOp9;
extern f32 g_flPartStopTimeAOp9;
extern f32 g_flPartStopTimeBOp9;

void CParticleColl_GetCPVelocityOp9(void* pColl, s32 nCP, u8 bFlag, Vec3Op9* pOut);
void CParticleColl_AdvanceSimOp9(u8* pColl, f32 flDt);
void CParticleColl_UpdateBoundsOp9(u8* pColl);
void CParticleColl_StopSoundOp9(void* pMgr, void* pSnd, void* pData);
}

// @decomp va=0x140b0eb30 symbol=CParticleCollection_StopRecursive status=cleaned name=sub_140b0eb30 subsys=particles
extern "C" void CParticleCollection_StopRecursive(void* pMgr, u8* pParent)
{
    if (!pParent)
        return;
    for (u8* pChild = *(u8**)(pParent + 0x1a0); pChild; pChild = *(u8**)(pChild + 0x168))
    {
        CParticleColl_AdvanceSimOp9(pChild, 0.1f);
        if (*(u8**)(pChild + 0xb8))
        {
            CParticleColl_UpdateBoundsOp9(pChild);
            u8* pDef = *(u8**)(pChild + 0xb8);
            u8* pSnd = *(u8**)(pDef + 0x38);
            if (pSnd)
            {
                *(f32*)(pSnd + 0x18) = g_flPartStopTimeBOp9 - g_flPartStopTimeAOp9;
                u8* pDef2 = *(u8**)(pChild + 0xb8);
                CParticleColl_StopSoundOp9(pMgr, *(void**)(pDef2 + 0x38), *(void**)(pDef2 + 0x68));
            }
            CParticleCollection_StopRecursive(pMgr, pChild);
        }
    }
}


