#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// Material system, render context, texture, and shader structures
// ============================================================================

struct ITextureBindable
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual u16 GetShaderAPITextureBindHandle(s32 nFrame) = 0; // +0x158 (slot 43)
};

struct IReleasableObject
{
    virtual void ScalarDeletingDtor(u32 nFlags) = 0; // +0x00
    virtual void Slot01() = 0;                       // +0x08
    virtual IReleasableObject* Release() = 0;        // +0x10
};

struct CTextureRegeneratorOwner
{
    u8 m_Pad0[0x58];
    IReleasableObject* m_pRegen;     // +0x58
};

struct RenderShaderFlags
{
    u32 m_nFlags1;
    u32 m_nFlags2;
};

struct RenderShaderContext
{
    void* m_pUnknown0;
    RenderShaderFlags* m_pFlags;
};

struct ShaderBindParams
{
    u8 m_Pad0[0x28];
    ITextureBindable* m_pBaseTexture; // +0x28
    u8 m_Pad1[0x18];
    s32 m_nMode;                      // +0x48
};

struct ShaderBindOutput
{
    u8 m_Pad0[0x78];
    u16 m_nTexHandle;                 // +0x78
};

struct ComputeShaderInitDesc
{
    u8 m_Pad0[0x38];
    void* m_pParamTable;              // +0x38
    u8 m_Pad1[0x28];
    const char* m_pName;              // +0x68
    u8 m_Pad2[0x14];
    u32 m_nFlags;                     // +0x84
};

struct ComputeShaderInitExtra
{
    u64 m_nReserved;
    void* m_pExtraData;               // +0x08
};

struct RenderFrameStatsBlock
{
    u8 m_Pad0[0x68];
    u32 m_nFrameIndex;                // +0x68
    u32 m_nSubCount;                  // +0x6C
    f32 m_flFrameTime;                // +0x70
    u32 m_nAccumLo;                   // +0x74
    u32 m_nAccumHi;                   // +0x78
    u32 m_nTail;                      // +0x7C
};

struct ViewportStackEntry
{
    u8 m_Data[0x50];
};

struct CMatRenderContextViewportState
{
    u8 m_Pad0[0x140];
    ViewportStackEntry m_Stack[4];    // +0x140..+0x280
    u32 m_nStackTop;                  // +0x280
};

struct RenderDrawCallDesc
{
    u32 m_nReserved;                  // +0x00
    u32 m_nArg1;                      // +0x04
    void* m_pArg0;                    // +0x08
    void* m_pArg2;                    // +0x10
    u32 m_nArg3;                      // +0x18
    u32 m_nArg4;                      // +0x1C
    void* m_pArg5;                    // +0x20
};

struct RenderFrameRingEntry
{
    u8 m_Data[0x40];
};

struct ScratchBufferSlot
{
    u8 m_Data[0x800];
    u8 m_bInUse;                      // +0x800
    u8 m_Pad[7];
};

struct IMaterialSystemDevice
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
    virtual void* GetRenderContext() = 0; // +0x180 (slot 48)
};

struct ID3D11DeviceContextStub
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual s32 GetData(void* pAsync, void* pData, u32 nDataSize, u32 nFlags) = 0; // +0xE8 (slot 29)
};

