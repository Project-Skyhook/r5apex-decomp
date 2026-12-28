// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// MaterialSystem shader state, texture handles, and queued render context ops
// ============================================================================

struct IMatSyncRenderCtx
{
    virtual void S00() = 0; virtual void S01() = 0;
    virtual void VFunc10(void* pArg) = 0;                      // +0x10
    virtual void VFunc18(s32 nVal) = 0;                        // +0x18
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
    virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
    virtual void VFunc50(s32 nVal) = 0;                        // +0x50
    virtual void S0B() = 0;
    virtual void VFunc60(s32 nVal, bool bFlag) = 0;            // +0x60
    virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0;
    virtual void VFunc90(s32 nVal, void* pArg) = 0;            // +0x90
};

struct IMatRefCountObj
{
    virtual void ScalarDelete(u32 nFlags) = 0;                 // +0x00
    virtual bool OnFinalRelease() = 0;                         // +0x08
    volatile long m_nRefCount;                                 // +0x08
};

struct MatRefCountedBase
{
    void* m_pVTable0;                    // +0x00
    void* m_pSelfVTable;                 // +0x08
    volatile long m_nRefCount;           // +0x10
};

struct MatStdExcData
{
    u64 m_nData0;                        // +0x00
    u64 m_nData1;                        // +0x08
};

struct MatStdExceptionObj
{
    void* m_pVTable;                     // +0x00
    MatStdExcData m_Data;                // +0x08
};

struct MatStdExceptionInit
{
    const char* m_pszMsg;                // +0x00
    u8 m_bCopy;                          // +0x08
};

struct MatUtlBuf
{
    void* m_pMemory;                     // +0x00
    s64 m_nAllocCount;                   // +0x08
    s64 m_nGrowSize;                     // +0x10
    u8 m_Pad18[0x11];
    u8 m_nFlags29;                       // +0x29
    u8 m_Pad2A[0x06];
    s64 m_nPutPos;                       // +0x30
};

struct MatMeshDrawInfo
{
    u64 m_nFormat;                       // +0x00
    u32 m_nStride;                       // +0x08
    u32 m_nPad0C;                        // +0x0C
    u32 m_nFirstVertex;                  // +0x10
    u32 m_nVertexCount;                  // +0x14
};

struct MatPakSystem
{
    u8 m_Pad0[0x18];
    u8* m_pScriptBase18;                 // +0x18
};

struct IMatTextureObj
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0;
    virtual void VFunc148(u32 a, void* b, void* c) = 0;        // +0x148 (slot 41)

    u8 m_Pad08[0x14];
    s32 m_nRefCount1C;                   // +0x1C
};

extern "C"
{
    extern u8 g_MatSyncCtxBuf[8];
    extern void* g_MatStdExcVTable;
    extern void* g_MatRangeErrVTable;
    extern void* g_pMatDynVB;
    extern void* g_pMatQuadIB;
    extern MatPakSystem* g_pMatPakSys;

    extern f32 g_flMatShadowBias;
    extern f32 g_flMatShadowBiasCopy;
    extern f32 g_flMatClearColor[4];

    extern void Mat_FlushQueuedCtx();
    extern void Mat_StdExcCopy(void* pSrc, void* pDst);
    extern void Mat_StdExcDestroy(void* pData);
    extern void Mat_UtlBufGrow269550(MatUtlBuf* pBuf, s32 nZero);
    extern void Mat_UtlBufEnsure1C78E0(MatUtlBuf* pBuf, s64 nPos);
    extern void Mat_DispatchDrawCall(void* pVB, u64 nFormat, u32 nStride, u8 nUnusedR9, u32 nFirstVert, s32 nBaseVert, u8 bFlag, void* pIB, u32 nFirstIdx, u32 nIdxCount, u32 nPrimType, void* pExtra, u32 nMode, u64 nZero);
    extern char* Mat_FormatPath1024(char* pBuf, const char* pFmt, const char* pName);
    extern void* Mat_HashPathAligned(const char* pPath);
    extern void* Mat_HashPathUnaligned(const char* pPath);
    extern u8* Mat_LookupPakAsset(void* pHash);
    extern void Mat_Forward131(void* a, void* b, void* c, u32 d, u32 e);
    extern void Mat_OnShadowBiasChanged();
    extern void Mat_Forward105(u32 a, u32 b, u32 c, u8 d, void* e);
    extern s32 Mat_TextureZeroRef(const IMatTextureObj* pTex);
}

// ============================================================================
// Confirmed Exact Matches (15 functions) + 4 new 12-19B leaf helpers
// ============================================================================

