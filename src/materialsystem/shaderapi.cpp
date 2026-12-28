#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "mathlib/vmatrix.h"

// ============================================================================
// Shader system, hardware config, and command queue structures
// ============================================================================

struct ShaderFlags
{
    u32 m_nFlags1;
    u32 m_nFlags2;
    u8 m_Pad0[0x64];
    u32 m_nDefaultPassMode; // +0x6C
};

struct ShaderStateContext
{
    void* m_pUnknown0;
    ShaderFlags* m_pFlags;
};

struct ShaderWireframeInfo
{
    u64 m_nReserved;
    u8 m_nFlags;
};

struct HardwareConfigDX11
{
    void** m_pVTable;
    u32 m_nCapsBits; // +0x08
};

struct CShaderSystemState
{
    void** m_pVTable;
    bool m_bForceFallback; // +0x08
};

struct CShaderResetBlock
{
    u32 m_nCount0;
    u32 m_nReserved;
    u32 m_nCount1;
};

struct CShaderMaterialData
{
    u8 m_Pad0[0x88];
    CShaderResetBlock* m_pResetBlock;
};

struct RenderFrameStats
{
    u8 m_Pad0[0x68];
    u32 m_nFrameIndex;     // +0x68
    u32 m_nSubCount;       // +0x6C
    f32 m_flFrameTime;     // +0x70
    u64 m_qAccumulated;    // +0x74 (unaligned? wait: +0x74 is 4-byte aligned, qword store!)
    u32 m_nTail;           // +0x7C
};

struct RenderDeviceActiveState
{
    u8 m_Pad0[0x1CA4C];
    u16 m_nSuspendedCount; // +0x1CA4C
};

struct ComputeShaderDesc
{
    u8 m_Pad0[0x38];
    void* m_pParamTable;   // +0x38
    u8 m_Pad1[0x28];
    const char* m_pName;   // +0x68
    u8 m_Pad2[0x14];
    u32 m_nFlags;          // +0x84
};

struct ComputeShaderExtra
{
    u64 m_nReserved;
    void* m_pExtraData;    // +0x08
};

struct RFixedArrayOwner
{
    u8 m_Pad0[0x10];
    u32 m_nFreeHead;       // +0x10
    u32 m_nFreeTail;       // +0x14
    u32 m_nStride;         // +0x18
    u32 m_nCapacity;       // +0x1C
    u8* m_pData;           // +0x20
};

extern "C"
{
    extern u32 g_nDX11FeatureLevel;
    extern void* g_pShaderTable[];
    extern s32 g_nShaderAPIMode;
    extern bool g_bShaderSystemReady;
    extern RenderFrameStats* g_pRenderFrameStats;
    extern RenderDeviceActiveState* g_pRenderDeviceActiveState;

    extern void Shader_SetStateFlag(ShaderStateContext* pCtx, s32 nFlag);
    extern void Shader_SetupBlurPass(void* pCtx, s32 nPass, u32 nFlags, bool bEnable);
    extern void HardwareConfigDX11_EnsureCapsInitialized(HardwareConfigDX11* pThis);
    extern void RFixedArray_FreeSlot(void* pArray, u32 nSlot);
    extern void RenderHelper_Step1(u32 nId);
    extern void RenderHelper_Step2(u32 nId);
}

// ============================================================================
// Command queue execution
// ============================================================================

// @decomp va=0x140420c90 symbol=CQ_Exec_Void status=cleaned name=CQ_Exec_void subsys=rendering
extern "C" DECOMP_NOINLINE u8* CQ_Exec_Void(u8* pCmd)
{
    u32 nPad = (0u - static_cast<u32>(reinterpret_cast<uintptr_t>(pCmd))) & 7u;
    typedef void (*VoidFn)();
    (*reinterpret_cast<VoidFn*>(pCmd + nPad))();
    return pCmd + 8 + nPad;
}

// ============================================================================
// HardwareConfigDX11 & CShaderSystem methods
// ============================================================================

