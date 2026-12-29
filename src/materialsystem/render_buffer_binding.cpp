// Vertex/index/constant buffer locking, resource table mapping, and shader parameter formatting.
// @decomp-flags /GA

#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

// --- shader_param_fmt ---
namespace detail_shader_param_fmt
{
namespace W10ShaderParamFmt
{

struct INamedResource
{
    virtual const char* GetName() = 0;
};

struct ShaderParamInfo
{
    u8   pad00[0x04];
    u8   m_nType;   // +0x04
    s8   m_nFlags;  // +0x05
};

extern "C" char g_szParamBuf_1699EEE90[0x400];
extern "C" int  V_snprintf_14047CBE0(char* pDest, size_t maxLen, const char* pFormat, ...);

} // namespace W10ShaderParamFmt

using namespace W10ShaderParamFmt;

// Formats a shader parameter value (int, float, vec2/3/4, 2x3, 4x4 matrix, or named resource/string)
// into a static 1024-byte formatting buffer.
// @decomp va=0x1403dd040 symbol=FormatShaderParamValue_1403DD040 status=cleaned name=FormatShaderParamValue subsys=rendering
extern "C" DECOMP_NOINLINE const char* FormatShaderParamValue_1403DD040(const ShaderParamInfo* pInfo, const void* pValue)
{
    switch (pInfo->m_nType)
    {
    case 0:
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "%d",
                             *(const s32*)pValue);
        return g_szParamBuf_1699EEE90;
    case 1:
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "%.8g",
                             (double)*(const float*)pValue);
        return g_szParamBuf_1699EEE90;
    case 2:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "[%.8g %.8g]",
                             (double)v[0], (double)v[1]);
        return g_szParamBuf_1699EEE90;
    }
    case 3:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "[%.8g %.8g %.8g]",
                             (double)v[0], (double)v[1], (double)v[2]);
        return g_szParamBuf_1699EEE90;
    }
    case 4:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "[%.8g %.8g %.8g %.8g]",
                             (double)v[0], (double)v[1], (double)v[2], (double)v[3]);
        return g_szParamBuf_1699EEE90;
    }
    case 5:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90),
                             "[%.8g %.8g  %.8g %.8g  %.8g %.8g]",
                             (double)v[0], (double)v[1], (double)v[2],
                             (double)v[3], (double)v[4], (double)v[5]);
        return g_szParamBuf_1699EEE90;
    }
    case 6:
    {
        const float* m = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90),
                             "[%.8g %.8g %.8g %.8g  %.8g %.8g %.8g %.8g  %.8g %.8g %.8g %.8g  %.8g %.8g %.8g %.8g]",
                             (double)m[0],  (double)m[1],  (double)m[2],  (double)m[3],
                             (double)m[4],  (double)m[5],  (double)m[6],  (double)m[7],
                             (double)m[8],  (double)m[9],  (double)m[10], (double)m[11],
                             (double)m[12], (double)m[13], (double)m[14], (double)m[15]);
        return g_szParamBuf_1699EEE90;
    }
    case 8:
    {
        INamedResource* pRes = *(INamedResource* const*)pValue;
        if (!pRes)
            return "(null)";
        if (pInfo->m_nFlags < 0)
            return (const char*)pRes;
        return pRes->GetName();
    }
    default:
        return "";
    }
}
} // namespace detail_shader_param_fmt