// @decomp va=0x1403cfb30 symbol=CMatQueuedRenderContext_vfunc_167 status=cleaned name=CMatQueuedRenderContext::vfunc_167 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_167(void* /*pThis*/, void* pArg)
{
    Mat_FlushQueuedCtx();
    reinterpret_cast<IMatSyncRenderCtx*>(g_MatSyncCtxBuf)->VFunc10(pArg);
}

// @decomp va=0x1403cfc00 symbol=CMatQueuedRenderContext_vfunc_171 status=cleaned name=CMatQueuedRenderContext::vfunc_171 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_171(void* /*pThis*/, s32 nVal)
{
    Mat_FlushQueuedCtx();
    reinterpret_cast<IMatSyncRenderCtx*>(g_MatSyncCtxBuf)->VFunc60(nVal, true);
}

// @decomp va=0x1403cfbc0 symbol=CMatQueuedRenderContext_vfunc_170 status=cleaned name=CMatQueuedRenderContext::vfunc_170 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_170(void* /*pThis*/, s32 nVal, void* pArg)
{
    Mat_FlushQueuedCtx();
    reinterpret_cast<IMatSyncRenderCtx*>(g_MatSyncCtxBuf)->VFunc90(nVal, pArg);
}

// @decomp va=0x1404016f0 symbol=MatBadConversion_Ctor status=cleaned name=sub_1404016f0 subsys=rendering
extern "C" DECOMP_NOINLINE MatStdExceptionObj* MatBadConversion_Ctor(MatStdExceptionObj* pThis)
{
    MatStdExcData* pDst = &pThis->m_Data;
    MatStdExceptionInit init;
    init.m_bCopy = 1;
    pThis->m_pVTable = &g_MatStdExcVTable;
    pDst->m_nData0 = 0ull;
    pDst->m_nData1 = 0ull;
    init.m_pszMsg = "bad conversion";
    Mat_StdExcCopy(&init, pDst);
    pThis->m_pVTable = &g_MatRangeErrVTable;
    return pThis;
}

// @decomp va=0x1403cac40 symbol=MatRefCounted_Release status=cleaned name=shared_vfunc_3cac40 subsys=rendering
extern "C" DECOMP_NOINLINE s32 MatRefCounted_Release(MatRefCountedBase* pThis)
{
    IMatRefCountObj* pObj = reinterpret_cast<IMatRefCountObj*>(&pThis->m_pSelfVTable);
    long nRef = _InterlockedExchangeAdd(&pObj->m_nRefCount, -1) - 1;
    if (nRef == 0)
    {
        if (pObj->OnFinalRelease())
        {
            pObj->ScalarDelete(1u);
        }
        return 0;
    }
    return nRef;
}

// @decomp va=0x1403cac80 symbol=MatRefCounted_AddRef status=cleaned name=shared_vfunc_3cac80 subsys=rendering
extern "C" DECOMP_NOINLINE s32 MatRefCounted_AddRef(MatRefCountedBase* pThis)
{
    return _InterlockedExchangeAdd(&pThis->m_nRefCount, 1) + 1;
}

// @decomp va=0x1403d52f0 symbol=MatUtlBuf_EnsurePutPos status=cleaned name=sub_1403d52f0 subsys=rendering
extern "C" DECOMP_NOINLINE void* MatUtlBuf_EnsurePutPos(MatUtlBuf* pBuf, s64 nPos)
{
    s64 nReq = nPos + 1;
    if (pBuf->m_nGrowSize < 0)
    {
        if ((pBuf->m_nFlags29 & 2u) != 0 && pBuf->m_nAllocCount < nReq)
        {
            Mat_UtlBufGrow269550(pBuf, 0);
        }
        else
        {
            nReq = nPos;
        }
    }
    Mat_UtlBufEnsure1C78E0(pBuf, nReq);
    pBuf->m_nPutPos = nPos;
    return pBuf->m_pMemory;
}

// @decomp va=0x1403f35b0 symbol=MatPak_FindParticleScriptIdx status=cleaned name=sub_1403f35b0 subsys=rendering
extern "C" DECOMP_NOINLINE u16 MatPak_FindParticleScriptIdx(const char* pszName)
{
    char szPath[0x400];
    char* pPath = Mat_FormatPath1024(szPath, "particle_script/%s.rpak", pszName);
    void* (*pfnHash)(const char*) = ((reinterpret_cast<u64>(pPath) & 3ull) != 0) ? &Mat_HashPathUnaligned : &Mat_HashPathAligned;
    void* pHash = pfnHash(pPath);
    if (pHash)
    {
        u8* pAsset = Mat_LookupPakAsset(pHash);
        if (pAsset)
        {
            return static_cast<u16>((pAsset - g_pMatPakSys->m_pScriptBase18) / 160);
        }
    }
    return 0xFFFFu;
}