extern "C"
{
    extern u32 g_nRenderStateFlags_14D3FC740;
    extern RenderFrameStatsBlock* g_pRenderFrameStats;
    extern void* g_pDebugTextures[];
    extern f32 g_flClearColorR;
    extern f32 g_flClearColorG;
    extern f32 g_flClearColorB;
    extern f32 g_flClearColorA;
    extern u8 g_bDebugModeFlag0;
    extern u8 g_bDebugModeFlag1;
    extern u8 g_bDebugModeFlag2;
    extern u32 g_nDebugModeBits;
    extern u32 g_nFrameRingToken;
    extern RenderFrameRingEntry g_FrameRingEntries[4096];
    extern ScratchBufferSlot g_ScratchBufferSlots[4];
    extern IMaterialSystemDevice* g_pMaterialSystemDevice;
    extern f32 g_flInvViewportX;
    extern f32 g_flInvViewportY;
    extern f32 g_flViewportX;
    extern f32 g_flViewportY;
    extern u16 g_hBoundDepthTexture;
    extern u16 g_hBoundNormalTexture;
    extern ID3D11DeviceContextStub* g_pD3D11Context;
    extern void* g_pSyncQuery;
    extern bool g_bStreamingSlotsActive;
    extern u16 g_nStreamingSlotBase;
    extern s32 g_nPendingFlushCount;
    extern void* g_pFlushBufA;
    extern void* g_pFlushBufB;

    extern void* MatSys_CreateRenderTargetEx(u32 a1, void* a2, u32 a3, void* a4);
    extern void RenderCtx_SetRenderTargetEx(u32 a1, void* a2, void* a3, void* a4, bool bFlag);
    extern void Shader_SetStateFlag2(RenderShaderContext* pCtx, s32 nFlag);
    extern void DebugTex_Sync(s32 nFlags);
    extern void FS_ReadAsyncFile(void* a, void* b, void* c, void* d, u64 e, u64 f, u32 g);
    extern void ShaderAPI_BindSpecialTexture(u32 nSlot, u16 hTex);
    extern void ShaderAPI_SetViewport(ViewportStackEntry* pViewport);
    extern void RenderDraw_SubmitInternal(void* a0, u32 a1, void* a2, u32 a3, u32 a4, void* a5);
    extern void ShaderAPI_SetDebugMode(u32 nMode);
    extern void RenderQueue_PreSubmit();
    extern void RenderQueue_SubmitToken(u32 nToken, RenderFrameRingEntry* pEntry);
    extern void MatSys_PreAllocRT(void* pThis);
    extern void TexMgr_AllocateStandardRenderTargets(void* pCtx);
    extern void CMaterialSystem_PostAllocRT(void* pThis);
    extern void StreamingSlot_Release(u16 nSlot);
    extern void RenderFlush_Commit();
    extern void RenderBuf_Release(void* pBuf);
}

// ============================================================================
// CMaterialSystem & CMatRenderContext methods
// ============================================================================

// @decomp va=0x1403c6640 symbol=CMaterialSystem_vfunc_172 status=cleaned name=CMaterialSystem::vfunc_172 subsys=rendering
extern "C" DECOMP_NOINLINE void* CMaterialSystem_vfunc_172(void* /*pThis*/, u32 a1, void* a2, u32 a3, void* a4)
{
    return MatSys_CreateRenderTargetEx(a1, a2, a3, a4);
}

// @decomp va=0x1403d2020 symbol=CMatRenderContext_vfunc_179 status=cleaned name=CMatRenderContext::vfunc_179 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_179(void* /*pThis*/, u32 a1, void* a2, void* a3)
{
    RenderCtx_SetRenderTargetEx(a1, a2, a2, a3, true);
}

// @decomp va=0x1403d2040 symbol=CMatRenderContext_vfunc_180 status=cleaned name=CMatRenderContext::vfunc_180 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_180(void* /*pThis*/, u32 a1, void* a2, void* a3)
{
    RenderCtx_SetRenderTargetEx(a1, a2, a2, a3, false);
}

// @decomp va=0x1403d4400 symbol=CMatRenderContext_vfunc_72 status=cleaned name=CMatRenderContext::vfunc_72 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_72(void* /*pThis*/, bool bEnable)
{
    g_nRenderStateFlags_14D3FC740 = (g_nRenderStateFlags_14D3FC740 & ~0x20u) | (static_cast<u32>(bEnable) << 5);
}

// @decomp va=0x14041d430 symbol=DebugDrawEnvmapMask_CShader_vfunc_6 status=cleaned name=DebugDrawEnvmapMask::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void DebugDrawEnvmapMask_CShader_vfunc_6(void* /*pThis*/, RenderShaderContext* pCtx)
{
    pCtx->m_pFlags->m_nFlags2 |= 0x40000u;
    Shader_SetStateFlag2(pCtx, 6);
}

// @decomp va=0x1403f8110 symbol=RenderFrameStats_BeginFrame status=cleaned name=sub_1403f8110 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderFrameStats_BeginFrame(f32 flTime)
{
    RenderFrameStatsBlock* pStats = g_pRenderFrameStats;
    pStats->m_nFrameIndex++;
    pStats->m_flFrameTime = flTime;
    pStats->m_nSubCount = 0;
    pStats->m_nAccumLo = 0;
    pStats->m_nAccumHi = 0;
    pStats->m_nTail = 0;
}

