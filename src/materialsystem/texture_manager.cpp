#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// Texture pools, render target stacks, and material system utility structures
// ============================================================================

struct IReleaseTarget
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Release() = 0;      // +0x10 (slot 2)
};

struct CpuFeaturesDesc
{
    u32 m_nReserved;
    u8 m_nFeatureBits;               // +0x04
};

struct LinkedListNode
{
    u8 m_Pad0[0x10];
    LinkedListNode* m_pNext;         // +0x10
    LinkedListNode* m_pHead;         // +0x18
};

struct AsyncSlotEntry
{
    u8 m_Data[0x40];
};

struct MatContextStackEntry
{
    u8 m_Pad0[0x88];
    u16 m_hTexture;                  // +0x88 (-0x18 from next entry)
    u8 m_Pad8A[0x16];
};

struct CMatRenderContextStack
{
    u8 m_Pad0[0x58];
    MatContextStackEntry* m_pStack;  // +0x58
    u8 m_Pad60[0x10];
    s32 m_nStackDepth;               // +0x70
};

struct TexturePoolEntry80
{
    u8 m_Pad0[0x70];
    void* m_pResource;               // +0x70
    u64 m_nPad78;
};

struct TexturePoolEntry210
{
    u8 m_Pad0[0x200];
    void* m_pResource;               // +0x200
    u8 m_Pad208[0x08];
};

struct TexturePoolManager
{
    u8 m_Pad0[0x20];
    TexturePoolEntry80* m_pPool80;   // +0x20
    TexturePoolEntry210* m_pPool210; // +0x28
    u8 m_Pad30[0x10];
    s32 m_nPool80Count;              // +0x40
    s32 m_nPool210Count;             // +0x44
};

struct MatSysCallbackTable
{
    void* m_pFn0;
    void* m_pFn1;
    void* m_pFn2;
    void* m_pFn3;
    void* m_pFn4;
    void* m_pFn5;
    void* m_pFn6;
};

struct ITextureBindable2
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
    virtual u16 GetBindHandle(s32 nFrame) = 0; // +0x158 (slot 43)
};

struct CMatRenderContextRTState
{
    u8 m_Pad0[0x30];
    ITextureBindable2* m_pRenderTargets[4]; // +0x30
};

struct CMatRenderContextScissorState
{
    u8 m_Pad0[0x284];
    u8 m_bScissorStack[4];           // +0x284
    u32 m_nScissorTop;               // +0x288
};

struct DrawCallMeshDesc
{
    void* m_pVertexData;             // +0x00
    u32 m_nVertexCount;              // +0x08
    u32 m_nPad0C;                    // +0x0C
    u32 m_nIndexOffset;              // +0x10
    u32 m_nIndexCount;               // +0x14
};

