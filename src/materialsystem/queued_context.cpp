// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// MaterialSystem queued render context, texture dispatch, and math helpers
// ============================================================================

struct QueuedRenderTargetVTable
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual s32 GetActualWidth() = 0;  // +0x18 (slot 3)
    virtual s32 GetActualHeight() = 0; // +0x20 (slot 4)
};

struct QueuedRTStackFrame
{
    QueuedRenderTargetVTable* m_pRT; // +0x00
    u8 m_Pad08[0x84];
    s32 m_nViewportX;                // +0x8C
    s32 m_nViewportY;                // +0x90
    s32 m_nViewportW;                // +0x94
    s32 m_nViewportH;                // +0x98
    u32 m_nPad9C;                    // +0x9C
};

struct CMatQueuedRenderContextObj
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
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
    virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0;
    virtual void S38() = 0; virtual void S39() = 0; virtual void S3A() = 0; virtual void S3B() = 0;
    virtual void S3C() = 0; virtual void S3D() = 0; virtual void S3E() = 0; virtual void S3F() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S4A() = 0; virtual void S4B() = 0;
    virtual void S4C() = 0; virtual void S4D() = 0; virtual void S4E() = 0; virtual void S4F() = 0;
    virtual void S50() = 0; virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0;
    virtual void S54() = 0; virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0;
    virtual void S58() = 0; virtual void S59() = 0; virtual void S5A() = 0; virtual void S5B() = 0;
    virtual void S5C() = 0; virtual void S5D() = 0; virtual void S5E() = 0; virtual void S5F() = 0;
    virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0; virtual void S63() = 0;
    virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0; virtual void S67() = 0;
    virtual void S68() = 0; virtual void S69() = 0; virtual void S6A() = 0; virtual void S6B() = 0;
    virtual void S6C() = 0; virtual void S6D() = 0; virtual void S6E() = 0; virtual void S6F() = 0;
    virtual void S70() = 0; virtual void S71() = 0; virtual void S72() = 0; virtual void S73() = 0;
    virtual void S74() = 0; virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0;
    virtual void S78() = 0; virtual void S79() = 0; virtual void S7A() = 0; virtual void S7B() = 0;
    virtual void S7C() = 0; virtual void S7D() = 0; virtual void S7E() = 0; virtual void S7F() = 0;
    virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0; virtual void S83() = 0;
    virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0; virtual void S87() = 0;
    virtual void S88() = 0; virtual void S89() = 0; virtual void S8A() = 0; virtual void S8B() = 0;
    virtual void S8C() = 0; virtual void S8D() = 0; virtual void S8E() = 0; virtual void S8F() = 0;
    virtual void S90() = 0; virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0;
    virtual void S94() = 0; virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0;
    virtual void S98() = 0; virtual void S99() = 0; virtual void S9A() = 0; virtual void S9B() = 0;
    virtual void S9C() = 0; virtual void S9D() = 0; virtual void S9E() = 0; virtual void S9F() = 0;
    virtual void SA0() = 0; virtual void SA1() = 0; virtual void SA2() = 0; virtual void SA3() = 0;
    virtual void SA4() = 0; virtual void SA5() = 0; virtual void SA6() = 0; virtual void SA7() = 0;
    virtual void SA8() = 0; virtual void SA9() = 0; virtual void SAA() = 0; virtual void SAB() = 0;
    virtual void SAC() = 0; virtual void SAD() = 0; virtual void SAE() = 0; virtual void SAF() = 0;
    virtual void SB0() = 0; virtual void SB1() = 0; virtual void SB2() = 0; virtual void SB3() = 0;
    virtual void SB4() = 0; virtual void SB5() = 0; virtual void SB6() = 0; virtual void SB7() = 0;
    virtual void SB8() = 0; virtual void SB9() = 0; virtual void SBA() = 0; virtual void SBB() = 0;
    virtual void SBC() = 0; virtual void SBD() = 0; virtual void SBE() = 0; virtual void SBF() = 0;
    virtual void SC0() = 0; virtual void SC1() = 0; virtual void SC2() = 0; virtual void SC3() = 0;
    virtual void VFunc620(s32 nZero) = 0; // +0x620 (slot 196 = 0xC4)
    virtual void SC5() = 0; virtual void SC6() = 0; virtual void SC7() = 0;
    virtual void SC8() = 0; virtual void SC9() = 0; virtual void SCA() = 0; virtual void SCB() = 0;
    virtual void VFunc660() = 0;          // +0x660 (slot 204 = 0xCC)

    u8 m_Pad08[0x50];
    QueuedRTStackFrame* m_pRTStack;       // +0x58
    u8 m_Pad60[0x10];
    s32 m_nRTStackDepth;                  // +0x70
};