// @decomp va=0x1404015a0 symbol=CDebugTextureInfoDX11_vfunc_1 status=cleaned name=CDebugTextureInfoDX11::vfunc_1 subsys=rendering
extern "C" DECOMP_NOINLINE void* CDebugTextureInfoDX11_vfunc_1(void* /*pThis*/, s32 nIndex)
{
    DebugTex_Sync(0);
    return g_pDebugTextures[nIndex];
}

// @decomp va=0x140404440 symbol=Render_SetClearColor4f status=cleaned name=sub_140404440 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_SetClearColor4f(f32 r, f32 g, f32 b, f32 a)
{
    g_flClearColorR = r;
    g_flClearColorG = g;
    g_flClearColorB = b;
    g_flClearColorA = a;
}

// @decomp va=0x14041eb70 symbol=Downsample4x4_CShader_vfunc_11 status=cleaned name=Downsample4x4::CShader::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void Downsample4x4_CShader_vfunc_11(void* /*pThis*/, ShaderBindParams* pParams, ShaderBindOutput* pOut)
{
    pOut->m_nTexHandle = pParams->m_pBaseTexture->GetShaderAPITextureBindHandle(0);
}

// @decomp va=0x140420f80 symbol=FrameColorCompute_CShader_vfunc_10 status=cleaned name=FrameColorCompute::CShader::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE s32 FrameColorCompute_CShader_vfunc_10(void* /*pThis*/, void* /*pA1*/, ComputeShaderInitExtra* pExtra, ComputeShaderInitDesc* pDesc)
{
    pDesc->m_pParamTable = nullptr;
    pDesc->m_nFlags = 0;
    pExtra->m_pExtraData = nullptr;
    pDesc->m_pName = "frame_color_cs50";
    return 1;
}

// @decomp va=0x140439650 symbol=FS_ReadAsyncFile_Simple status=cleaned name=sub_140439650 subsys=rendering
extern "C" DECOMP_NOINLINE void FS_ReadAsyncFile_Simple(void* a, void* b, void* c, void* d, u32 g)
{
    FS_ReadAsyncFile(a, b, c, d, 0, 0, g);
}

// @decomp va=0x1403d1e20 symbol=CMatRenderContext_vfunc_158 status=cleaned name=CMatRenderContext::vfunc_158 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_158(void* /*pThis*/, ITextureBindable* pTex)
{
    u16 hTex = pTex->GetShaderAPITextureBindHandle(0);
    ShaderAPI_BindSpecialTexture(0x23u, hTex);
}

// @decomp va=0x1403d42b0 symbol=CMatRenderContext_vfunc_68 status=cleaned name=CMatRenderContext::vfunc_68 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_68(CMatRenderContextViewportState* pThis)
{
    --pThis->m_nStackTop;
    ShaderAPI_SetViewport(&pThis->m_Stack[pThis->m_nStackTop]);
}

// @decomp va=0x1403cdf70 symbol=RenderDraw_SubmitDesc status=cleaned name=sub_1403cdf70 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDraw_SubmitDesc(void* /*pThis*/, RenderDrawCallDesc* pDesc)
{
    RenderDraw_SubmitInternal(pDesc->m_pArg0, pDesc->m_nArg1, pDesc->m_pArg2, pDesc->m_nArg3, pDesc->m_nArg4, pDesc->m_pArg5);
}

// @decomp va=0x1403d2df0 symbol=CMatRenderContext_vfunc_193 status=cleaned name=CMatRenderContext::vfunc_193 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_193(void* /*pThis*/, u32 nMode)
{
    g_nDebugModeBits = (static_cast<u32>(g_bDebugModeFlag0) + (static_cast<u32>(g_bDebugModeFlag1) + static_cast<u32>(g_bDebugModeFlag2) * 2u) * 4u) << 27;
    ShaderAPI_SetDebugMode(nMode);
}

// @decomp va=0x1403de900 symbol=RenderQueue_FlushAndSubmit status=cleaned name=sub_1403de900 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderQueue_FlushAndSubmit()
{
    RenderQueue_PreSubmit();
    u32 nToken = g_nFrameRingToken;
    RenderQueue_SubmitToken(nToken, &g_FrameRingEntries[nToken & 0xFFFu]);
}