extern "C"
{
    extern IReleaseTarget* g_pShaderStateSlots[0x20];
    extern bool g_bMathLibInitialized;
    extern u8 g_ListCriticalSection[];
    extern void (*g_pfnEnterCriticalSection)(void* pCS);
    extern void (*g_pfnLeaveCriticalSection)(void* pCS);
    extern AsyncSlotEntry g_FSAsyncSlots[];
    extern u16 g_nDefaultTextureBase;
    extern TexturePoolManager* g_pTexturePoolMgr;
    extern u32 g_nScissorRenderState;
    extern u32 g_nScissorDirtyFlag;
    extern u8 g_bScissorEnabledFlag;
    extern u32 g_nRenderDirtyMask;
    extern u32 g_nMatSystemFeatureBits;
    extern void* g_pActiveDrawDevice;

    extern void* MatSys_CallbackFn0();
    extern void* MatSys_CallbackFn1();
    extern void* MatSys_CallbackFn2();
    extern void* MatSys_CallbackFn3();
    extern void* MatSys_CallbackFn4();
    extern void* MatSys_CallbackFn5();
    extern void* MatSys_CallbackFn6();

    extern IReleaseTarget* ShaderState_RecreateSlot(u64 nSlot);
    extern void MatSys_CreateTextureEx(u32 a1, u32 a2, u32 a3, void* a4, void* a5, u32 a6, void* a7);
    extern CpuFeaturesDesc* GetCPUInformation();
    extern void MathLib_FatalError(const char* pMsg);
    extern void MathLib_BuildGammaTable(f32 flGamma, f32 flTexGamma);
    extern void MathLib_SeedRandom(u32 nSeed);
    extern LinkedListNode* List_LookupBucket(void* pKey);
    extern void FS_PreCheckAsync(u32 nSlot, void* pA, void* pB);
    extern s32 FS_CheckAsyncRequest(AsyncSlotEntry* pSlot, void* pA, void* pB);
    extern void TexPool_ReleaseResource(void* pRes);
    extern void TexPool_MemSet(void* pDst, s32 nVal, u64 nSize);
    extern void RenderState_ApplyScissor();
    extern const char* Token_ParseNext(const char* pCur);
    extern void ShaderAPI_BindRTTexture(u32 nSlot, u16 hTex);
    extern void CMatRenderContext_FlushState(CMatRenderContextStack* pThis);
    extern void Render_DispatchDrawCall(void* pDev, void* pVB, u32 nVerts, void* pUnusedR9, u32 nIdxOff, s32 nNeg1, u8 bFlag, void* pNull1, u32 nZero, u32 nIdxCount, u32 nPrimType, void* pArg, u32 nMode, u64 nNull2);
}

// ============================================================================
// Shader state, texture pool, render target, and draw dispatch implementations
// ============================================================================

// @decomp va=0x14041a5a0 symbol=ShaderState_RebuildAllSlots status=cleaned name=sub_14041a5a0 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderState_RebuildAllSlots()
{
    for (u64 i = 0; i < 0x20u; ++i)
    {
        if (g_pShaderStateSlots[i])
        {
            g_pShaderStateSlots[i]->Release();
            g_pShaderStateSlots[i] = ShaderState_RecreateSlot(i);
        }
    }
}

// @decomp va=0x1403c6660 symbol=CMaterialSystem_vfunc_173 status=cleaned name=CMaterialSystem::vfunc_173 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_173(void* /*pThis*/, u32 a1, u32 a2, u32 a3, void* a4, void* a5, u32 a6, void* a7)
{
    MatSys_CreateTextureEx(a1, a2, a3, a4, a5, a6, a7);
}

// @decomp va=0x14042fe00 symbol=MathLib_Init status=cleaned name=sub_14042fe00 subsys=rendering
extern "C" DECOMP_NOINLINE void MathLib_Init()
{
    CpuFeaturesDesc* pCpu = GetCPUInformation();
    if ((pCpu->m_nFeatureBits & 0x18u) != 0x18u)
    {
        MathLib_FatalError("SSE and SSE2 are required.");
    }
    g_bMathLibInitialized = true;
    MathLib_BuildGammaTable(2.2f, 2.2f);
    MathLib_SeedRandom(0x31415926u);
}

// @decomp va=0x14043d000 symbol=RenderList_PushFrontLocked status=cleaned name=sub_14043d000 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderList_PushFrontLocked(void* pKey, LinkedListNode* pNode)
{
    LinkedListNode* pBucket = List_LookupBucket(pKey);
    g_pfnEnterCriticalSection(g_ListCriticalSection);
    pNode->m_pNext = pBucket->m_pHead;
    pBucket->m_pHead = pNode;
    g_pfnLeaveCriticalSection(g_ListCriticalSection);
}

// @decomp va=0x140439820 symbol=FS_CheckAsyncSlot_140439820 status=cleaned name=sub_140439820 subsys=rendering
extern "C" DECOMP_NOINLINE s32 FS_CheckAsyncSlot_140439820(u32 nSlot, void* pA, void* pB)
{
    FS_PreCheckAsync(nSlot, pA, pB);
    return FS_CheckAsyncRequest(&g_FSAsyncSlots[static_cast<u8>(nSlot)], pA, pB);
}

