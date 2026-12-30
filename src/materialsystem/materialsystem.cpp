#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// Material system, texture, and render context structures
// ============================================================================

struct ImageBorder
{
    u8 m_Pad0[0x20];
    s32 m_nBackgroundType;
};

struct VGuiImage
{
    u8 m_Pad0[0x14];
    s32 m_nTall;
};

struct CTexture
{
    u8 m_Pad0[0x14];
    u32 m_nFlags;
    u32 m_nInternalFlags;
    volatile long m_nRefCount;      // +0x1C
    volatile long m_nTagMask;       // +0x20
    u8 m_Pad1[0x14];
    u16 m_nHandleCount;             // +0x38
    u8 m_Pad2[0xE];
    u16* m_pTextureHandles;         // +0x48
};

struct IGlobalRenderInterface
{
    virtual void Slot00() = 0; // +0x00
    virtual void Slot01() = 0; // +0x08
    virtual void Slot02() = 0; // +0x10
    virtual void Slot03() = 0; // +0x18
    virtual void Slot04() = 0; // +0x20
    virtual void Slot05() = 0; // +0x28
    virtual void Slot06() = 0; // +0x30
    virtual void Slot07() = 0; // +0x38
    virtual void Slot08() = 0; // +0x40
    virtual void Slot09() = 0; // +0x48
    virtual void Slot0A() = 0; // +0x50
    virtual void Slot0B() = 0; // +0x58
    virtual void Slot0C() = 0; // +0x60
    virtual void Slot0D() = 0; // +0x68
    virtual void Slot0E() = 0; // +0x70
    virtual void Slot0F() = 0; // +0x78
    virtual void Slot10() = 0; // +0x80
    virtual void Slot11() = 0; // +0x88
    virtual void Slot12() = 0; // +0x90
    virtual void Slot13() = 0; // +0x98
    virtual void Slot14() = 0; // +0xA0
    virtual void Slot15() = 0; // +0xA8
    virtual void Slot16() = 0; // +0xB0
    virtual void Slot17() = 0; // +0xB8
    virtual void Slot18() = 0; // +0xC0
    virtual void Slot19() = 0; // +0xC8
    virtual void Slot1A() = 0; // +0xD0
    virtual void Slot1B() = 0; // +0xD8
    virtual void Slot1C() = 0; // +0xE0
};