struct IQSyncRenderCtx
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void VFunc40() = 0;                      // +0x40 (slot 8)
    virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void VFunc60(s32 nVal, bool bFlag) = 0;  // +0x60 (slot 12)
    virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0;
    virtual void VFunc90() = 0;                      // +0x90 (slot 18)
    virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
    virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
    virtual void VFuncD0() = 0;                      // +0xD0 (slot 26)
    virtual void S1B() = 0; virtual void S1C() = 0;
    virtual void VFuncE8() = 0;                      // +0xE8 (slot 29)
    virtual void VFuncF0() = 0;                      // +0xF0 (slot 30)
};

struct IQTexTarget148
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
    virtual void VFunc148(u32 a, u32 b, u32 c) = 0;  // +0x148 (slot 41)
};

struct QEntry136
{
    u8 m_Data[0x88];
};

struct QSpriteShaderParams
{
    u8* m_pStateBytes;               // +0x00
    u32* m_pShaderBits;              // +0x08
};

struct QAsyncReqEntry64
{
    u8 m_Data[0x40];
};

struct QRefHandleTexture
{
    u8 m_Pad0[0x10];
    u16 m_nHandle10;                 // +0x10
};

struct QPackedRangeObj
{
    u8 m_Pad0[0x10];
    u32 m_nLimit10;                  // +0x10
    u32 m_nPad14;                    // +0x14
    u64 m_nPacked18;                 // +0x18
};

struct QSubObjD0
{
    u8 m_Pad0[0xD0];
    void* m_pFieldD0;                // +0xD0
};

struct QLinkCursor
{
    u64 m_nPad00;                    // +0x00
    u8* m_pBase08;                   // +0x08
    u32 m_nPad10;                    // +0x10
    u32 m_nCur14;                    // +0x14
};

extern "C"
{
    extern s32 g_nQueuedBackBufferW;
    extern s32 g_nQueuedBackBufferH;
    extern u8 g_QMatSysIfaceBuf[8];
    extern u8 g_QSyncCtxBuf[8];
    extern u8 g_QRenderStateBlob[0x4018];
    extern u16 g_nQTexBaseHandle;
    extern QEntry136 g_QEntries136[65536];
    extern s32 g_nQRenderState127;
    extern u32 g_nQRenderDirtyFlags;
    extern QAsyncReqEntry64 g_QAsyncRequests[256];
    extern u8 g_bQTexBindEnabled;
    extern void* g_pQDebugTexInfo;
    extern u8 g_QGlobalObjF6C50[8];
    extern void* g_pQSwapPtr;

    extern f32 QMat_FModF(f32 x, f32 y);
    extern void QMat_CopyStateBlob(void* pDst, const void* pSrc, u32 nBytes);
    extern void ShaderAPI_BindTextureHandleSRV(u32 nStage, u16 nHandle);
    extern void QMat_BindTexHandle_1404131A0(u32 nStage, u16 nHandle);
    extern s32 QMat_FSCheckAsync(QAsyncReqEntry64* pReq);
    extern void QMat_DrawCall96(void* pA, void* pB, s32 nNegOne, u32 nZero);
    extern void QMat_DrawCall100(void* pA, void* pB, s32 nNegOne, u32 nZero);
    extern u64 QMat_GetTimestamp();
    extern void QMat_UpdateDebugTex(s32 nZero);
    extern void QMat_Call61(void* pA, u16 nB);
    extern void QMat_CallF6C50(void* pObj);
    extern void QMat_CallF8A70(void* pObj);
    extern void QMat_Call188(u32 a, u32 b, u32 c);
    extern void QMat_Call83(u32 a, void* b, u32 c);
    extern void** QMat_GetPtrSlot();
}

// ============================================================================
// Render context viewport, math, and dispatch helpers
// ============================================================================