// @decomp va=0x1404101e0 symbol=ShaderAPI_DrawQuadMesh status=cleaned name=sub_1404101e0 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_DrawQuadMesh(const MatMeshDrawInfo* pMesh, void* pExtra, s32 nBaseVert, u8 bFlag)
{
    u64 nQuads = static_cast<u64>(pMesh->m_nVertexCount / 3u - 1u);
    if (nQuads > 0x1000ull)
        nQuads = 0x1000ull;
    Mat_DispatchDrawCall(
        g_pMatDynVB,
        pMesh->m_nFormat,
        pMesh->m_nStride,
        bFlag,
        pMesh->m_nFirstVertex,
        nBaseVert,
        bFlag,
        g_pMatQuadIB,
        0x3FFFu,
        static_cast<u32>(nQuads) * 6u,
        2u,
        pExtra,
        5u,
        0ull);
}

// @decomp va=0x1403d3d50 symbol=CMatRenderContext_vfunc_146 status=cleaned name=CMatRenderContext::vfunc_146 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_146(void* /*pThis*/, IMatTextureObj* pTex, u32 a, void* b, void* c)
{
    pTex->VFunc148(a, b, c);
}

// @decomp va=0x1403d1850 symbol=CMatRenderContext_vfunc_131 status=cleaned name=CMatRenderContext::vfunc_131 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_131(void* /*pThis*/, void* a, void* b, void* c, u32 d, u32 e)
{
    Mat_Forward131(a, b, c, d, e);
}

// @decomp va=0x1403d46c0 symbol=CMatRenderContext_vfunc_30 status=cleaned name=CMatRenderContext::vfunc_30 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_30(void* /*pThis*/, f32 flVal)
{
    if (g_flMatShadowBias != flVal)
    {
        g_flMatShadowBiasCopy = flVal;
        g_flMatShadowBias = flVal;
        Mat_OnShadowBiasChanged();
    }
}

// @decomp va=0x1403cdfa0 symbol=CMatRenderContext_vfunc_105 status=cleaned name=CMatRenderContext::vfunc_105 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_105(void* /*pThis*/, u32 a, u32 b, u32 c, u8 d, void* e)
{
    Mat_Forward105(a, b, c, d, e);
}

// @decomp va=0x1403cfb60 symbol=CMatQueuedRenderContext_vfunc_168 status=cleaned name=CMatQueuedRenderContext::vfunc_168 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_168(void* /*pThis*/, s32 nVal)
{
    Mat_FlushQueuedCtx();
    reinterpret_cast<IMatSyncRenderCtx*>(g_MatSyncCtxBuf)->VFunc18(nVal);
}

// @decomp va=0x1403cfb90 symbol=CMatQueuedRenderContext_vfunc_169 status=cleaned name=CMatQueuedRenderContext::vfunc_169 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_169(void* /*pThis*/, s32 nVal)
{
    Mat_FlushQueuedCtx();
    reinterpret_cast<IMatSyncRenderCtx*>(g_MatSyncCtxBuf)->VFunc50(nVal);
}

// @decomp va=0x1403d17c0 symbol=CMatRenderContext_vfunc_109 status=cleaned name=CMatRenderContext::vfunc_109 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_109(void* /*pThis*/, f32 r, f32 g, f32 b, f32 a)
{
    g_flMatClearColor[3] = a;
    g_flMatClearColor[0] = r;
    g_flMatClearColor[1] = g;
    g_flMatClearColor[2] = b;
}

// @decomp va=0x1403daaf0 symbol=CTexture_vfunc_30 status=cleaned name=CTexture::vfunc_30 subsys=rendering
extern "C" DECOMP_NOINLINE s32 CTexture_vfunc_30(const IMatTextureObj* pThis)
{
    s32 nRef = pThis->m_nRefCount1C;
    if (nRef <= 0)
        return Mat_TextureZeroRef(pThis);
    return nRef;
}

// @decomp va=0x140401610 symbol=MatStdException_What status=cleaned name=shared_vfunc_401610 subsys=rendering
extern "C" DECOMP_NOINLINE const char* MatStdException_What(const MatStdExceptionObj* pThis)
{
    const char* pszMsg = reinterpret_cast<const char*>(pThis->m_Data.m_nData0);
    return pszMsg ? pszMsg : "Unknown exception";
}

// @decomp va=0x1404016d0 symbol=MatStdException_Dtor status=cleaned name=sub_1404016d0 subsys=rendering
extern "C" DECOMP_NOINLINE void MatStdException_Dtor(MatStdExceptionObj* pThis)
{
    pThis->m_pVTable = &g_MatStdExcVTable;
    Mat_StdExcDestroy(&pThis->m_Data);
}