// --- rend1_quick_batch ---
namespace detail_rend1_quick_batch
{
namespace BufferLock
{

struct ID3D11Resource;

struct D3D11_MAPPED_SUBRESOURCE
{
    void* pData;
    u32 RowPitch;
    u32 DepthPitch;
};

struct ID3D11DeviceContextVtbl
{
    void* pad[14];
    s32 (__fastcall* Map)(void* self, ID3D11Resource* pResource, u32 Subresource, s32 MapType, u32 MapFlags, D3D11_MAPPED_SUBRESOURCE* pMappedResource);
};

struct ID3D11DeviceContext
{
    ID3D11DeviceContextVtbl* vtbl;
};

extern "C"
{
extern ID3D11DeviceContext* g_pImmediateContext_14D3F7F10;
extern u32 g_nVbLockNullCount_1696A9FE8;
extern u32 g_nVbLockFailCount_1696A9FF0;
extern u32 g_nIbLockNullCount_1696A9FEC;
extern u32 g_nIbLockFailCount_1696A9FE4;
}

} // namespace BufferLock

using namespace BufferLock;

// Maps a D3D11 vertex buffer (DISCARD when offset==0 && bNoOverwrite, else NO_OVERWRITE) and returns the offset byte pointer.
// @decomp va=0x140407de0 symbol=LockVertexBuffer_140407DE0 status=cleaned name=LockVertexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* LockVertexBuffer_140407DE0(ID3D11Resource* pRes, u32 offset, u8 bNoOverwrite)
{
    s32 mapType = (offset == 0 && bNoOverwrite) ? 4 : 5;
    D3D11_MAPPED_SUBRESOURCE mapped;
    if (g_pImmediateContext_14D3F7F10->vtbl->Map(g_pImmediateContext_14D3F7F10, pRes, 0, mapType, 0, &mapped) >= 0)
    {
        if (mapped.pData)
            return (u8*)mapped.pData + offset;
        if (g_nVbLockNullCount_1696A9FE8 < 60)
            g_nVbLockNullCount_1696A9FE8++;
        return nullptr;
    }
    if (g_nVbLockFailCount_1696A9FF0 < 60)
        g_nVbLockFailCount_1696A9FF0++;
    return nullptr;
}

// Maps a D3D11 index buffer (DISCARD when offset==0 && bNoOverwrite, else NO_OVERWRITE) and returns the offset u16 pointer.
// @decomp va=0x140407e70 symbol=LockIndexBuffer_140407E70 status=cleaned name=LockIndexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* LockIndexBuffer_140407E70(ID3D11Resource* pRes, u32 offset, u8 bNoOverwrite)
{
    s32 mapType = (offset == 0 && bNoOverwrite) ? 4 : 5;
    D3D11_MAPPED_SUBRESOURCE mapped;
    if (g_pImmediateContext_14D3F7F10->vtbl->Map(g_pImmediateContext_14D3F7F10, pRes, 0, mapType, 0, &mapped) >= 0)
    {
        if (mapped.pData)
            return (u16*)mapped.pData + offset;
        if (g_nIbLockNullCount_1696A9FEC < 60)
            g_nIbLockNullCount_1696A9FEC++;
        return nullptr;
    }
    if (g_nIbLockFailCount_1696A9FE4 < 60)
        g_nIbLockFailCount_1696A9FE4++;
    return nullptr;
}
} // namespace detail_rend1_quick_batch

// --- rend1_superclean_a ---
namespace detail_rend1_superclean_a
{
namespace MgrSlotAlloc
{

struct MgrNode18
{
    u8 pad0[0x98];
    u16 m_nTag;
};

struct MgrNode210
{
    u8 pad0[0x208];
    u32 m_nRefCount;
};

struct MgrSlot28
{
    void* m_pNodeA;
    void* m_pNodeB;
    void* m_pAux10;
    void* m_pAux18;
    u32 m_bUsed;
    u16 m_nTag;
    u16 pad0;
};

struct MgrState
{
    u8 pad0[0x18];
    u8* m_pPoolA;
    u8 pad1[0x8];
    u8* m_pPoolB;
    MgrSlot28* m_pSlots;
    u8 pad2[0x10];
    u32 m_nActiveCount;
};

struct Aux50 { u8 pad[0x50]; };
struct Aux20 { u8 pad[0x20]; };

extern "C"
{
extern MgrState* g_pMgrState_14C1DF458;
extern Aux50 g_MgrAux10_1696B6EE0[];
extern Aux20 g_MgrAux18_1696C9EE0[];
void InitMgrAux_1403F1EB0(void* pAux, void* pNodeA);
}

} // namespace MgrSlotAlloc

using namespace MgrSlotAlloc;

// Allocates the first free slot in the 128-entry manager slot table, binding pool A/B nodes and initializing auxiliary state.
// @decomp va=0x1403f3640 symbol=AllocMgrSlot_1403F3640 status=cleaned name=AllocMgrSlot subsys=rendering
extern "C" DECOMP_NOINLINE u16 AllocMgrSlot_1403F3640(u16 idxA, u16 idxB)
{
    MgrState* pMgr = g_pMgrState_14C1DF458;
    MgrNode18* pA = (MgrNode18*)(pMgr->m_pPoolA + (u64)idxA * 0xa0);
    MgrNode210* pB = (MgrNode210*)(pMgr->m_pPoolB + (u64)idxB * 0x210);
    MgrSlot28* pSlots = pMgr->m_pSlots;
    for (u16 i = 0; i < 0x80; ++i)
    {
        if (!pSlots[i].m_bUsed)
        {
            pSlots[i].m_pNodeB = pB;
            pSlots[i].m_pNodeA = pA;
            pB->m_nRefCount++;
            pSlots[i].m_pAux10 = &g_MgrAux10_1696B6EE0[i];
            InitMgrAux_1403F1EB0(&g_MgrAux10_1696B6EE0[i], pA);
            pSlots[i].m_pAux18 = &g_MgrAux18_1696C9EE0[i];
            pSlots[i].m_nTag = pA->m_nTag;
            pSlots[i].m_bUsed = 1;
            pMgr->m_nActiveCount++;
            return i;
        }
    }
    return 0xffff;
}
} // namespace detail_rend1_superclean_a