struct CMatRenderContextBase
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
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot3A() = 0;
    virtual void Slot3B() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot3D() = 0;
    virtual void Slot3E() = 0;
    virtual void Slot3F() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot4A() = 0;
    virtual void Slot4B() = 0;
    virtual void Slot4C() = 0;
    virtual void Slot4D() = 0;
    virtual void Slot4E() = 0;
    virtual void Slot4F() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot5A() = 0;
    virtual void Slot5B() = 0;
    virtual void Slot5C() = 0;
    virtual void Slot5D() = 0;
    virtual void Slot5E() = 0;
    virtual void Slot5F() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot6A() = 0;
    virtual void Slot6B() = 0;
    virtual void Slot6C() = 0;
    virtual void Slot6D() = 0;
    virtual void Slot6E() = 0;
    virtual void Slot6F() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot7A() = 0;
    virtual void Slot7B() = 0;
    virtual void Slot7C() = 0;
    virtual void Slot7D() = 0;
    virtual void Slot7E() = 0;
    virtual void Slot7F() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot8A() = 0;
    virtual void Slot8B() = 0;
    virtual void Slot8C() = 0;
    virtual void Slot8D() = 0;
    virtual void Slot8E() = 0;
    virtual void Slot8F() = 0;
    virtual void Slot90() = 0;
    virtual void Slot91() = 0;
    virtual void Slot92() = 0;
    virtual void Slot93() = 0;
    virtual void Slot94() = 0;
    virtual void Slot95() = 0;
    virtual void Slot96() = 0;
    virtual void Slot97() = 0;
    virtual void Slot98() = 0;
    virtual void Slot99() = 0;
    virtual void Slot9A() = 0;
    virtual void Slot9B() = 0;
    virtual void Slot9C() = 0;
    virtual void Slot9D() = 0;
    virtual void Slot9E() = 0;
    virtual void Slot9F() = 0;
    virtual void SlotA0() = 0;
    virtual void SlotA1() = 0;
    virtual void SlotA2() = 0;
    virtual void SlotA3() = 0;
    virtual void SlotA4() = 0;
    virtual void SlotA5() = 0;
    virtual void SlotA6() = 0;
    virtual void SlotA7() = 0;
    virtual void SlotA8() = 0;
    virtual void SlotA9() = 0;
    virtual void SlotAA() = 0;
    virtual void SlotAB() = 0;
    virtual void SlotAC() = 0;
    virtual void SlotAD() = 0;
    virtual void SlotAE() = 0;
    virtual void SlotAF() = 0;
    virtual void SlotB0() = 0;
    virtual void SlotB1() = 0;
    virtual void SlotB2() = 0;
    virtual void SlotB3() = 0;
    virtual void SlotB4() = 0;
    virtual void SlotB5() = 0;
    virtual void SlotB6() = 0;
    virtual void SlotB7() = 0;
    virtual void SlotB8() = 0;
    virtual void SlotB9() = 0;
    virtual void SlotBA() = 0;
    virtual void SlotBB() = 0;
    virtual void SlotBC() = 0;
    virtual void SlotBD() = 0;
    virtual void SlotBE() = 0;
    virtual void SlotBF() = 0;
    virtual void SlotC0() = 0;
    virtual void SlotC1() = 0;
    virtual void SlotC2() = 0;
    virtual void SlotC3() = 0;
    virtual void SlotC4() = 0;
    virtual void SlotC5() = 0;
    virtual void SlotC6() = 0;
    virtual void SlotC7() = 0;
    virtual void SlotC8() = 0;
    virtual void SlotC9() = 0;
    virtual void SlotCA() = 0;
    virtual void SlotCB() = 0;
    virtual void OnRelease() = 0;       // +0x660 (slot 204)
    virtual void OnQueuedRelease() = 0; // +0x668 (slot 205)

    u8 m_Pad0[0x10];
    void* m_pCurrentMaterial;           // +0x18
    u8 m_Pad1[0x50];
    s32 m_nRefCount;                    // +0x70
    u8 m_Pad2[0x84];
    u8 m_nStateFlags;                   // +0xF8
    u8 m_Pad3[0x1F];
    s32 m_nLockCount;                   // +0x118
};

struct StudioModelStreamingData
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
    virtual bool IsLoaded() = 0; // +0x160 (slot 44)

    u8 m_Pad0[0x60];
    void* m_pStreamHandle;       // +0x68
    u16 m_nTextureCount;         // +0x70
    u8 m_Pad1[0xA6];
    u32 m_nLastCreditFrame;      // +0x118
};

struct RenderDeviceState
{
    u8 m_Pad0[0xD3C48];
    u16 m_nDirtyMask;            // +0xD3C48
    u8 m_Pad1[0x6];
    u8 m_nCullMode;              // +0xD3C50
};

struct RenderLightingState
{
    u32 m_nMode;
    u8 m_bEnabled;
    u8 m_Pad0[3];
    u8 m_Data[1];
};

struct MatSysCallbackSet
{
    void* m_pCallback0;
    void* m_pCallback1;
    void* m_pCallback2;
};

struct CMatSysLockHolder
{
    u8 m_Pad0[0x20];
    s32 m_nValue;
};

struct CMaterialSystemLayout
{
    u8 m_Pad0[0x998];
    u8 m_CallbackList[0x10];
};

