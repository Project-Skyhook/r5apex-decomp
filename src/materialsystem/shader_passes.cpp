#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// Shader passes, D3D11 resource binding, draw dispatch, and query structures
// ============================================================================

struct IReleasableObject
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Release() = 0; // +0x10 (slot 2)
};

struct ID3D11DeviceContextOps
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void PSSetShaderResources(u32 nStartSlot, u32 nNumViews, void* const* ppSRVs) = 0;   // +0x40 (slot 8)
    virtual void PSSetShader(void* pPS, void* const* ppClassInstances, u32 nNumClassInstances) = 0; // +0x48 (slot 9)
    virtual void Slot0A() = 0;
    virtual void VSSetShader(void* pVS, void* const* ppClassInstances, u32 nNumClassInstances) = 0; // +0x58 (slot 11)
};

struct ID3D11ContextSetUAVs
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
    virtual void CSSetUnorderedAccessViews(u32 nStartSlot, u32 nNumUAVs, void* const* ppUAVs, const u32* pInitialCounts) = 0; // +0x220 (slot 68)
};

struct StreamReaderState
{
    u8 m_Pad0[0x2A0];
    u64 m_nTotalRead;                // +0x2A0
    u8 m_Pad2A8[0x08];
    u8* m_pSrcPtr;                   // +0x2B0
    u8 m_Pad2B8[0x298];
    u64 m_nDstAvail;                 // +0x550
    u8* m_pDstPtr;                   // +0x558
    u8 m_Pad560[0x08];
    void* m_pNextHandler;            // +0x568
};

struct ScissorContextObj
{
    u8 m_Pad0[0x284];
    u8 m_bStack[4];                  // +0x284
    u32 m_nStackTop;                 // +0x288
};

struct MeshMetricRefA
{
    u8 m_Pad0[0x78];
    u32 m_nMetricB;                  // +0x78
};

struct MeshMetricRefB
{
    u8 m_Pad0[0x14];
    u32 m_nMetricA;                  // +0x14
};

struct MeshMetricTableEntry
{
    MeshMetricRefA* m_pRefA;         // +0x00
    u8 m_Pad08[0x10];
    MeshMetricRefB* m_pRefB;         // +0x18
    u8 m_Pad20[0x08];
};

struct MeshMetricTableOwner
{
    u8 m_Pad0[0x30];
    MeshMetricTableEntry* m_pEntries; // +0x30
};

struct MeshMetricOut
{
    u32 m_nMetricA;                  // +0x00
    u32 m_nMetricB;                  // +0x04
};

struct DrawCallMeshInfo
{
    void* m_pVB;                     // +0x00
    u32 m_nVertCount;                // +0x08
    u32 m_nPad0C;
    u32 m_nIdxOffset;                // +0x10
    u32 m_nIdxCount;                 // +0x14
};

struct DrawCallPrimRange
{
    u32 m_nFirst;                    // +0x00
    u32 m_nCount;                    // +0x04
    u16 m_nPrimType;                 // +0x08
};

struct DrawCallIndirectDesc
{
    void* m_pVB;                     // +0x00
    u32 m_nPad08;
    u16 m_nVertStride;               // +0x0C
    u16 m_nPad0E;
    u32 m_nBaseVertex;               // +0x10
    u32 m_nPad14;
    void* m_pDevice;                 // +0x18
    u8 m_bFlag;                      // +0x20
};

struct CTextureDesc
{
    u8 m_Pad0[0x70];
    u8* m_pResources;                // +0x70
    u8 m_Pad78[0x10];
    s32 m_nResourceCount;            // +0x88
};

struct VtfResourceEntry
{
    u32 m_nTagAndFlags;              // +0x00
    u32 m_nDataSize;                 // +0x04
    void* m_pData;                   // +0x08
};

struct OcclusionPassData
{
    u32 m_nPad0;
    u32 m_nSubPass;                  // +0x04
    u32 m_nReturnVal;                // +0x08
};

struct TextureSlotBlockEntry
{
    u8 m_Pad0[0x18];
    void** m_pSRVOrNested;           // +0x18
    u8 m_Pad20[0x18];
    void* m_pRenderTargetView;       // +0x38
    u8 m_Pad40[0x10];
    u16 m_bIsIndirect;               // +0x50
    u8 m_Pad52[0x06];
};

struct ShaderDynamicStateTable
{
    u8 m_Pad0[0xD48C0];
    u16 m_nSlotKeys[0x40];           // +0xD48C0
    IReleasableObject* m_pSlots[64]; // +0xD4940
};