// @decomp va=0x1403ccee0 symbol=CMatQueuedRenderContext_vfunc_18 status=cleaned name=CMatQueuedRenderContext::vfunc_18 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_18(CMatQueuedRenderContextObj* pThis, s32* pWidth, s32* pHeight)
{
    QueuedRenderTargetVTable* pRT = pThis->m_pRTStack[pThis->m_nRTStackDepth - 1].m_pRT;
    if (pRT)
    {
        *pWidth = pRT->GetActualWidth();
        *pHeight = pRT->GetActualHeight();
        return;
    }
    *pWidth = g_nQueuedBackBufferW;
    *pHeight = g_nQueuedBackBufferH;
}

// @decomp va=0x1403cd500 symbol=CMatQueuedRenderContext_vfunc_63 status=cleaned name=CMatQueuedRenderContext::vfunc_63 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_63(CMatQueuedRenderContextObj* pThis, s32* pX, s32* pY, s32* pW, s32* pH)
{
    QueuedRTStackFrame* pFrame = &pThis->m_pRTStack[pThis->m_nRTStackDepth - 1];
    if (pFrame->m_nViewportW >= 0 && pFrame->m_nViewportH >= 0)
    {
        *pX = pFrame->m_nViewportX;
        *pY = pFrame->m_nViewportY;
        *pW = pFrame->m_nViewportW;
        *pH = pFrame->m_nViewportH;
        return;
    }
    *pY = 0;
    *pX = 0;
    QueuedRenderTargetVTable* pRT = pFrame->m_pRT;
    if (!pRT)
    {
        *pW = g_nQueuedBackBufferW;
        *pH = g_nQueuedBackBufferH;
        return;
    }
    *pW = pRT->GetActualWidth();
    *pH = pFrame->m_pRT->GetActualHeight();
}

// @decomp va=0x1403d4190 symbol=CMatRenderContext_vfunc_63 status=cleaned name=CMatRenderContext::vfunc_63 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_63(CMatQueuedRenderContextObj* pThis, s32* pX, s32* pY, s32* pW, s32* pH)
{
    QueuedRTStackFrame* pFrame = &pThis->m_pRTStack[pThis->m_nRTStackDepth - 1];
    if (pFrame->m_nViewportW > 0 && pFrame->m_nViewportH > 0)
    {
        *pX = pFrame->m_nViewportX;
        *pY = pFrame->m_nViewportY;
        *pW = pFrame->m_nViewportW;
        *pH = pFrame->m_nViewportH;
        return;
    }
    *pY = 0;
    *pX = 0;
    QueuedRenderTargetVTable* pRT = pFrame->m_pRT;
    if (!pRT)
    {
        *pW = g_nQueuedBackBufferW;
        *pH = g_nQueuedBackBufferH;
        return;
    }
    *pW = pRT->GetActualWidth();
    *pH = pFrame->m_pRT->GetActualHeight();
}

// @decomp va=0x14042ff30 symbol=Math_AngleDiff status=cleaned name=sub_14042ff30 subsys=rendering
extern "C" DECOMP_NOINLINE f32 Math_AngleDiff(f32 flDest, f32 flSrc)
{
    f32 flDelta = QMat_FModF(flDest - flSrc, 360.0f);
    if (flDest > flSrc)
    {
        if (flDelta >= 180.0f)
            flDelta += -360.0f;
    }
    else
    {
        if (flDelta <= -180.0f)
            flDelta += 360.0f;
    }
    return flDelta;
}

// @decomp va=0x1403ca5b0 symbol=MatSys_DispatchGlobalE8 status=cleaned name=sub_1403ca5b0 subsys=rendering
extern "C" DECOMP_NOINLINE void MatSys_DispatchGlobalE8()
{
    reinterpret_cast<IQSyncRenderCtx*>(g_QMatSysIfaceBuf)->VFuncE8();
}

// @decomp va=0x1403cf2a0 symbol=CMatQueuedRenderContext_vfunc_137 status=cleaned name=CMatQueuedRenderContext::vfunc_137 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_137(void* /*pThis*/, void* pDst)
{
    QMat_CopyStateBlob(pDst, g_QRenderStateBlob, 0x4018u);
}

// @decomp va=0x1403d1e50 symbol=CMatRenderContext_vfunc_159 status=cleaned name=CMatRenderContext::vfunc_159 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_159(void* /*pThis*/)
{
    ShaderAPI_BindTextureHandleSRV(0x3Cu, static_cast<u16>(g_nQTexBaseHandle + 2u));
}

