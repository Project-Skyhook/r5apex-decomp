// Particle Render Operators, System Query & Entity Visual Helpers
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <xmmintrin.h>

struct CParticleDefRender
{
    u8 _pad00[0x93];
    u8 m_bScreenSpace;           // +0x93
    u8 _pad94[0x13d];
    u8 m_bFlag1D1;               // +0x1d1
    u8 m_bFlag1D2;               // +0x1d2
};

struct CParticleCollectionRender
{
    u8 _pad00[0x5c];
    s32 m_nActiveParticles;      // +0x5c
    u8 _pad60[0x38];
    CParticleDefRender* m_pDef;  // +0x98
};

struct CParticleRenderDesc
{
    u64 m_nVertexFormat;         // +0x00
    u32 m_nVertexStride;         // +0x08
    u32 m_nPrimType;             // +0x0c
};

struct C_OP_RenderRopeData
{
    u8 _pad00[0xb0];
    s32 m_nSubdivCount;          // +0xb0
};

struct C_OP_RenderScreenVelRotData
{
    u8 _pad00[0x88];
    f32 m_flForwardDegrees;      // +0x88
    u8 _pad8C[0x1c];
    s32 m_nOrientType;           // +0xa8
};

struct C_OP_RenderScreenVelRotCtx
{
    u8 _pad00[0x30];
    u8 m_bActive;                // +0x30
};

struct CBaseAnimatingRender
{
    u8 _pad00[0xce8];
    void* m_pAnimStateCE8;       // +0xce8
};

struct alignas(16) CMatrix4x4Rows
{
    __m128 m_Row0;
    __m128 m_Row1;
    __m128 m_Row2;
    __m128 m_Row3;
};

extern "C" {
extern const __m128 g_IdentRow0;
extern const __m128 g_IdentRow1;
extern const __m128 g_IdentRow2;
extern const __m128 g_IdentRow3;
extern CMatrix4x4Rows g_DefaultParticleViewMatClient;
extern CMatrix4x4Rows g_DefaultParticleViewMatServer;

void AnimStateCE8_Destruct(void* pObj);
void OperatorDeleteRender(void* pMem, size_t nSize);
}

// @decomp va=0x140af3d50 symbol=C_OP_RenderSprites_GetRenderInfo status=cleaned name=C_OP_RenderSprites::GetRenderInfo subsys=particles
extern "C" s32 C_OP_RenderSprites_GetRenderInfo(void* /*pThis*/, CParticleCollectionRender* pParticles, s32 nStart, s32* pOutVertCount, CParticleRenderDesc* pOutDesc)
{
    CParticleDefRender* pDef = pParticles->m_pDef;
    s32 nCount = pParticles->m_nActiveParticles - nStart;
    if (pDef->m_bScreenSpace)
    {
        *pOutVertCount = 0;
        return nCount;
    }
    pOutDesc->m_nVertexFormat = 0x4000002000011ull;
    pOutDesc->m_nVertexStride = 0x28;
    pOutDesc->m_nPrimType = 7;
    *pOutVertCount = nCount * 4;
    return nCount;
}

// @decomp va=0x140af7260 symbol=C_OP_RenderRope_GetRenderInfo status=cleaned name=C_OP_RenderRope::GetRenderInfo subsys=particles
extern "C" s32 C_OP_RenderRope_GetRenderInfo(C_OP_RenderRopeData* pThis, CParticleCollectionRender* pParticles, s32 nStart, s32* pOutVertCount, CParticleRenderDesc* pOutDesc)
{
    s32 nActive = pParticles->m_nActiveParticles;
    if (nStart >= nActive - 1 || nActive <= 1)
    {
        *pOutVertCount = 0;
        return 0;
    }
    s32 nCount = nActive - nStart;
    s32 nVerts = (nCount * 2 - 2) * pThis->m_nSubdivCount + 2;
    pOutDesc->m_nVertexFormat = 0x3000c11ull;
    *pOutVertCount = nVerts;
    pOutDesc->m_nVertexStride = 0x34;
    pOutDesc->m_nPrimType = 3;
    return nCount;
}

// @decomp va=0x140af9070 symbol=C_OP_RenderScreenVelocityRotate_InitContext status=cleaned name=C_OP_RenderScreenVelocityRotate::InitializeContextData subsys=particles
extern "C" void C_OP_RenderScreenVelocityRotate_InitContext(C_OP_RenderScreenVelRotData* pThis, CParticleCollectionRender* pParticles, C_OP_RenderScreenVelRotCtx* pCtx)
{
    if (pThis->m_nOrientType >= 0
        || pThis->m_flForwardDegrees > 0.0f
        || pParticles->m_pDef->m_bFlag1D1
        || pParticles->m_pDef->m_bFlag1D2)
    {
        pCtx->m_bActive = 1;
    }
    else
    {
        pCtx->m_bActive = 0;
    }
}

// @decomp va=0x140b19aa0 symbol=C_DefaultParticleSystemQuery_GetViewMatrix status=cleaned name=C_DefaultParticleSystemQuery::GetViewMatrix subsys=particles
extern "C" CMatrix4x4Rows* C_DefaultParticleSystemQuery_GetViewMatrix()
{
    g_DefaultParticleViewMatClient.m_Row0 = g_IdentRow0;
    g_DefaultParticleViewMatClient.m_Row1 = g_IdentRow1;
    g_DefaultParticleViewMatClient.m_Row2 = g_IdentRow2;
    g_DefaultParticleViewMatClient.m_Row3 = g_IdentRow3;
    return &g_DefaultParticleViewMatClient;
}

// @decomp va=0x140b49c40 symbol=CBaseAnimating_DestroyAnimStateCE8 status=cleaned name=CBaseAnimating::DestroyAnimStateCE8 subsys=particles
extern "C" void CBaseAnimating_DestroyAnimStateCE8(CBaseAnimatingRender* pThis)
{
    void* pObj = pThis->m_pAnimStateCE8;
    if (pObj)
    {
        AnimStateCE8_Destruct(pObj);
        OperatorDeleteRender(pObj, 0x15a0);
        pThis->m_pAnimStateCE8 = nullptr;
    }
}

// @decomp va=0x140f4e950 symbol=CDefaultParticleSystemQuery_GetViewMatrix status=cleaned name=CDefaultParticleSystemQuery::GetViewMatrix subsys=particles
extern "C" CMatrix4x4Rows* CDefaultParticleSystemQuery_GetViewMatrix()
{
    g_DefaultParticleViewMatServer.m_Row0 = g_IdentRow0;
    g_DefaultParticleViewMatServer.m_Row1 = g_IdentRow1;
    g_DefaultParticleViewMatServer.m_Row2 = g_IdentRow2;
    g_DefaultParticleViewMatServer.m_Row3 = g_IdentRow3;
    return &g_DefaultParticleViewMatServer;
}
