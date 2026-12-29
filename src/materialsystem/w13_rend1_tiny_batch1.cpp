// @decomp-flags /GA
#include "tier0/platform.h"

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