extern "C"
{
    extern s32 g_nScreenWidth_14D3F7F50;
    extern s32 g_nScreenHeight_14D3F7F54;
    extern s32 g_bMatRenderFlag;
    extern s32 g_nPresentCounter;
    extern u32 g_nRenderStateFlags_141989D64;
    extern f32 g_flDepthBias;
    extern u32 g_nDepthWriteFlag;
    extern u32 g_nViewportSlots[];
    extern s32 g_nQueuedContextRefs;
    extern u64 g_qThreadSyncState;
    extern u32 g_nRenderQueueHead;
    extern u32 g_nRenderQueueTail;
    extern u32 g_nMatSysFlags;
    extern s32 g_nMatSysParam;
    extern u32 g_nStreamCreditFrame;
    extern u64 g_qQueuedRenderIndex;
    extern f64 g_flQueuedRenderValues[512];
    extern u32 g_nRenderStateBit0;
    extern s32 g_nCachedToggleState;
    extern u8 g_nMatSysCallbackCount0;
    extern u8 g_nMatSysCallbackCount1;
    extern void* g_pMatSysCallbacks0[256];
    extern void* g_pMatSysCallbacks1[256];
    extern u32 g_nRenderStackTop;
    extern s32 g_nRenderStackValues[64];
    extern u32 g_nRingWriteIndex;
    extern void* g_pRingEntries[2];
    extern u8 g_bTextureBindEnabled;
    extern RenderDeviceState* g_pRenderDeviceState;
    extern u32 g_nLightingMode;
    extern u8 g_bLightingEnabled;
    extern u8 g_LightingStorage[];
    extern u8 g_MatRenderContextMutex[];

    extern u8 g_GlobalMatSysInterface[];
    extern u8 g_GlobalShaderInterface[];
    extern u8 g_GlobalRenderContextSubInterface[];

    extern void MatSys_Callback0();
    extern void MatSys_Callback1();
    extern void MatSys_Callback2();
    extern void MatSys_ForwardPair(void* pA, void* pB);
    extern void MatSys_RegisterCallback(void* pList, void** ppCallback);
    extern void SpinPresent();
    extern void CMatRenderContext_CheckUnlock(CMatRenderContextBase* pCtx);
    extern void DrawInstancesUsingMeshes_Internal(s32 nCount, void* pMeshes, s32 nFlags, void* pData, s32 nExtra);
    extern void CMatRenderContextBase_SetRenderTargetEx(CMatRenderContextBase* pCtx, s32 nSlot, void* pTexture, s32 nParam3, s32 nParam4);
    extern void CMatRenderContextBase_SetRenderTargetExAlt(CMatRenderContextBase* pCtx, s32 nSlot, void* pTexture, s32 nParam3, s32 nParam4);
    extern void CMatRenderContextBase_ResetRenderTarget(CMatRenderContextBase* pCtx);
    extern void CMatRenderContext_UpdateViewport(CMatRenderContextBase* pCtx);
    extern void CMatRenderContext_Forward4_U32(void* pA, void* pB, void* pC, u32 nD);
    extern void CMatRenderContext_Forward4_Ptr(void* pA, s32 nB, void* pC, void* pD);
    extern void CMatRenderContext_Forward4_Bool(void* pA, void* pB, s32 nC, bool bD);
    extern void CMatRenderContext_Forward4_BoolAlt(void* pA, void* pB, s32 nC, bool bD);
    extern void CMatRenderContext_Forward4_U16Bool(void* pA, void* pB, u16 nC, bool bD);
    extern void CMatRenderContext_AcquireMutex(void* pMutex, CMatSysLockHolder* pHolder);
    extern void CMatRenderContext_ApplyLighting(void* pDst, const void* pSrc);
    extern void ShaderAPI_UnbindTextureHandle(u16 nHandle);
    extern void ShaderAPI_BindTextureStage(s32 nStage, u16 nHandle);
    extern void StreamDB_CreditModelTextures(
        void* pStreamHandle,
        u16 nCount,
        void* pArg2,
        void* pArg3,
        s32 nArg4,
        void* pArg5,
        f32 flArg6,
        f32 flArg7,
        s32 nArg8);
}

// ============================================================================
// VGUI / image accessors in materialsystem
// ============================================================================

