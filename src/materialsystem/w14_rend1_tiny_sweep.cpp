// @decomp-flags /GA
#include "tier0/platform.h"
#include <emmintrin.h>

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