struct RenderQueryRingEntry
{
    void* m_pOwner;                  // +0x00
    u8 m_Pad08[0x80];
};

struct IRenderTargetCallbacks
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void PreClear() = 0;     // +0x18 (slot 3)
    virtual void PostClear() = 0;    // +0x20 (slot 4)
};

struct RenderContextStackFrame160
{
    IRenderTargetCallbacks* m_pRT;   // +0x00
    u8 m_Pad08[0x98];
};

struct CMatRenderContextClearStack
{
    u8 m_Pad0[0x58];
    RenderContextStackFrame160* m_pStack; // +0x58
    u8 m_Pad60[0x10];
    s32 m_nDepth;                    // +0x70
};

extern "C"
{
    extern ID3D11DeviceContextOps* g_pShaderD3DContext;
    extern ID3D11ContextSetUAVs* g_pShaderD3DContextUAV;
    extern void* g_pActiveVertexShader;
    extern void* g_pActivePixelShader;
    extern u8 g_nActiveVertexDeclSlot;
    extern u64 g_nActiveVertexDeclHash;
    extern f32 g_flClearColorRGBA[4];
    extern u32 g_nSPScissorState;
    extern u32 g_nSPScissorFlag;
    extern u8 g_bSPScissorEnabled;
    extern u32 g_nSPDirtyBits;
    extern MeshMetricTableOwner* g_pMeshMetricTable;
    extern void* g_pSPDrawDevice;
    extern void* g_pSPDrawAuxVB;
    extern void* g_pSPDrawIndirectVB;
    extern void* g_pSPDrawStaticVB;
    extern void* g_pSwapChainHandle;
    extern u8 g_bSwapChainActive;
    extern u8 g_bSwapChainDeferred;
    extern void* g_pSwapChainWindow;
    extern void (*g_pfnShowWindow)(void* hWnd, s32 nCmd);
    extern u32 g_nShaderDynamicStateBits;
    extern s16 g_nTexSlotBaseHandle;
    extern s16 g_nPrimaryRTHandle;
    extern TextureSlotBlockEntry** g_ppTexSlotBlocks;
    extern void* g_pCurrentRTV;
    extern u16 g_nCurrentRTVFormat;
    extern u16 g_nPrimaryRTVFormat;
    extern void* g_pDefaultRTV;
    extern u16 g_nDefaultRTVFormat;
    extern u32 g_nDynamicShaderStateCount;
    extern ShaderDynamicStateTable g_ShaderDynamicStateTable;
    extern u32 g_nQueryRingHead;
    extern u32 g_nQueryRingTail;
    extern RenderQueryRingEntry g_QueryRingEntries[0x2000];
    extern u32 g_nPendingUAVCount;
    extern u32 g_nPrevUAVCount;
    extern void* g_pPendingUAVSlots[8];

    extern bool ShaderAPI_SelectVertexShader(u32 nType, u32 nIndex, u8* pOutSlot);
    extern bool StreamReader_DispatchNext(StreamReaderState* pReader, u64* pRemain);
    extern void SP_ApplyScissorState();
    extern void SP_DispatchDrawCall(void* pDev, void* pVB, u32 nVerts, void* pUnusedR9, u32 nIdxOff, s32 nBaseVert, u8 bFlag, void* pAuxVB, u32 nFirstIdx, u32 nIdxCount, u32 nPrimType, void* pArg, u32 nMode, u64 nNull);
    extern void ShaderDevice_ApplyWindowMode(bool bFlag);
    extern void ShaderDevice_EnqueueWindowMode(void (*pFn)(bool), bool bFlag);
    extern void ShaderAPI_SelectPassVS(u32 nIndex);
    extern IReleasableObject* ShaderState_CreateDynamicSlot(u16 nKey);
    extern void RenderQueryRing_FlushEntry(u32 nIndex);
    extern void ShaderAPI_ClearBuffers(bool bColor, bool bDepth, bool bStencil);
    extern void SP_MemSet(void* pDst, s32 nVal, u64 nSize);
}

// ============================================================================
// Shader pass binding, draw call dispatch, and D3D11 state helpers
// ============================================================================