// @decomp va=0x1403d2220 symbol=ImageBorder_GetBackgroundType status=cleaned name=ImageBorder::GetBackgroundType subsys=rendering
extern "C" DECOMP_NOINLINE s32 ImageBorder_GetBackgroundType(const ImageBorder* pThis)
{
    return pThis->m_nBackgroundType;
}

// @decomp va=0x1403d5590 symbol=VGuiImage_GetTall status=cleaned name=vgui::Image::GetTall subsys=rendering
extern "C" DECOMP_NOINLINE s32 VGuiImage_GetTall(const VGuiImage* pThis)
{
    return pThis->m_nTall;
}

// @decomp va=0x1403c60b0 symbol=BlankImage_GetContentSize status=cleaned name=BlankImage::GetContentSize subsys=rendering
extern "C" DECOMP_NOINLINE void BlankImage_GetContentSize(void* /*pThis*/, s32* pWide, s32* pTall)
{
    *pWide = 0;
    *pTall = 0;
}

// ============================================================================
// CMaterialSystem methods
// ============================================================================

// @decomp va=0x1403ba090 symbol=CMaterialSystem_GetScreenSize status=cleaned name=CMaterialSystem::GetScreenSize subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_GetScreenSize(void* /*pThis*/, s32* pWidth, s32* pHeight)
{
    *pWidth = g_nScreenWidth_14D3F7F50;
    *pHeight = g_nScreenHeight_14D3F7F54;
}

// @decomp va=0x1403c00b0 symbol=CMaterialSystem_vfunc_130 status=cleaned name=CMaterialSystem::vfunc_130 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_130(void* /*pThis*/, void* pA, void* pB)
{
    MatSys_ForwardPair(pA, pB);
}

// @decomp va=0x1403c2510 symbol=CMaterialSystem_IsRenderThreadBusy status=cleaned name=CMaterialSystem::vfunc_133 subsys=rendering
extern "C" DECOMP_NOINLINE bool CMaterialSystem_IsRenderThreadBusy(void* /*pThis*/)
{
    u64 qState = g_qThreadSyncState;
    return static_cast<u32>(qState >> 32) != static_cast<u32>(qState);
}

// @decomp va=0x1403df070 symbol=RenderQueue_IsSynced status=cleaned name=RenderQueue_IsSynced subsys=rendering
extern "C" DECOMP_NOINLINE bool RenderQueue_IsSynced()
{
    u64 qState = g_qThreadSyncState;
    return static_cast<u32>(qState >> 32) == static_cast<u32>(qState);
}

// @decomp va=0x1403dee00 symbol=RenderQueue_IsEmpty status=cleaned name=RenderQueue_IsEmpty subsys=rendering
extern "C" DECOMP_NOINLINE bool RenderQueue_IsEmpty()
{
    return g_nRenderQueueTail == g_nRenderQueueHead;
}

// @decomp va=0x1403c7270 symbol=CMaterialSystem_SetPendingFlags status=cleaned name=CMaterialSystem::vfunc_149 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_SetPendingFlags(void* /*pThis*/, s32 nParam, u32 nFlags)
{
    g_nMatSysFlags |= nFlags;
    g_nMatSysParam = nParam;
}

// @decomp va=0x1403c2e50 symbol=CMaterialSystem_vfunc_86 status=cleaned name=CMaterialSystem::vfunc_86 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_86(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalMatSysInterface)->Slot0C();
}

// @decomp va=0x1403c2e70 symbol=CMaterialSystem_vfunc_87 status=cleaned name=CMaterialSystem::vfunc_87 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_87(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalMatSysInterface)->Slot0D();
}

// @decomp va=0x1403c2e90 symbol=CMaterialSystem_vfunc_88 status=cleaned name=CMaterialSystem::vfunc_88 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_88(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalMatSysInterface)->Slot06();
}

// @decomp va=0x1403c9780 symbol=CMaterialSystem_vfunc_60 status=cleaned name=CMaterialSystem::vfunc_60 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_60(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalShaderInterface)->Slot1C();
}