// @decomp va=0x140410f50 symbol=ScratchBuffer_AllocSlot status=cleaned name=sub_140410f50 subsys=rendering
extern "C" DECOMP_NOINLINE ScratchBufferSlot* ScratchBuffer_AllocSlot()
{
    s64 nCur = reinterpret_cast<s64>(g_ScratchBufferSlots);
    s64 nEnd = reinterpret_cast<s64>(&g_ScratchBufferSlots[4]);
    do
    {
        ScratchBufferSlot* pSlot = reinterpret_cast<ScratchBufferSlot*>(nCur);
        if (!pSlot->m_bInUse)
        {
            pSlot->m_bInUse = 1;
            return pSlot;
        }
        nCur += sizeof(ScratchBufferSlot);
    } while (nCur < nEnd);
    return nullptr;
}

// @decomp va=0x1403ca290 symbol=CMaterialSystem_vfunc_139 status=cleaned name=CMaterialSystem::vfunc_139 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_139(void* pThis)
{
    MatSys_PreAllocRT(pThis);
    TexMgr_AllocateStandardRenderTargets(g_pMaterialSystemDevice->GetRenderContext());
    CMaterialSystem_PostAllocRT(pThis);
}

// @decomp va=0x1403d7460 symbol=CTexture_vfunc_16 status=cleaned name=CTexture::vfunc_16 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_16(CTextureRegeneratorOwner* pThis, IReleasableObject* pNewRegen, bool bReleaseOld)
{
    if (pThis->m_pRegen && bReleaseOld)
    {
        pThis->m_pRegen->Release();
    }
    pThis->m_pRegen = pNewRegen;
}

// @decomp va=0x1403d07b0 symbol=CMatRenderContext_vfunc_64 status=cleaned name=CMatRenderContext::vfunc_64 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_64(void* /*pThis*/, f32 flX, f32 flY)
{
    g_flViewportX = flX;
    g_flInvViewportX = 1.0f / flX;
    g_flViewportY = flY;
    g_flInvViewportY = 1.0f / flY;
}

// @decomp va=0x1403d47d0 symbol=CMatRenderContext_vfunc_124 status=cleaned name=CMatRenderContext::vfunc_124 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_124(void* /*pThis*/, ITextureBindable* pTex)
{
    g_hBoundDepthTexture = pTex ? pTex->GetShaderAPITextureBindHandle(0) : 0u;
}

// @decomp va=0x1403d4840 symbol=CMatRenderContext_vfunc_126 status=cleaned name=CMatRenderContext::vfunc_126 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_126(void* /*pThis*/, ITextureBindable* pTex)
{
    g_hBoundNormalTexture = pTex ? pTex->GetShaderAPITextureBindHandle(0) : 0u;
}

// @decomp va=0x1404079b0 symbol=D3D11_IsSyncQueryComplete status=cleaned name=sub_1404079b0 subsys=rendering
extern "C" DECOMP_NOINLINE bool D3D11_IsSyncQueryComplete()
{
    return g_pD3D11Context->GetData(g_pSyncQuery, nullptr, 0, 0) != 1;
}

// @decomp va=0x140420fb0 symbol=FrameColorCompute_CShader_vfunc_13 status=cleaned name=FrameColorCompute::CShader::vfunc_13 subsys=rendering
extern "C" DECOMP_NOINLINE void FrameColorCompute_CShader_vfunc_13(void* /*pThis*/, ShaderBindParams* pParams, ShaderBindOutput* pOut)
{
    if (pParams->m_nMode == 0)
    {
        pOut->m_nTexHandle = pParams->m_pBaseTexture->GetShaderAPITextureBindHandle(0);
    }
    else
    {
        pOut->m_nTexHandle = 0;
    }
}

// @decomp va=0x1403ff210 symbol=StreamingSlots_ReleasePair status=cleaned name=sub_1403ff210 subsys=rendering
extern "C" DECOMP_NOINLINE void StreamingSlots_ReleasePair()
{
    if (g_bStreamingSlotsActive)
    {
        StreamingSlot_Release(static_cast<u16>(g_nStreamingSlotBase + 0x12u));
        StreamingSlot_Release(static_cast<u16>(g_nStreamingSlotBase + 0x27u));
    }
}

// @decomp va=0x1403fbe40 symbol=RenderBuffers_FlushPending status=cleaned name=sub_1403fbe40 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderBuffers_FlushPending()
{
    if (g_nPendingFlushCount >= 1)
    {
        RenderFlush_Commit();
        RenderBuf_Release(g_pFlushBufA);
        RenderBuf_Release(g_pFlushBufB);
        g_nPendingFlushCount = 0;
    }
}