// @decomp va=0x140418a80 symbol=ShaderAPI_BindVertexDecl status=cleaned name=sub_140418a80 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_BindVertexDecl(u32 nIndex)
{
    u8 nSlot = 0xFFu;
    if (ShaderAPI_SelectVertexShader(1u, nIndex, &nSlot))
    {
        g_pShaderD3DContext->VSSetShader(g_pActiveVertexShader, nullptr, 0u);
    }
    if (nSlot != g_nActiveVertexDeclSlot)
    {
        g_nActiveVertexDeclSlot = nSlot;
        g_nActiveVertexDeclHash = ~0ull;
    }
}

// @decomp va=0x1404425d0 symbol=StreamReader_ReadByteAndDispatch status=cleaned name=sub_1404425d0 subsys=rendering
extern "C" DECOMP_NOINLINE bool StreamReader_ReadByteAndDispatch(StreamReaderState* pReader, u64* pRemain)
{
    u64 nRemain = *pRemain;
    if (nRemain < 1u)
        return false;

    *pReader->m_pDstPtr = *pReader->m_pSrcPtr;
    ++pReader->m_pSrcPtr;
    ++pReader->m_nTotalRead;
    --pReader->m_nDstAvail;
    ++pReader->m_pDstPtr;
    pReader->m_pNextHandler = reinterpret_cast<void*>(&StreamReader_DispatchNext);
    *pRemain = nRemain - 1u;
    return StreamReader_DispatchNext(pReader, pRemain);
}

// @decomp va=0x1403d1750 symbol=CMatRenderContext_vfunc_108 status=cleaned name=CMatRenderContext::vfunc_108 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_108(void* /*pThis*/, u8 r, u8 g, u8 b, u8 a)
{
    g_flClearColorRGBA[0] = static_cast<f32>(r) * (1.0f / 255.0f);
    g_flClearColorRGBA[1] = static_cast<f32>(g) * (1.0f / 255.0f);
    g_flClearColorRGBA[2] = static_cast<f32>(b) * (1.0f / 255.0f);
    g_flClearColorRGBA[3] = static_cast<f32>(a) * (1.0f / 255.0f);
}

// @decomp va=0x1403d42e0 symbol=CMatRenderContext_vfunc_69 status=cleaned name=CMatRenderContext::vfunc_69 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_69(ScissorContextObj* pThis, bool bEnable)
{
    pThis->m_bStack[pThis->m_nStackTop++] = static_cast<u8>((g_nSPScissorState >> 4) & 1u);
    g_nSPScissorState = (g_nSPScissorState & ~0x10u) | (static_cast<u32>(bEnable) << 4);
    SP_ApplyScissorState();
    g_bSPScissorEnabled = (g_nSPScissorFlag != 0);
    g_nSPDirtyBits |= 4u;
}

// @decomp va=0x1403f3730 symbol=RenderMesh_GatherBatchMetrics status=cleaned name=sub_1403f3730 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderMesh_GatherBatchMetrics(const u16* pIndices, u32 nCount, MeshMetricOut* pOut)
{
    if (nCount == 0)
        return;

    MeshMetricTableOwner* pTable = g_pMeshMetricTable;
    u64 nRem = nCount;
    do
    {
        u16 nIdx = *pIndices++;
        MeshMetricTableEntry* pEntry = &pTable->m_pEntries[nIdx];
        pOut->m_nMetricA = pEntry->m_pRefB->m_nMetricA;
        pOut->m_nMetricB = pEntry->m_pRefA->m_nMetricB;
        ++pOut;
    } while (--nRem != 0);
}

// @decomp va=0x140410270 symbol=RenderMesh_DrawIndexedMode1 status=cleaned name=sub_140410270 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderMesh_DrawIndexedMode1(DrawCallMeshInfo* pMesh, void* pArg, void* /*pUnused*/, void* pPass)
{
    SP_DispatchDrawCall(g_pSPDrawDevice, pMesh->m_pVB, pMesh->m_nVertCount, pPass, pMesh->m_nIdxOffset, -1, 0, nullptr, 0u, pMesh->m_nIdxCount, 2u, pArg, 1u, 0ull);
}

// @decomp va=0x1403d07f0 symbol=CMatRenderContext_vfunc_89 status=cleaned name=CMatRenderContext::vfunc_89 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_89(void* /*pThis*/, DrawCallMeshInfo* pMesh, DrawCallPrimRange* pRange, void* pPass)
{
    SP_DispatchDrawCall(g_pSPDrawDevice, pMesh->m_pVB, pMesh->m_nVertCount, pPass, pMesh->m_nIdxOffset, -1, 0, g_pSPDrawAuxVB, pRange->m_nFirst, pRange->m_nCount, pRange->m_nPrimType, nullptr, 4u, 0ull);
}