// @decomp va=0x1403c9980 symbol=CMaterialSystem_AddCallback0 status=cleaned name=CMaterialSystem::vfunc_40 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_AddCallback0(void* /*pThis*/, void* pCallback)
{
    u8 nIdx = g_nMatSysCallbackCount0;
    g_pMatSysCallbacks0[nIdx] = pCallback;
    g_nMatSysCallbackCount0 = static_cast<u8>(nIdx + 1);
}

// @decomp va=0x1403c99f0 symbol=CMaterialSystem_AddCallback1 status=cleaned name=CMaterialSystem::vfunc_42 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_AddCallback1(void* /*pThis*/, void* pCallback)
{
    u8 nIdx = g_nMatSysCallbackCount1;
    g_pMatSysCallbacks1[nIdx] = pCallback;
    g_nMatSysCallbackCount1 = static_cast<u8>(nIdx + 1);
}

// @decomp va=0x1403c9a60 symbol=CMaterialSystem_RegisterCallback status=cleaned name=CMaterialSystem::vfunc_44 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_RegisterCallback(CMaterialSystemLayout* pThis, void* pCallback)
{
    MatSys_RegisterCallback(pThis->m_CallbackList, &pCallback);
}

// @decomp va=0x1403c6550 symbol=CMaterialSystem_GetCallbacks status=cleaned name=CMaterialSystem::vfunc_164 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_GetCallbacks(void* /*pThis*/, MatSysCallbackSet* pOut)
{
    pOut->m_pCallback0 = reinterpret_cast<void*>(&MatSys_Callback0);
    pOut->m_pCallback1 = reinterpret_cast<void*>(&MatSys_Callback1);
    pOut->m_pCallback2 = reinterpret_cast<void*>(&MatSys_Callback2);
}

// @decomp va=0x1403ca0e0 symbol=CMaterialSystem_CreditModelTextures status=cleaned name=CMaterialSystem::CreditModelTextures subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_CreditModelTextures(
    void* /*pThis*/,
    StudioModelStreamingData* pModel,
    void* pArg2,
    void* pArg3,
    s32 nArg4,
    void* pArg5,
    f32 flArg6,
    f32 flArg7,
    s32 nArg8)
{
    if (pModel->IsLoaded())
    {
        pModel->m_nLastCreditFrame = g_nStreamCreditFrame;
        StreamDB_CreditModelTextures(
            pModel->m_pStreamHandle,
            pModel->m_nTextureCount,
            pArg2,
            pArg3,
            nArg4,
            pArg5,
            flArg6,
            flArg7,
            nArg8);
    }
}

// ============================================================================
// CTexture flag & handle operations
// ============================================================================

// @decomp va=0x1403d78c0 symbol=CTexture_vfunc_7 status=cleaned name=CTexture::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE bool CTexture_vfunc_7(const CTexture* pTex)
{
    return (pTex->m_nFlags & 0x3000u) != 0;
}

// @decomp va=0x1403d7910 symbol=CTexture_vfunc_24 status=cleaned name=CTexture::vfunc_24 subsys=rendering
extern "C" DECOMP_NOINLINE bool CTexture_vfunc_24(const CTexture* pTex)
{
    return (pTex->m_nFlags & 0x618000u) != 0;
}

// @decomp va=0x1403d7930 symbol=CTexture_vfunc_8 status=cleaned name=CTexture::vfunc_8 subsys=rendering
extern "C" DECOMP_NOINLINE bool CTexture_vfunc_8(const CTexture* pTex)
{
    return ((pTex->m_nFlags >> 8) & 1u) == 0;
}

// @decomp va=0x1403d5520 symbol=CTexture_vfunc_12 status=cleaned name=CTexture::vfunc_12 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_12(CTexture* pTex)
{
    u32 nFlags = pTex->m_nInternalFlags;
    if (nFlags & 0x400u)
    {
        pTex->m_nInternalFlags = nFlags | 0x800u;
    }
}