// @decomp va=0x1403d1e70 symbol=CMatRenderContext_vfunc_160 status=cleaned name=CMatRenderContext::vfunc_160 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_160(void* /*pThis*/)
{
    ShaderAPI_BindTextureHandleSRV(0x3Cu, static_cast<u16>(g_nQTexBaseHandle + 0x23u));
}

// @decomp va=0x1403d1ea0 symbol=CMatRenderContext_vfunc_166 status=cleaned name=CMatRenderContext::vfunc_166 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_166(void* /*pThis*/)
{
    reinterpret_cast<IQSyncRenderCtx*>(g_QSyncCtxBuf)->VFuncF0();
}

// @decomp va=0x1403d1f20 symbol=CMatRenderContext_vfunc_170 status=cleaned name=CMatRenderContext::vfunc_170 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_170(void* /*pThis*/)
{
    reinterpret_cast<IQSyncRenderCtx*>(g_QSyncCtxBuf)->VFunc90();
}

// @decomp va=0x1403d1f40 symbol=CMatRenderContext_vfunc_171 status=cleaned name=CMatRenderContext::vfunc_171 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_171(void* /*pThis*/, s32 nVal)
{
    reinterpret_cast<IQSyncRenderCtx*>(g_QSyncCtxBuf)->VFunc60(nVal, true);
}

// @decomp va=0x1403d1fe0 symbol=CMatRenderContext_vfunc_176 status=cleaned name=CMatRenderContext::vfunc_176 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_176(void* /*pThis*/)
{
    reinterpret_cast<IQSyncRenderCtx*>(g_QSyncCtxBuf)->VFuncD0();
}

// @decomp va=0x1403d2000 symbol=CMatRenderContext_vfunc_177 status=cleaned name=CMatRenderContext::vfunc_177 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_177(void* /*pThis*/)
{
    reinterpret_cast<IQSyncRenderCtx*>(g_QSyncCtxBuf)->VFuncE8();
}

// @decomp va=0x1403d3d80 symbol=CMatRenderContext_vfunc_49 status=cleaned name=CMatRenderContext::vfunc_49 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_49(void* /*pThis*/, IQTexTarget148* pTex)
{
    pTex->VFunc148(0u, 0u, 0u);
}

// @decomp va=0x140408fc0 symbol=ShaderAPI_GetMeshSlot136 status=cleaned name=sub_140408fc0 subsys=rendering
extern "C" DECOMP_NOINLINE QEntry136* ShaderAPI_GetMeshSlot136(u16 nIdx)
{
    return &g_QEntries136[nIdx];
}

// @decomp va=0x1403d4880 symbol=CMatRenderContext_vfunc_127 status=cleaned name=CMatRenderContext::vfunc_127 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_127(void* /*pThis*/, s32 nVal)
{
    if (g_nQRenderState127 != nVal)
    {
        g_nQRenderDirtyFlags |= 4u;
        g_nQRenderState127 = nVal;
    }
}

// @decomp va=0x140423f80 symbol=SpriteShader_InitParams status=cleaned name=Sprite::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void SpriteShader_InitParams(void* /*pThis*/, const QSpriteShaderParams* pParams)
{
    *pParams->m_pShaderBits |= 0x642u;
    u8* pState = pParams->m_pStateBytes;
    pState[0x11] |= 1u;
    pState[0x17] |= 1u;
}

// @decomp va=0x140439800 symbol=FS_CheckAsyncSlot status=cleaned name=sub_140439800 subsys=rendering
extern "C" DECOMP_NOINLINE s32 FS_CheckAsyncSlot(u8 nSlot)
{
    return QMat_FSCheckAsync(&g_QAsyncRequests[nSlot]);
}

// @decomp va=0x1403d0ab0 symbol=CMatRenderContext_vfunc_96 status=cleaned name=CMatRenderContext::vfunc_96 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_96(void* /*pThis*/, void* pA, void* pB)
{
    u32 last;
    _addcarry_u32(0, 0, 0, &last);
    u32 mask;
    _addcarry_u32(0, 0xffffffffu, 0, &mask);
    QMat_DrawCall96(pA, pB, mask, last);
}

// @decomp va=0x1403d0bb0 symbol=CMatRenderContext_vfunc_100 status=cleaned name=CMatRenderContext::vfunc_100 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_100(void* /*pThis*/, void* pA, void* pB)
{
    u32 last;
    _addcarry_u32(0, 0, 0, &last);
    u32 mask;
    _addcarry_u32(0, 0xffffffffu, 0, &mask);
    QMat_DrawCall100(pA, pB, mask, last);
}