// @decomp va=0x1403d08f0 symbol=CMatRenderContext_vfunc_92 status=cleaned name=CMatRenderContext::vfunc_92 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_92(void* /*pThis*/, DrawCallIndirectDesc* pDesc, u32 nIdxOffset, DrawCallPrimRange* pRange, void* pArg)
{
    SP_DispatchDrawCall(pDesc->m_pDevice, pDesc->m_pVB, pDesc->m_nVertStride, pRange, nIdxOffset, static_cast<s32>(pDesc->m_nBaseVertex), pDesc->m_bFlag, g_pSPDrawAuxVB, pRange->m_nFirst, pRange->m_nCount, pRange->m_nPrimType, pArg, 4u, 0ull);
}

// @decomp va=0x1403d09d0 symbol=CMatRenderContext_vfunc_94 status=cleaned name=CMatRenderContext::vfunc_94 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_94(void* /*pThis*/, DrawCallIndirectDesc* pDesc, u32 nIdxOffset, DrawCallPrimRange* pRange)
{
    SP_DispatchDrawCall(pDesc->m_pDevice, pDesc->m_pVB, pDesc->m_nVertStride, pRange, nIdxOffset, static_cast<s32>(pDesc->m_nBaseVertex), pDesc->m_bFlag, g_pSPDrawIndirectVB, pRange->m_nFirst, pRange->m_nCount, pRange->m_nPrimType, nullptr, 4u, 0ull);
}

// @decomp va=0x1403d0a40 symbol=CMatRenderContext_vfunc_95 status=cleaned name=CMatRenderContext::vfunc_95 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_95(void* /*pThis*/, DrawCallMeshInfo* pMesh, void* pArg, void* pPass)
{
    SP_DispatchDrawCall(g_pSPDrawDevice, pMesh->m_pVB, pMesh->m_nVertCount, pPass, pMesh->m_nIdxOffset, -1, 0, g_pSPDrawStaticVB, 0x3CF0u, (pMesh->m_nIdxCount - 2u) * 3u, 2u, pArg, 4u, 0ull);
}

// @decomp va=0x1404073c0 symbol=ShaderDevice_SetWindowMode status=cleaned name=sub_1404073c0 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderDevice_SetWindowMode(bool bRestore)
{
    if (!g_pSwapChainHandle || !g_bSwapChainActive)
        return;

    if (bRestore)
    {
        if (g_bSwapChainDeferred)
        {
            ShaderDevice_EnqueueWindowMode(&ShaderDevice_ApplyWindowMode, bRestore);
        }
        g_pfnShowWindow(g_pSwapChainWindow, 9);
    }
    else
    {
        ShaderDevice_EnqueueWindowMode(&ShaderDevice_ApplyWindowMode, false);
    }
}

// @decomp va=0x140421960 symbol=Occlusion_CShader_vfunc_4 status=cleaned name=Occlusion::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Occlusion_CShader_vfunc_4(void* /*pThis*/, void* /*pA*/, void* /*pB*/, OcclusionPassData* pPass)
{
    u32 nBits = g_nShaderDynamicStateBits;
    u32 nCombo = (((((nBits >> 2) & 1u) * 8u + pPass->m_nSubPass) * 2u) + (nBits & 1u)) * 6u;
    ShaderAPI_SelectPassVS(nCombo);
    if (g_pActivePixelShader)
    {
        g_pActivePixelShader = nullptr;
        g_pShaderD3DContext->PSSetShader(nullptr, nullptr, 0u);
    }
    return pPass->m_nReturnVal;
}

// @decomp va=0x1403d7e40 symbol=CTexture_vfunc_10 status=cleaned name=CTexture::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE void* CTexture_vfunc_10(CTextureDesc* pTex, u32 nTag, u64* pOutSize)
{
    VtfResourceEntry* pCur = reinterpret_cast<VtfResourceEntry*>(pTex->m_pResources);
    VtfResourceEntry* pEnd = pCur + pTex->m_nResourceCount;
    for (; pCur < pEnd; ++pCur)
    {
        u32 nRaw = pCur->m_nTagAndFlags;
        if ((nRaw & 0xFFFFFFu) == nTag)
        {
            if (!(nRaw & 0x02000000u))
            {
                if (pOutSize)
                {
                    *pOutSize = pCur->m_nDataSize;
                }
                return pCur->m_pData;
            }
            if (pOutSize)
            {
                *pOutSize = 4ull;
            }
            return &pCur->m_nDataSize;
        }
    }
    return nullptr;
}