// @decomp va=0x1403d78f0 symbol=CTexture_vfunc_25 status=cleaned name=CTexture::vfunc_25 subsys=rendering
extern "C" DECOMP_NOINLINE bool CTexture_vfunc_25(const CTexture* pTex)
{
    return (pTex->m_nFlags & 0x8800000u) == 0x8800000u;
}

// @decomp va=0x1403daad0 symbol=CTexture_UnbindFirstHandle status=cleaned name=CTexture::vfunc_41 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_UnbindFirstHandle(CTexture* pTex)
{
    u16* pHandles = pTex->m_pTextureHandles;
    if (pHandles && pTex->m_nHandleCount >= 1)
    {
        ShaderAPI_UnbindTextureHandle(pHandles[0]);
    }
}

// ============================================================================
// CMatRenderContext methods
// ============================================================================

// @decomp va=0x1403d2060 symbol=CMatRenderContext_DrawInstancesUsingMeshes status=cleaned name=CMatRenderContext::DrawInstancesUsingMeshes subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_DrawInstancesUsingMeshes(
    void* /*pThis*/,
    s32 nCount,
    void* pMeshes,
    s32 nFlags,
    void* pData,
    s32 nExtra)
{
    DrawInstancesUsingMeshes_Internal(nCount, pMeshes, nFlags, pData, nExtra);
}

// @decomp va=0x1403d3770 symbol=CMatRenderContext_SetRenderTargetAndViewport_Ex status=cleaned name=CMatRenderContext::SetRenderTargetAndViewport subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetRenderTargetAndViewport_Ex(
    CMatRenderContextBase* pCtx,
    s32 nSlot,
    void* pTexture,
    s32 nParam3,
    s32 nParam4)
{
    CMatRenderContextBase_SetRenderTargetEx(pCtx, nSlot, pTexture, nParam3, nParam4);
    CMatRenderContext_UpdateViewport(pCtx);
}

// @decomp va=0x1403d37a0 symbol=CMatRenderContext_SetRenderTargetAndViewport_Alt status=cleaned name=CMatRenderContext::SetRenderTargetAndViewport subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetRenderTargetAndViewport_Alt(
    CMatRenderContextBase* pCtx,
    s32 nSlot,
    void* pTexture,
    s32 nParam3,
    s32 nParam4)
{
    CMatRenderContextBase_SetRenderTargetExAlt(pCtx, nSlot, pTexture, nParam3, nParam4);
    CMatRenderContext_UpdateViewport(pCtx);
}

// @decomp va=0x1403d3750 symbol=CMatRenderContext_ResetRenderTargetAndViewport status=cleaned name=CMatRenderContext::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_ResetRenderTargetAndViewport(CMatRenderContextBase* pCtx)
{
    CMatRenderContextBase_ResetRenderTarget(pCtx);
    CMatRenderContext_UpdateViewport(pCtx);
}

// @decomp va=0x1403d1a40 symbol=CMatRenderContext_vfunc_129 status=cleaned name=CMatRenderContext::vfunc_129 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_129(void* /*pThis*/, bool bEnable)
{
    g_bMatRenderFlag = bEnable;
}

// @decomp va=0x1403d27b0 symbol=CMatRenderContextBase_BindMaterial status=cleaned name=CMatRenderContextBase::vfunc_19 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContextBase_BindMaterial(CMatRenderContextBase* pCtx, void* pMaterial)
{
    if (pCtx->m_pCurrentMaterial != pMaterial)
    {
        pCtx->m_pCurrentMaterial = pMaterial;
    }
}

// @decomp va=0x1403d2e60 symbol=CMatRenderContext_Present status=cleaned name=CMatRenderContext::vfunc_190 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_Present(void* /*pThis*/)
{
    ++g_nPresentCounter;
    SpinPresent();
}