// @decomp va=0x140416880 symbol=HardwareConfigDX11_HasFeatureLevelAbove1 status=cleaned name=HardwareConfigDX11::vfunc_19 subsys=rendering
extern "C" DECOMP_NOINLINE bool HardwareConfigDX11_HasFeatureLevelAbove1(void* /*pThis*/)
{
    return g_nDX11FeatureLevel > 1u;
}

// @decomp va=0x140416900 symbol=HardwareConfigDX11_GetCapsField5 status=cleaned name=HardwareConfigDX11::vfunc_42 subsys=rendering
extern "C" DECOMP_NOINLINE u32 HardwareConfigDX11_GetCapsField5(HardwareConfigDX11* pThis)
{
    HardwareConfigDX11_EnsureCapsInitialized(pThis);
    return (pThis->m_nCapsBits >> 5) & 3u;
}

// @decomp va=0x140416920 symbol=HardwareConfigDX11_HasCapsBit2 status=cleaned name=HardwareConfigDX11::vfunc_43 subsys=rendering
extern "C" DECOMP_NOINLINE bool HardwareConfigDX11_HasCapsBit2(HardwareConfigDX11* pThis)
{
    HardwareConfigDX11_EnsureCapsInitialized(pThis);
    return ((pThis->m_nCapsBits >> 2) & 1u) != 0;
}

// @decomp va=0x140416940 symbol=HardwareConfigDX11_HasCapsBit3 status=cleaned name=HardwareConfigDX11::vfunc_44 subsys=rendering
extern "C" DECOMP_NOINLINE bool HardwareConfigDX11_HasCapsBit3(HardwareConfigDX11* pThis)
{
    HardwareConfigDX11_EnsureCapsInitialized(pThis);
    return ((pThis->m_nCapsBits >> 3) & 1u) != 0;
}

// @decomp va=0x140416960 symbol=HardwareConfigDX11_HasCapsBit4 status=cleaned name=HardwareConfigDX11::vfunc_45 subsys=rendering
extern "C" DECOMP_NOINLINE bool HardwareConfigDX11_HasCapsBit4(HardwareConfigDX11* pThis)
{
    HardwareConfigDX11_EnsureCapsInitialized(pThis);
    return ((pThis->m_nCapsBits >> 4) & 1u) != 0;
}

// @decomp va=0x1403df970 symbol=CShaderSystem_GetShaderByIndex status=cleaned name=CShaderSystem::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void* CShaderSystem_GetShaderByIndex(void* /*pThis*/, s32 nIndex)
{
    return g_pShaderTable[nIndex];
}

// @decomp va=0x1403e0210 symbol=CShaderSystem_ResetMaterialCounters status=cleaned name=CShaderSystem::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void CShaderSystem_ResetMaterialCounters(void* /*pThis*/, CShaderMaterialData* pMat)
{
    if (pMat)
    {
        pMat->m_pResetBlock->m_nCount0 = 0;
        pMat->m_pResetBlock->m_nCount1 = 0;
    }
}

// @decomp va=0x1403e0230 symbol=CShaderSystem_IsAvailable status=cleaned name=CShaderSystem::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE bool CShaderSystem_IsAvailable(const CShaderSystemState* pThis)
{
    if (pThis->m_bForceFallback)
    {
        return true;
    }
    return (g_nShaderAPIMode < 2) && g_bShaderSystemReady;
}

// ============================================================================
// Standard shader parameter & state setup
// ============================================================================

// @decomp va=0x140424f40 symbol=UnlitTwoTexture_CShader_SetFlags status=cleaned name=UnlitTwoTexture::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void UnlitTwoTexture_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    pCtx->m_pFlags->m_nFlags2 |= 0x40000u;
}

// @decomp va=0x1404218a0 symbol=Occlusion_CShader_SetState status=cleaned name=Occlusion::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void Occlusion_CShader_SetState(void* /*pThis*/, ShaderStateContext* pCtx)
{
    Shader_SetStateFlag(pCtx, 6);
}