// @decomp va=0x1403d4390 symbol=CMatRenderContext_vfunc_71 status=cleaned name=CMatRenderContext::vfunc_71 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_71(void* /*pThis*/, bool bUsePrimary)
{
    if (bUsePrimary)
    {
        u32 nIdx = static_cast<u32>(static_cast<s32>(g_nPrimaryRTHandle) - static_cast<s32>(g_nTexSlotBaseHandle));
        TextureSlotBlockEntry* pBlock = g_ppTexSlotBlocks[nIdx >> 7];
        g_pCurrentRTV = pBlock[nIdx & 0x7Fu].m_pRenderTargetView;
        g_nCurrentRTVFormat = g_nPrimaryRTVFormat;
    }
    else
    {
        g_pCurrentRTV = g_pDefaultRTV;
        g_nCurrentRTVFormat = g_nDefaultRTVFormat;
    }
}

// @decomp va=0x140413260 symbol=ShaderAPI_BindTextureHandleSRV status=cleaned name=sub_140413260 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_BindTextureHandleSRV(u32 nSlot, s16 hTex)
{
    u64 nRel = static_cast<u32>(static_cast<s32>(hTex) - static_cast<s32>(g_nTexSlotBaseHandle));
    u32 idx = nRel & 0x7F;
    u64 nPage = nRel >> 7;
    u64 offset = idx * sizeof(TextureSlotBlockEntry);
    auto* page = static_cast<TextureSlotBlockEntry* volatile&>(g_ppTexSlotBlocks[nPage]);
    void** resource = reinterpret_cast<void**>(reinterpret_cast<u8*>(&page->m_pSRVOrNested) + offset);
    if (*reinterpret_cast<u16*>(reinterpret_cast<u8*>(&page->m_bIsIndirect) + offset))
        resource = static_cast<void**>(*resource);
    void* pSRV = *resource;
    g_pShaderD3DContext->PSSetShaderResources(nSlot, 1u, &pSRV);
}

// @decomp va=0x14041a530 symbol=ShaderState_RebuildDynamicSlots status=cleaned name=sub_14041a530 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderState_RebuildDynamicSlots()
{
    for (u32 i = 0; i < g_nDynamicShaderStateCount; ++i)
    {
        if (g_ShaderDynamicStateTable.m_pSlots[i])
        {
            g_ShaderDynamicStateTable.m_pSlots[i]->Release();
            g_ShaderDynamicStateTable.m_pSlots[i] = ShaderState_CreateDynamicSlot(g_ShaderDynamicStateTable.m_nSlotKeys[i]);
        }
    }
}

// @decomp va=0x1403f05d0 symbol=RenderQueryRing_FlushByOwner status=cleaned name=sub_1403f05d0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderQueryRing_FlushByOwner(void* pOwner)
{
    u32 nCur = g_nQueryRingHead;
    while (nCur != g_nQueryRingTail)
    {
        if (g_QueryRingEntries[nCur & 0x1FFFu].m_pOwner == pOwner)
        {
            RenderQueryRing_FlushEntry(nCur);
        }
        ++nCur;
    }
}

// @decomp va=0x1403d3dc0 symbol=CMatRenderContext_vfunc_26 status=cleaned name=CMatRenderContext::vfunc_26 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_26(CMatRenderContextClearStack* pThis, bool bColor, bool bDepth, bool bStencil)
{
    IRenderTargetCallbacks* pRT = pThis->m_pStack[pThis->m_nDepth - 1].m_pRT;
    if (pRT)
    {
        pRT->PreClear();
        pRT->PostClear();
    }
    ShaderAPI_ClearBuffers(bColor, bDepth, bStencil);
}

// @decomp va=0x1403fdc70 symbol=ShaderAPI_FlushComputeUAVs status=cleaned name=sub_1403fdc70 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_FlushComputeUAVs()
{
    u32 nCount = g_nPendingUAVCount;
    if (g_nPrevUAVCount > nCount)
    {
        nCount = g_nPrevUAVCount;
    }
    if (nCount != 0)
    {
        g_pShaderD3DContextUAV->CSSetUnorderedAccessViews(0u, nCount, g_pPendingUAVSlots, nullptr);
    }
    SP_MemSet(g_pPendingUAVSlots, 0, static_cast<u64>(g_nPendingUAVCount) * 8u);
    g_nPrevUAVCount = g_nPendingUAVCount;
    g_nPendingUAVCount = 0;
}