// @decomp va=0x1403d2fe0 symbol=CMatRenderContext_EndLock status=cleaned name=CMatRenderContext::vfunc_151 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_EndLock(CMatRenderContextBase* pCtx)
{
    --pCtx->m_nLockCount;
    CMatRenderContext_CheckUnlock(pCtx);
}

// @decomp va=0x1403d2b80 symbol=CMatQueuedRenderContext_ReleaseRef status=cleaned name=CMatQueuedRenderContext::vfunc_202 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_ReleaseRef(CMatRenderContextBase* pCtx)
{
    if (--g_nQueuedContextRefs == 0)
    {
        pCtx->OnQueuedRelease();
    }
}

// @decomp va=0x1403d1880 symbol=CMatRenderContext_SetDepthBias status=cleaned name=CMatRenderContext::vfunc_25 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetDepthBias(void* /*pThis*/, f32 flDepthBias)
{
    g_nRenderStateFlags_141989D64 |= 4u;
    g_flDepthBias = flDepthBias;
}

// @decomp va=0x1403d44e0 symbol=CMatRenderContext_SetDepthWriteDisable status=cleaned name=CMatRenderContext::vfunc_75 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetDepthWriteDisable(void* /*pThis*/, bool bEnable)
{
    g_nDepthWriteFlag = (static_cast<u32>(bEnable) ^ 1u) << 26;
}

// @decomp va=0x1403d4c20 symbol=CMatRenderContext_SetStateFlagBit1 status=cleaned name=CMatRenderContext::vfunc_178 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetStateFlagBit1(CMatRenderContextBase* pCtx, u8 nVal)
{
    pCtx->m_nStateFlags = static_cast<u8>((pCtx->m_nStateFlags & 0xFDu) | static_cast<u8>(nVal + nVal));
}

// @decomp va=0x1403d2200 symbol=CMatRenderContext_SetStateFlagBit2 status=cleaned name=CMatRenderContext::vfunc_123 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetStateFlagBit2(CMatRenderContextBase* pCtx, u8 nVal)
{
    pCtx->m_nStateFlags = static_cast<u8>((pCtx->m_nStateFlags & 0xFBu) | static_cast<u8>(nVal << 2));
}

// @decomp va=0x1403d3da0 symbol=CMatRenderContext_ClearViewportSlot status=cleaned name=CMatRenderContext::vfunc_147 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_ClearViewportSlot(void* /*pThis*/, u32 nSlot)
{
    g_nViewportSlots[nSlot] = 0;
}

// @decomp va=0x1403cf2d0 symbol=CMatQueuedRenderContext_StoreTimestamp status=cleaned name=CMatQueuedRenderContext::vfunc_139 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_StoreTimestamp(void* /*pThis*/, f64 flTime)
{
    g_flQueuedRenderValues[g_qQueuedRenderIndex & 0x1FFu] = flTime;
}

// @decomp va=0x1403d0860 symbol=CMatRenderContext_vfunc_90 status=cleaned name=CMatRenderContext::vfunc_90 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_90(void* /*pThis*/, void* pA, void* pB, void* pC, u32 nD)
{
    CMatRenderContext_Forward4_U32(pA, pB, pC, nD);
}

// @decomp va=0x1403d18c0 symbol=CMatRenderContext_SetRenderStateBit0 status=cleaned name=CMatRenderContext::vfunc_76 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetRenderStateBit0(void* /*pThis*/, s32 nEnable)
{
    g_nRenderStateBit0 = (g_nRenderStateBit0 & ~1u) | (nEnable != 0 ? 1u : 0u);
}

// @decomp va=0x1403d1dd0 symbol=CMatRenderContext_vfunc_119 status=cleaned name=CMatRenderContext::vfunc_119 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_119(void* /*pThis*/, void* pA, s32 nB, void* pC, void* pD)
{
    CMatRenderContext_Forward4_Ptr(pA, nB, pC, pD);
}