// --- rend1_tiny_batch1 ---
namespace detail_rend1_tiny_batch1
{
namespace RenderDrawBindings
{

struct ID3D11DeviceContextVtbl
{
    u8 pad[0x40];
    void (__fastcall* PSSetShaderResources)(void* self, u32 StartSlot, u32 NumViews, const void* ppViews);
    u8 pad1[0x28];
    s32 (__fastcall* Map)(void* self, void* pResource, u32 Subresource, s32 MapType, u32 MapFlags, void* pMappedResource);
};

struct ID3D11DeviceContext
{
    ID3D11DeviceContextVtbl* vtbl;
};

struct ShaderParamDesc
{
    u8 pad0[0x08];
    u64 m_nFlags08;
    u8 pad1[0x68];
    u16 m_hTex78;
};

struct ShaderVtblObj
{
    u8 pad0[0x158];
    u16 (__fastcall* GetTexHandle)(void* self, s32 idx);
};

struct ShaderParamObj
{
    ShaderVtblObj* vtbl;
};

struct ShaderVars
{
    u8 pad0[0x28];
    ShaderParamObj* m_pParam;
    u8 pad1[0x18];
    s32 m_nFlag48;
};

struct D3D11_MAPPED_SUBRESOURCE
{
    void* pData;
    u32 RowPitch;
    u32 DepthPitch;
};

extern "C"
{
extern ID3D11DeviceContext* g_pImmediateContext_14D3F7F10;
extern u8 g_DrawConstA_14D3FBF80[];
extern u8 g_DrawConstB_14D3FC1A0[];
extern s32 g_nDrawConstIdx_14D3FC74C;
extern u8 g_ResTable_167198980[];
}

} // namespace RenderDrawBindings

using namespace RenderDrawBindings;

// Binds per-draw pixel shader SRV tables at slots 0x29 (2 views) and 0x41 (3 views) for the current draw constant index.
// @decomp va=0x14040d7f0 symbol=BindDrawConsts_14040D7F0 status=cleaned name=BindDrawConstantSRVs subsys=rendering
extern "C" DECOMP_NOINLINE void BindDrawConsts_14040D7F0()
{
    s32 idx = g_nDrawConstIdx_14D3FC74C + 1;
    g_pImmediateContext_14D3F7F10->vtbl->PSSetShaderResources(g_pImmediateContext_14D3F7F10, 0x29, 2, g_DrawConstA_14D3FBF80 + ((u64)(u32)idx << 4));
    g_pImmediateContext_14D3F7F10->vtbl->PSSetShaderResources(g_pImmediateContext_14D3F7F10, 0x41, 3, g_DrawConstB_14D3FC1A0 + (u64)(u32)idx * 24);
}

// Maps the D3D11 resource at table slot (idx & 0x7FF) with D3D11_MAP_WRITE_DISCARD and returns pData.
// @decomp va=0x1403f0850 symbol=MapResTableSlot_1403F0850 status=cleaned name=MapResourceTableSlot subsys=rendering
extern "C" DECOMP_NOINLINE void* MapResTableSlot_1403F0850(u32 idx)
{
    D3D11_MAPPED_SUBRESOURCE mapped;
    void* pRes = *(void**)(g_ResTable_167198980 + ((u64)(idx & 0x7ff) << 5));
    g_pImmediateContext_14D3F7F10->vtbl->Map(g_pImmediateContext_14D3F7F10, pRes, 0, 4, 0, &mapped);
    return mapped.pData;
}

// Resolves the downsample shader's source texture handle and sets descriptor flag bit 0 when parameter +0x48 is non-zero.
// @decomp va=0x14041f1c0 symbol=Downsample_Vfunc11_14041F1C0 status=cleaned name=Downsample::CShader::InitParams subsys=rendering
extern "C" DECOMP_NOINLINE void Downsample_Vfunc11_14041F1C0(void* self, ShaderVars* pVars, ShaderParamDesc* pDesc)
{
    (void)self;
    u16 h = pVars->m_pParam->vtbl->GetTexHandle(pVars->m_pParam, 0);
    if (pVars->m_nFlag48)
        pDesc->m_nFlags08 |= 1;
    pDesc->m_hTex78 = h;
}
} // namespace detail_rend1_tiny_batch1