// @decomp va=0x1403d4b60 symbol=CMatRenderContext_vfunc_120 status=cleaned name=CMatRenderContext::vfunc_120 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_120(void* /*pThis*/, u64* pOut)
{
    *pOut = QMat_GetTimestamp();
}

// @decomp va=0x1403d55f0 symbol=CReferenceToHandleTexture_vfunc_34 status=cleaned name=CReferenceToHandleTexture::vfunc_34 subsys=rendering
extern "C" DECOMP_NOINLINE void CReferenceToHandleTexture_vfunc_34(const QRefHandleTexture* pThis, u32 nStage)
{
    if (g_bQTexBindEnabled != 0)
    {
        QMat_BindTexHandle_1404131A0(nStage, pThis->m_nHandle10);
    }
}

// @decomp va=0x1403de3d0 symbol=Mat_IsPackedRangeActive status=cleaned name=sub_1403de3d0 subsys=rendering
extern "C" DECOMP_NOINLINE bool Mat_IsPackedRangeActive(const QPackedRangeObj* pObj)
{
    u32 nVal = static_cast<u32>(pObj->m_nPacked18 >> 32);
    return nVal <= pObj->m_nLimit10 && nVal != 0u;
}

// @decomp va=0x140401580 symbol=CDebugTextureInfoDX11_vfunc_0 status=cleaned name=CDebugTextureInfoDX11::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* CDebugTextureInfoDX11_vfunc_0(void* /*pThis*/)
{
    QMat_UpdateDebugTex(0);
    return g_pQDebugTexInfo;
}

// ============================================================================
// Small render context forwarding and utility leaf helpers (14 functions)
// ============================================================================

// @decomp va=0x1403d0ea0 symbol=CMatRenderContext_vfunc_61 status=cleaned name=CMatRenderContext::vfunc_61 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_61(void* /*pThis*/, void* pA, u16 nB)
{
    QMat_Call61(pA, nB);
}

// @decomp va=0x1403d2e70 symbol=CMatRenderContext_vfunc_205 status=cleaned name=CMatRenderContext::vfunc_205 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_205(CMatQueuedRenderContextObj* pThis)
{
    pThis->VFunc620(0);
}

// @decomp va=0x1403f6c50 symbol=Mat_DispatchGlobalF6C50 status=cleaned name=sub_1403f6c50 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_DispatchGlobalF6C50()
{
    QMat_CallF6C50(g_QGlobalObjF6C50);
}

// @decomp va=0x1403f8a70 symbol=Mat_ForwardFieldD0 status=cleaned name=sub_1403f8a70 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_ForwardFieldD0(const QSubObjD0* pObj)
{
    QMat_CallF8A70(pObj->m_pFieldD0);
}

// @decomp va=0x1403de2f0 symbol=Mat_AdvanceLinkCursor status=cleaned name=sub_1403de2f0 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_AdvanceLinkCursor(QLinkCursor* pCursor)
{
    pCursor->m_nCur14 = *reinterpret_cast<u32*>(pCursor->m_pBase08 + pCursor->m_nCur14);
}

// @decomp va=0x1403d21f0 symbol=CMatRenderContext_vfunc_188 status=cleaned name=CMatRenderContext::vfunc_188 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_188(void* /*pThis*/, u32 a, u32 b, u32 c)
{
    QMat_Call188(a, b, c);
}

// @decomp va=0x140441210 symbol=Mat_SwapGlobalPtr status=cleaned name=sub_140441210 subsys=rendering
extern "C" DECOMP_NOINLINE void* Mat_SwapGlobalPtr(void* pNew)
{
    void* pOld = g_pQSwapPtr;
    g_pQSwapPtr = pNew;
    return pOld;
}

// @decomp va=0x1403d06a0 symbol=CMatRenderContext_vfunc_83 status=cleaned name=CMatRenderContext::vfunc_83 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_83(void* /*pThis*/, u32 a, void* b, u32 c)
{
    QMat_Call83(a, b, c);
}

// @decomp va=0x14043cfe0 symbol=Mat_DerefSlotPtr status=cleaned name=sub_14043cfe0 subsys=rendering
extern "C" DECOMP_NOINLINE void* Mat_DerefSlotPtr()
{
    return *QMat_GetPtrSlot();
}