// @decomp va=0x1403d48a0 symbol=CMatRenderContext_SetCachedToggleState status=cleaned name=CMatRenderContext::vfunc_128 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetCachedToggleState(void* /*pThis*/, bool bEnable)
{
    s32 nVal = bEnable;
    if (g_nCachedToggleState != nVal)
    {
        g_nRenderStateFlags_141989D64 |= 4u;
        g_nCachedToggleState = nVal;
    }
}

// @decomp va=0x1403d0ad0 symbol=CMatRenderContext_vfunc_97 status=cleaned name=CMatRenderContext::vfunc_97 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_97(void* /*pThis*/, void* pA, void* pB, s32 nC, bool bD)
{
    CMatRenderContext_Forward4_Bool(pA, pB, nC, bD);
}

// @decomp va=0x1403d0bd0 symbol=CMatRenderContext_vfunc_101 status=cleaned name=CMatRenderContext::vfunc_101 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_101(void* /*pThis*/, void* pA, void* pB, s32 nC, bool bD)
{
    CMatRenderContext_Forward4_BoolAlt(pA, pB, nC, bD);
}

// @decomp va=0x1403d18e0 symbol=CMatRenderContext_vfunc_141 status=cleaned name=CMatRenderContext::vfunc_141 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_141(void* /*pThis*/, void* pA, void* pB, u16 nC, bool bD)
{
    CMatRenderContext_Forward4_U16Bool(pA, pB, nC, bD);
}

// @decomp va=0x1403d0670 symbol=CMatRenderContext_PushRenderValue status=cleaned name=CMatRenderContext::vfunc_81 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_PushRenderValue(void* /*pThis*/, s32 nValue)
{
    u32 nIdx = ++g_nRenderStackTop;
    g_nRenderStackValues[nIdx] = nValue;
}

// @decomp va=0x1403d4b40 symbol=CMatRenderContext_AcquireAndRead status=cleaned name=CMatRenderContext::vfunc_118 subsys=rendering
extern "C" DECOMP_NOINLINE s32 CMatRenderContext_AcquireAndRead(void* /*pThis*/, CMatSysLockHolder* pHolder)
{
    CMatRenderContext_AcquireMutex(g_MatRenderContextMutex, pHolder);
    return pHolder->m_nValue;
}

// @decomp va=0x1403d4810 symbol=CMatRenderContext_SetLightingState status=cleaned name=CMatRenderContext::vfunc_125 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetLightingState(void* /*pThis*/, const RenderLightingState* pState)
{
    g_nLightingMode = pState->m_nMode;
    g_bLightingEnabled = pState->m_bEnabled;
    CMatRenderContext_ApplyLighting(g_LightingStorage, pState->m_Data);
}

// @decomp va=0x1403d1ec0 symbol=CMatRenderContext_vfunc_167 status=cleaned name=CMatRenderContext::vfunc_167 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_167(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalRenderContextSubInterface)->Slot02();
}

// @decomp va=0x1403d1ee0 symbol=CMatRenderContext_vfunc_168 status=cleaned name=CMatRenderContext::vfunc_168 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_168(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalRenderContextSubInterface)->Slot03();
}

// @decomp va=0x1403d1f00 symbol=CMatRenderContext_vfunc_169 status=cleaned name=CMatRenderContext::vfunc_169 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_169(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalRenderContextSubInterface)->Slot0A();
}

// @decomp va=0x1403d1f60 symbol=CMatRenderContext_vfunc_172 status=cleaned name=CMatRenderContext::vfunc_172 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_172(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalRenderContextSubInterface)->Slot04();
}

// @decomp va=0x1403d1f80 symbol=CMatRenderContext_vfunc_173 status=cleaned name=CMatRenderContext::vfunc_173 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_173(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalRenderContextSubInterface)->Slot07();
}

// @decomp va=0x1403d1fc0 symbol=CMatRenderContext_vfunc_175 status=cleaned name=CMatRenderContext::vfunc_175 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_175(void* /*pThis*/)
{
    reinterpret_cast<IGlobalRenderInterface*>(g_GlobalRenderContextSubInterface)->Slot09();
}