// --- rend1_tiny_sweep ---
namespace detail_rend1_tiny_sweep
{
namespace RenderCtxSmallOps
{

__declspec(align(16)) struct Mat4x4A
{
    __m128 r[4];
};

struct TexObj43
{
    u8 pad00[0x38];
    u16 m_nCount38;
    u8 pad3A[0x0E];
    u16* m_pArr48;
};

struct D3D11DeviceCtxVtbl
{
    u8 pad00[0x40];
    void (__fastcall* PSSetShaderResources)(void* self, u32 StartSlot, u32 NumViews, const void* ppViews);
    u8 pad48[0x30];
    void (__fastcall* Unmap)(void* self, void* pRes, u32 Subres);
};

struct D3D11DeviceCtx
{
    D3D11DeviceCtxVtbl* vtbl;
};

extern "C"
{
extern u32 g_MatDirtyMask_14198a154;
extern s32 g_MatDepths_14198a158[4];
extern D3D11DeviceCtx* g_pImmediateContext_14d3f7f10;
extern u32 g_FmtMap_14130adc0[];
extern u8 g_LightBase_141989be0[];
extern void* g_pIb_14d3fc5f0;
extern u32 g_nIbTotal_14d3fc5d8;
extern u32 g_nIbFlag_14d3fc5dc;
extern u32 g_nIbFrame_1671fcff8;
extern s32 g_IbFrameMap_1671fcfb8[];
extern s32 g_IbStats_14d3fc4d8[];

void __fastcall PopMatStack_14040A120(s32 idx);
}

} // namespace RenderCtxSmallOps

using namespace RenderCtxSmallOps;

// Returns the texture handle at frame index idx, or 0 if out of range or backing array is null.
// @decomp va=0x1403da740 symbol=Tex_Vfunc43_1403DA740 status=cleaned name=CTexture::GetTextureHandleAtFrame subsys=rendering
extern "C" DECOMP_NOINLINE u16 Tex_Vfunc43_1403DA740(TexObj43* self, s32 idx)
{
    if (idx >= self->m_nCount38)
        return 0;
    if (!self->m_pArr48)
        return 0;
    return self->m_pArr48[idx];
}

// Marks matrix mode idx dirty, pops its stack depth, and triggers modelview stack update when idx==0.
// @decomp va=0x1403d0d40 symbol=Ctx_Vfunc57_1403D0D40 status=cleaned name=CMatRenderContext::PopMatrix subsys=rendering
extern "C" DECOMP_NOINLINE void Ctx_Vfunc57_1403D0D40(void* self, s32 idx)
{
    (void)self;
    g_MatDirtyMask_14198a154 |= (1 << idx);
    g_MatDepths_14198a158[idx]--;
    if (idx == 0)
        PopMatStack_14040A120(3);
}

// Clears 4 pixel shader SRV bindings starting at slot 0x2B.
// @decomp va=0x1403d44a0 symbol=Ctx_Vfunc74_1403D44A0 status=cleaned name=CMatRenderContext::ClearPSShaderResources43 subsys=rendering
extern "C" DECOMP_NOINLINE void Ctx_Vfunc74_1403D44A0()
{
    void* nulls[4] = { nullptr, nullptr, nullptr, nullptr };
    g_pImmediateContext_14d3f7f10->vtbl->PSSetShaderResources(g_pImmediateContext_14d3f7f10, 0x2B, 4, nulls);
}

// Maps an engine image format index to DXGI format, promoting to sRGB variants when flag 0x20000 is set.
// @decomp va=0x140410c70 symbol=MapSrgbFormat_140410C70 status=cleaned name=MapSrgbFormat subsys=rendering
extern "C" DECOMP_NOINLINE u32 MapSrgbFormat_140410C70(s32 fmtIdx, u32 flags)
{
    u32 f = g_FmtMap_14130adc0[fmtIdx];
    if (flags & 0x20000)
    {
        switch (f)
        {
        case 0x1C: return 0x1D;
        case 0x47: return 0x48;
        case 0x4A: return 0x4B;
        case 0x4D: return 0x4E;
        default: break;
        }
    }
    return f;
}

// Unmaps the dynamic index buffer and updates byte/stat counters aligned up to 2 indices.
// @decomp va=0x1403d0750 symbol=Ctx_Vfunc88_1403D0750 status=cleaned name=CMatRenderContext::UnlockIndexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void Ctx_Vfunc88_1403D0750(void* self, u32 count)
{
    (void)self;
    u32 aligned = (count + 1) & ~1u;
    g_pImmediateContext_14d3f7f10->vtbl->Unmap(g_pImmediateContext_14d3f7f10, g_pIb_14d3fc5f0, 0);
    g_nIbTotal_14d3fc5d8 += aligned;
    g_nIbFlag_14d3fc5dc = 0;
    g_IbStats_14d3fc4d8[g_IbFrameMap_1671fcfb8[g_nIbFrame_1671fcff8]] -= aligned;
}

// Marks matrix mode idx dirty and stores *m at the top of its matrix stack slot.
// @decomp va=0x1403d0de0 symbol=Ctx_Vfunc60_1403D0DE0 status=cleaned name=CMatRenderContext::LoadMatrix subsys=rendering
extern "C" DECOMP_NOINLINE void Ctx_Vfunc60_1403D0DE0(void* self, s32 idx, const Mat4x4A* m)
{
    (void)self;
    g_MatDirtyMask_14198a154 |= (1 << idx);
    u32 depth = *(u32*)(g_LightBase_141989be0 + 0x578 + (s64)idx * 4);
    Mat4x4A* dst = (Mat4x4A*)(g_LightBase_141989be0 + 0x590 + (((s64)depth + ((s64)idx << 4)) << 6));
    *dst = *m;
}
} // namespace detail_rend1_tiny_sweep