// @decomp va=0x1404218b0 symbol=Occlusion_CShader_SetPassFlags status=cleaned name=Occlusion::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void Occlusion_CShader_SetPassFlags(void* /*pThis*/, ShaderStateContext** ppCtx)
{
    (*ppCtx)->m_pFlags->m_nFlags2 |= 0x40000u;
}

// @decomp va=0x14041b560 symbol=BasicForceWireframe_CShader_GetFlags status=cleaned name=Basic::BasicForceWireframe::CShader::vfunc_8 subsys=rendering
extern "C" DECOMP_NOINLINE u32 BasicForceWireframe_CShader_GetFlags(void* /*pThis*/, void* /*pUnused*/, const ShaderWireframeInfo* pInfo)
{
    return (pInfo->m_nFlags & 0x5Au) ? 0x30u : 0u;
}

// @decomp va=0x14041b570 symbol=Basic_CShader_SetFlags status=cleaned name=Basic::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void Basic_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    ShaderFlags* pFlags = pCtx->m_pFlags;
    pFlags->m_nFlags1 |= 0x40u;
    pFlags->m_nFlags2 |= 0x40000u;
    if (!(pFlags->m_nFlags1 & 0x20000u))
    {
        pFlags->m_nDefaultPassMode = 1;
    }
}

// @decomp va=0x14041c530 symbol=Black_CShader_SetFlags status=cleaned name=Black::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void Black_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    ShaderFlags* pFlags = pCtx->m_pFlags;
    pFlags->m_nFlags1 |= 0x80000000u;
    pFlags->m_nFlags2 |= 0x40000u;
    Shader_SetStateFlag(pCtx, 6);
}

// @decomp va=0x14041d6b0 symbol=DecalModulate_CShader_SetFlags status=cleaned name=DecalModulate::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void DecalModulate_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    ShaderFlags* pFlags = pCtx->m_pFlags;
    pFlags->m_nFlags1 |= 0x42u;
    pFlags->m_nFlags2 |= 0x60000u;
}

// @decomp va=0x14041cde0 symbol=BoxFilterCompute_CShader_InitDesc status=cleaned name=BoxFilterCompute::CShader::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE s32 BoxFilterCompute_CShader_InitDesc(
    void* /*pThis*/,
    void* /*pUnused*/,
    ComputeShaderExtra* pExtra,
    ComputeShaderDesc* pDesc)
{
    pDesc->m_pParamTable = NULL;
    pDesc->m_nFlags = 0;
    pExtra->m_pExtraData = NULL;
    pDesc->m_pName = "boxfilter_cs50";
    return 1;
}

// @decomp va=0x140421510 symbol=Modulate_CShader_SetFlags status=cleaned name=Modulate::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void Modulate_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    ShaderFlags* pFlags = pCtx->m_pFlags;
    pFlags->m_nFlags1 |= 0x2u;
    pFlags->m_nFlags2 |= 0x40000u;
}

// @decomp va=0x14041da40 symbol=DepthWrite_CShader_GetFlags status=cleaned name=DepthWrite::CShader::vfunc_8 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DepthWrite_CShader_GetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    return (pCtx->m_pFlags->m_nFlags1 & 0x10u) ? 0x30u : 0u;
}

// @decomp va=0x14041fb10 symbol=EnginePost_CShader_SetFlags status=cleaned name=Engine_Post::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void EnginePost_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    ShaderFlags* pFlags = pCtx->m_pFlags;
    pFlags->m_nFlags2 |= 0x8000u;
    pFlags->m_nFlags1 |= 0x60000u;
}

// @decomp va=0x140425ce0 symbol=VisQuery_CShader_SetFlags status=cleaned name=VisQuery::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void VisQuery_CShader_SetFlags(void* /*pThis*/, ShaderStateContext* pCtx)
{
    pCtx->m_pFlags->m_nFlags1 |= 0x4u;
    Shader_SetStateFlag(pCtx, 6);
}

