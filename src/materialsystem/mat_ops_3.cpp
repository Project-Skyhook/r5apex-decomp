// @decomp-flags /fp:precise
// MaterialSystem render context, shader parameter, dynamic buffer, and texture routines (Unit 3).

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>

// ============================================================================
// Interfaces & data structures
// ============================================================================

struct IMatTexDimsM3
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0;
    virtual s32 GetHeight28() = 0; // +0x28
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual s32 GetWidth90() = 0;  // +0x90
    virtual void AddRef98() = 0;   // +0x98
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual u16 GetHandle158(s32 nFrame) = 0; // +0x158
};

struct IDXGISwapChainM3
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0;
    virtual s32 SetFullscreenState(s32 bFull, void* pTarget) = 0; // +0x50
};

struct StreamSlot64M3
{
    u8 m_Pad00[0x3F];
    u8 m_nState3F;               // +0x3F
};
static_assert(sizeof(StreamSlot64M3) == 0x40, "StreamSlot64M3 size");

static s32 s_ActiveStackSlots_M3[16];
static u32 s_DynBufCapacities_M3[4];
static u32 s_DynBufCurrentOffsets_M3[4];
static u8 s_DynBufOverflowFlagsA_M3[4];
static u8 s_DynBufOverflowFlagsB_M3[4];

extern "C"
{
    extern u32 g_nActiveStackDepth_M3;
    extern u8 g_bTexBindEnabled_M3;
    extern void* g_pErrorMaterial_M3;
    extern u32 g_DXGIFormatTable_M3[128];
    extern u8 g_StreamSlotCS_M3[40];
    extern StreamSlot64M3 g_StreamSlots_M3[256];
    extern void (*g_pfnEnterCS_M3)(void*);
    extern void (*g_pfnLeaveCS_M3)(void*);
    extern IDXGISwapChainM3* g_pDXGISwapChain_M3;
    extern void* g_pMainHwnd_M3;
    extern s32 (*g_pfnIsIconic_M3)(void*);
    extern s32 (*g_pfnShowWindow_M3)(void*, s32);
    extern void* g_pStdFacetVtableA_M3;
    extern void* g_pStdFacetVtableB_M3;
    extern u16 g_wBlendMaskA_M3;
    extern u16 g_wBlendMaskB_M3;

    extern void* DynBuf_AllocFallback_M3(u32 nCount, void* pDesc);
    extern void* DynBuf_GetData_M3(u32 nOffset, void* pDesc);
    extern void StdFacet_CtorInner_M3(void* pLocInfo, void* pInner);
    extern void Shader_BindTextureSlot_M3(u32 nSlot, u16 wTex);
    extern void Shader_BindMaterial_M3(void* pMat, u16 wSlot);
    extern s32 V_vsnprintf_M3(char* pDst, u64 nSize, const char* pFmt, va_list args);
}

// @decomp va=0x140401680 symbol=StdFacet_Ctor_M3 status=matched name=StdFacet_Ctor_M3 subsys=rendering
extern "C" DECOMP_NOINLINE void* StdFacet_Ctor_M3(u8* pThis, void* pArg)
{
    struct LocInfoWrap
    {
        void* pArg;
        u8 bFlag;
    };
    *(void**)pThis = &g_pStdFacetVtableA_M3;
    u64* pInner = (u64*)(pThis + 8);
    pInner[0] = 0;
    pInner[1] = 0;
    LocInfoWrap wrap;
    wrap.pArg = pArg;
    wrap.bFlag = 1;
    StdFacet_CtorInner_M3(&wrap, pInner);
    *(void**)pThis = &g_pStdFacetVtableB_M3;
    return pThis;
}

// @decomp va=0x1403d1df0 symbol=CMatRenderContext_GetActiveBufOffset_M3 status=matched name=CMatRenderContext::vfunc_152 subsys=rendering
extern "C" DECOMP_NOINLINE u32 CMatRenderContext_GetActiveBufOffset_M3()
{
    s32 nSlot = s_ActiveStackSlots_M3[g_nActiveStackDepth_M3];
    return s_DynBufCurrentOffsets_M3[nSlot];
}

// @decomp va=0x1403d0720 symbol=CMatRenderContext_GetActiveBufData_M3 status=matched name=CMatRenderContext::vfunc_87 subsys=rendering
extern "C" DECOMP_NOINLINE void* CMatRenderContext_GetActiveBufData_M3(void* pThis, void* pDesc)
{
    (void)pThis;
    s32 nSlot = s_ActiveStackSlots_M3[g_nActiveStackDepth_M3];
    u32 nOff = s_DynBufCurrentOffsets_M3[nSlot];
    if (!nOff)
        return nullptr;
    return DynBuf_GetData_M3(nOff, pDesc);
}

// @decomp va=0x140408f30 symbol=DynBuf_GetActiveData_M3 status=matched name=DynBuf_GetActiveData_M3 subsys=rendering
extern "C" DECOMP_NOINLINE void* DynBuf_GetActiveData_M3(void* pDesc)
{
    s32 nSlot = s_ActiveStackSlots_M3[g_nActiveStackDepth_M3];
    u32 nOff = s_DynBufCurrentOffsets_M3[nSlot];
    if (!nOff)
        return nullptr;
    return DynBuf_GetData_M3(nOff, pDesc);
}

// @decomp va=0x1403d06b0 symbol=CMatRenderContext_AllocDynChunk_M3 status=matched name=CMatRenderContext::vfunc_84 subsys=rendering
extern "C" DECOMP_NOINLINE void* CMatRenderContext_AllocDynChunk_M3(void* pThis, u8* pDesc, s32 nKind)
{
    (void)pThis;
    s32 nSlot = s_ActiveStackSlots_M3[g_nActiveStackDepth_M3];
    u32 nCap = s_DynBufCapacities_M3[nSlot] / *(u32*)(pDesc + 8);
    if (!nCap)
    {
        s_DynBufOverflowFlagsA_M3[nSlot] = 1;
        s_DynBufOverflowFlagsB_M3[nKind] = 1;
        return nullptr;
    }
    return DynBuf_AllocFallback_M3(nCap, pDesc);
}

#pragma optimize("s", on)
#pragma optimize("", on)