// --- rend1_zero_branch_b ---
namespace detail_rend1_zero_branch_b
{
namespace RenderBufferBind
{

struct TexEntry58
{
    u8 pad00[0x10];
    void* m_pTex10;
    void* m_pSRV18;
    u8 pad20[0x38];
};
static_assert(sizeof(TexEntry58) == 0x58, "TexEntry58 size");

struct ID3D11DeviceContextVtbl
{
    u8 pad00[0x70];
    s32 (__fastcall* Map)(void* self, void* pRes, u32 Subres, s32 MapType, u32 MapFlags, void* pMapped);
    void (__fastcall* Unmap)(void* self, void* pRes, u32 Subres);
};

struct ID3D11DeviceContext
{
    ID3D11DeviceContextVtbl* vtbl;
};

struct D3D11_MAPPED_SUBRESOURCE
{
    void* pData;
    u32 RowPitch;
    u32 DepthPitch;
};

struct SmallObj1403EE
{
    u8 pad00[0x160];
    void* m_pTex160;
    void* m_pSRV168;
};

struct ITextureVtbl
{
    u8 pad00[0x158];
    s16 (__fastcall* GetHandle)(void* self, s32 idx);
};

struct ITexture
{
    ITextureVtbl* vtbl;
};

extern "C"
{
extern s16 g_TexBase_141322f68;
extern TexEntry58** g_pTexPages_167200588;
extern ID3D11DeviceContext* g_pImmediateContext_14d3f7f10;

ITexture* __fastcall FindRenderTarget_1403e5990(const char* name);
ITexture* __fastcall GetTexByIdx_1403e5cd0(s32 idx);

extern u8 g_BufStatsBase_14d3fc4d0[];
extern s32 g_nBufType_14d3fc5b8;
extern u32 g_nBufStride_14d3fc5c8;
extern s32 g_nBufFrame_14d3fc5cc;
extern u32 g_nBufTotal_14d3fc5d0;
extern u32 g_nBufFlag_14d3fc5d4;
extern void* g_pCurBuf_14d3fc5e8;

extern u32 g_LastRingClass_141f02d78;
extern void* g_pConstBufs_141f02d80[];
}

} // namespace RenderBufferBind

using namespace RenderBufferBind;

// Resolves "_rt_SmallFB0" and caches its texture and SRV pointers at +0x160/+0x168.
// @decomp va=0x1403ee3a0 symbol=BindSmallFB0_1403EE3A0 status=cleaned name=BindSmallFB0 subsys=rendering
extern "C" DECOMP_NOINLINE void BindSmallFB0_1403EE3A0(SmallObj1403EE* self)
{
    ITexture* tex = FindRenderTarget_1403e5990("_rt_SmallFB0");
    s16 h = tex->vtbl->GetHandle(tex, 0);
    s32 rel = h - g_TexBase_141322f68;
    u32 slot = rel & 0x7F;
    u32 page = (u32)rel >> 7;
    self->m_pTex160 = g_pTexPages_167200588[page][slot].m_pTex10;
    self->m_pSRV168 = g_pTexPages_167200588[page][slot].m_pSRV18;
}

// Unmaps the active dynamic vertex buffer and updates 16-byte-aligned usage statistics for the frame.
// @decomp va=0x140408e20 symbol=UnlockDynamicBuf_140408E20 status=cleaned name=UnlockDynamicBuf subsys=rendering
extern "C" DECOMP_NOINLINE void UnlockDynamicBuf_140408E20(u32 count)
{
    u32 aligned = (g_nBufStride_14d3fc5c8 * count + 15) & ~15u;
    s32* stats = (s32*)g_BufStatsBase_14d3fc4d0;
    stats[(s64)g_nBufFrame_14d3fc5cc * 0x17 + g_nBufType_14d3fc5b8 + 11] += aligned;
    g_nBufType_14d3fc5b8 = 0x17;
    g_pImmediateContext_14d3f7f10->vtbl->Unmap(g_pImmediateContext_14d3f7f10, g_pCurBuf_14d3fc5e8, 0);
    g_nBufTotal_14d3fc5d0 += aligned;
    g_nBufFlag_14d3fc5d4 = 0;
    stats[g_nBufFrame_14d3fc5cc] -= aligned;
}

// Looks up the texture at index idx and caches its texture and SRV pointers at +0x160/+0x168.
// @decomp va=0x1403ee270 symbol=BindTexByIdx_1403EE270 status=cleaned name=BindTexByIdx subsys=rendering
extern "C" DECOMP_NOINLINE void BindTexByIdx_1403EE270(SmallObj1403EE* self, s32 idx)
{
    ITexture* tex = GetTexByIdx_1403e5cd0(idx);
    s16 h = tex->vtbl->GetHandle(tex, 0);
    s32 rel = h - g_TexBase_141322f68;
    u32 slot = rel & 0x7F;
    u32 page = (u32)rel >> 7;
    self->m_pTex160 = g_pTexPages_167200588[page][slot].m_pTex10;
    self->m_pSRV168 = g_pTexPages_167200588[page][slot].m_pSRV18;
}

// Selects the size-class ring constant buffer via _BitScanReverse, maps it with WRITE_DISCARD, and returns pData.
// @decomp va=0x14040d420 symbol=MapConstBufBySize_14040D420 status=cleaned name=MapConstBufBySize subsys=rendering
extern "C" DECOMP_NOINLINE void* MapConstBufBySize_14040D420(u32 size)
{
    unsigned long idx;
    u32 b = _BitScanReverse(&idx, size) ? (u32)idx : 0xFFFFFFFFu;
    u32 cls = ((size - 1) >> (b - 1)) + (b * 2 - 3);
    g_LastRingClass_141f02d78 = cls;
    D3D11_MAPPED_SUBRESOURCE mapped;
    g_pImmediateContext_14d3f7f10->vtbl->Map(
        g_pImmediateContext_14d3f7f10, g_pConstBufs_141f02d80[cls], 0, 4, 0, &mapped);
    return mapped.pData;
}
} // namespace detail_rend1_zero_branch_b

