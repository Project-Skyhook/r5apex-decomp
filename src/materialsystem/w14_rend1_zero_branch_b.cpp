// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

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