// @decomp va=0x1403d2a10 symbol=CMatRenderContextBase_vfunc_11 status=cleaned name=CMatRenderContextBase::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContextBase_vfunc_11(CMatRenderContextStack* pThis, s32 nMode)
{
    MatContextStackEntry* pTop = &pThis->m_pStack[pThis->m_nStackDepth - 1];
    switch (nMode)
    {
    case 0:
        pTop->m_hTexture = 0;
        break;
    case 1:
        pTop->m_hTexture = static_cast<u16>(g_nDefaultTextureBase + 0x25u);
        break;
    case 2:
        pTop->m_hTexture = static_cast<u16>(g_nDefaultTextureBase + 0x26u);
        break;
    }
}

// @decomp va=0x1403d37d0 symbol=CMatRenderContext_vfunc_11 status=cleaned name=CMatRenderContext::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_11(CMatRenderContextStack* pThis, s32 nMode)
{
    MatContextStackEntry* pTop = &pThis->m_pStack[pThis->m_nStackDepth - 1];
    switch (nMode)
    {
    case 0:
        pTop->m_hTexture = 0;
        break;
    case 1:
        pTop->m_hTexture = static_cast<u16>(g_nDefaultTextureBase + 0x25u);
        break;
    case 2:
        pTop->m_hTexture = static_cast<u16>(g_nDefaultTextureBase + 0x26u);
        break;
    }
    CMatRenderContext_FlushState(pThis);
}

// @decomp va=0x1403f2e10 symbol=TexturePool_FreeEntry80 status=cleaned name=sub_1403f2e10 subsys=rendering
extern "C" DECOMP_NOINLINE void TexturePool_FreeEntry80(u16 nSlot)
{
    TexturePoolManager* pMgr = g_pTexturePoolMgr;
    TexturePoolEntry80* pEntry = &pMgr->m_pPool80[nSlot];
    TexPool_ReleaseResource(pEntry->m_pResource);
    pEntry->m_pResource = nullptr;
    TexPool_MemSet(pEntry, 0, sizeof(TexturePoolEntry80));
    --pMgr->m_nPool80Count;
}

// @decomp va=0x1403f33f0 symbol=TexturePool_FreeEntry210 status=cleaned name=sub_1403f33f0 subsys=rendering
extern "C" DECOMP_NOINLINE void TexturePool_FreeEntry210(u16 nSlot)
{
    TexturePoolManager* pMgr = g_pTexturePoolMgr;
    TexturePoolEntry210* pEntry = &pMgr->m_pPool210[nSlot];
    TexPool_ReleaseResource(pEntry->m_pResource);
    pEntry->m_pResource = nullptr;
    TexPool_MemSet(pEntry, 0, sizeof(TexturePoolEntry210));
    --pMgr->m_nPool210Count;
}

// @decomp va=0x1403c6500 symbol=CMaterialSystem_vfunc_163 status=cleaned name=CMaterialSystem::vfunc_163 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_163(void* /*pThis*/, MatSysCallbackTable* pOut)
{
    pOut->m_pFn0 = reinterpret_cast<void*>(&MatSys_CallbackFn0);
    pOut->m_pFn1 = reinterpret_cast<void*>(&MatSys_CallbackFn1);
    pOut->m_pFn2 = reinterpret_cast<void*>(&MatSys_CallbackFn2);
    pOut->m_pFn3 = reinterpret_cast<void*>(&MatSys_CallbackFn3);
    pOut->m_pFn4 = reinterpret_cast<void*>(&MatSys_CallbackFn4);
    pOut->m_pFn5 = reinterpret_cast<void*>(&MatSys_CallbackFn5);
    pOut->m_pFn6 = reinterpret_cast<void*>(&MatSys_CallbackFn6);
}

// @decomp va=0x1403d4340 symbol=CMatRenderContext_vfunc_70 status=cleaned name=CMatRenderContext::vfunc_70 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_70(CMatRenderContextScissorState* pThis)
{
    --pThis->m_nScissorTop;
    u8 bEnabled = pThis->m_bScissorStack[pThis->m_nScissorTop];
    g_nScissorRenderState = (g_nScissorRenderState & ~0x10u) | (bEnabled ? 0x10u : 0u);
    RenderState_ApplyScissor();
    g_bScissorEnabledFlag = (g_nScissorDirtyFlag != 0);
    g_nRenderDirtyMask |= 4u;
}