// ============================================================================
// Render device & matrix utilities
// ============================================================================

// @decomp va=0x1403f8970 symbol=RenderDevice_IsActive status=cleaned name=RenderDevice_IsActive subsys=rendering
extern "C" DECOMP_NOINLINE bool RenderDevice_IsActive()
{
    RenderDeviceActiveState* pDev = g_pRenderDeviceActiveState;
    return pDev && (pDev->m_nSuspendedCount == 0);
}

// @decomp va=0x14043c270 symbol=RFixedArray_FreePointer status=cleaned name=RFixedArray_FreePointer subsys=rendering
extern "C" DECOMP_NOINLINE void RFixedArray_FreePointer(RFixedArrayOwner* pOwner, void* pElem)
{
    if (pElem)
    {
        u32 nOffset = static_cast<u32>(reinterpret_cast<uintptr_t>(pElem)) - static_cast<u32>(reinterpret_cast<uintptr_t>(pOwner->m_pData));
        u32 nSlot = nOffset / pOwner->m_nStride;
        RFixedArray_FreeSlot(&pOwner->m_nFreeHead, nSlot);
    }
}

// @decomp va=0x140442120 symbol=RenderHelper_RunTwoSteps status=cleaned name=RenderHelper_RunTwoSteps subsys=rendering
extern "C" DECOMP_NOINLINE void RenderHelper_RunTwoSteps(u32 nId)
{
    RenderHelper_Step1(nId);
    RenderHelper_Step2(nId);
}

// @decomp va=0x14042ba00 symbol=MatrixSetColumn status=cleaned name=MatrixSetColumn subsys=rendering
extern "C" DECOMP_NOINLINE void MatrixSetColumn(const Vector& in, s32 nColumn, matrix3x4_t& out)
{
    out.m_flMatVal[0][nColumn] = in.x;
    out.m_flMatVal[1][nColumn] = in.y;
    out.m_flMatVal[2][nColumn] = in.z;
}

// @decomp va=0x14042b9e0 symbol=MatrixGetColumn status=cleaned name=MatrixGetColumn subsys=rendering
extern "C" DECOMP_NOINLINE void MatrixGetColumn(const matrix3x4_t& in, s32 nColumn, Vector& out)
{
    out.x = in.m_flMatVal[0][nColumn];
    out.y = in.m_flMatVal[1][nColumn];
    out.z = in.m_flMatVal[2][nColumn];
}

// @decomp va=0x1404330c0 symbol=MatrixBuildOrthoForwardZ status=cleaned name=MatrixBuildOrthoForwardZ subsys=rendering
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE void MatrixBuildOrthoForwardZ(
    VMatrix* pDst,
    f64 flLeft,
    f64 flTop,
    f64 flRight,
    f64 flBottom,
    f64 flZNear,
    f64 flZFar)
{
    pDst->m[0][0] = static_cast<f32>(2.0 / (flRight - flLeft));
    pDst->m[0][1] = 0.0f;
    pDst->m[0][2] = 0.0f;
    pDst->m[0][3] = static_cast<f32>((flLeft + flRight) / (flLeft - flRight));

    pDst->m[1][0] = 0.0f;
    pDst->m[1][1] = static_cast<f32>(2.0 / (flBottom - flTop));
    pDst->m[1][2] = 0.0f;
    pDst->m[1][3] = static_cast<f32>((flTop + flBottom) / (flTop - flBottom));

    pDst->m[2][0] = 0.0f;
    pDst->m[2][1] = 0.0f;
    pDst->m[2][2] = static_cast<f32>(1.0 / (flZNear - flZFar));
    pDst->m[2][3] = static_cast<f32>(flZNear / (flZNear - flZFar));

    pDst->m[3][0] = 0.0f;
    pDst->m[3][1] = 0.0f;
    pDst->m[3][2] = 0.0f;
    pDst->m[3][3] = 1.0f;
}
#pragma float_control(pop)