// @decomp va=0x140427430 symbol=Token_SkipWhitespaceAndParse status=cleaned name=sub_140427430 subsys=rendering
extern "C" DECOMP_NOINLINE bool Token_SkipWhitespaceAndParse(const char** ppCursor)
{
    const char* pSaved = *ppCursor;
    const char* pCur = pSaved;
    while (*pCur == ' ' || *pCur == '\t')
    {
        ++pCur;
        *ppCursor = pCur;
    }
    const char* pNext = Token_ParseNext(pCur);
    *ppCursor = pNext;
    if (pNext)
    {
        return true;
    }
    *ppCursor = pSaved;
    return false;
}

// @decomp va=0x1403d3560 symbol=CMatRenderContext_vfunc_50 status=cleaned name=CMatRenderContext::vfunc_50 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_50(CMatRenderContextRTState* pThis, ITextureBindable2* pTex, s32 nSlot)
{
    pThis->m_pRenderTargets[nSlot] = pTex;
    if (static_cast<u32>(nSlot) <= 1u)
    {
        u16 hTex = pTex ? pTex->GetBindHandle(0) : 0u;
        ShaderAPI_BindRTTexture(static_cast<u32>(nSlot + 8), hTex);
    }
}

// @decomp va=0x1403c7280 symbol=CMaterialSystem_vfunc_150 status=cleaned name=CMaterialSystem::vfunc_150 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_150(void* /*pThis*/, bool* pB0, bool* pB1, bool* pB2, bool* pB3, bool* pB4, bool* pB5)
{
    u32 nBits = g_nMatSystemFeatureBits;
    *pB0 = (nBits & 1u) != 0;
    *pB1 = ((nBits >> 1) & 1u) != 0;
    *pB2 = ((nBits >> 2) & 1u) != 0;
    *pB3 = ((nBits >> 3) & 1u) != 0;
    *pB4 = ((nBits >> 4) & 1u) != 0;
    *pB5 = ((nBits >> 5) & 1u) != 0;
}

// @decomp va=0x1403d0af0 symbol=CMatRenderContext_vfunc_98 status=cleaned name=CMatRenderContext::vfunc_98 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_98(void* /*pThis*/, DrawCallMeshDesc* pMesh, void* pArg, void* pPass)
{
    Render_DispatchDrawCall(g_pActiveDrawDevice, pMesh->m_pVertexData, pMesh->m_nVertexCount, pPass, pMesh->m_nIndexOffset, -1, 0, nullptr, 0u, pMesh->m_nIndexCount, 2u, pArg, 4u, 0ull);
}

// @decomp va=0x1403d0b50 symbol=CMatRenderContext_vfunc_99 status=cleaned name=CMatRenderContext::vfunc_99 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_99(void* /*pThis*/, DrawCallMeshDesc* pMesh, void* pArg, void* pPass)
{
    Render_DispatchDrawCall(g_pActiveDrawDevice, pMesh->m_pVertexData, pMesh->m_nVertexCount, pPass, pMesh->m_nIndexOffset, -1, 0, nullptr, 0u, pMesh->m_nIndexCount, 2u, pArg, 5u, 0ull);
}

// @decomp va=0x1403d0bf0 symbol=CMatRenderContext_vfunc_102 status=cleaned name=CMatRenderContext::vfunc_102 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_102(void* /*pThis*/, DrawCallMeshDesc* pMesh, void* pArg, void* pPass)
{
    Render_DispatchDrawCall(g_pActiveDrawDevice, pMesh->m_pVertexData, pMesh->m_nVertexCount, pPass, pMesh->m_nIndexOffset, -1, 0, nullptr, 0u, pMesh->m_nIndexCount, 2u, pArg, 2u, 0ull);
}
