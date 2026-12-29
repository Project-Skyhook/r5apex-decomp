// @decomp-flags /GA
#include "tier0/platform.h"

namespace W9Matsys1
{
extern "C" void* Clear_14119FFD0(void*, int, size_t);

struct ID3D11Device
{
    void** vtbl;
};

extern "C" ID3D11Device* g_pD3D11Device_14D3F7668;

struct D3D11_RENDER_TARGET_BLEND_DESC
{
    s32 BlendEnable;
    s32 SrcBlend;
    s32 DestBlend;
    s32 BlendOp;
    s32 SrcBlendAlpha;
    s32 DestBlendAlpha;
    s32 BlendOpAlpha;
    u8  RenderTargetWriteMask;
};

struct D3D11_BLEND_DESC
{
    s32 AlphaToCoverageEnable;
    s32 IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

static_assert(sizeof(D3D11_RENDER_TARGET_BLEND_DESC) == 0x20, "D3D11_RENDER_TARGET_BLEND_DESC must be 0x20 bytes");
static_assert(sizeof(D3D11_BLEND_DESC) == 0x108, "D3D11_BLEND_DESC must be 0x108 bytes");
}
using namespace W9Matsys1;

// Unpacks 8 compact 32-bit render-target blend states and creates the ID3D11BlendState object.
// @decomp va=0x140419ea0 symbol=CreateBlendState_140419EA0 status=cleaned name=CreateD3D11BlendState subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateBlendState_140419EA0(const u32* packed)
{
    D3D11_BLEND_DESC desc;
    Clear_14119FFD0(&desc, 0, sizeof(desc));
    desc.AlphaToCoverageEnable = 0;
    desc.IndependentBlendEnable = 1;

    for (int i = 0; i < 8; ++i)
    {
        u32 v = packed[i];
        desc.RenderTarget[i].BlendEnable = (v >> 1) & 1;
        desc.RenderTarget[i].SrcBlend = ((v >> 2) & 0x1f) + 1;
        desc.RenderTarget[i].DestBlend = ((v >> 7) & 0x1f) + 1;
        desc.RenderTarget[i].BlendOp = ((v >> 12) & 7) + 1;
        desc.RenderTarget[i].SrcBlendAlpha = ((v >> 15) & 0x1f) + 1;
        desc.RenderTarget[i].DestBlendAlpha = ((v >> 20) & 0x1f) + 1;
        desc.RenderTarget[i].BlendOpAlpha = ((v >> 25) & 7) + 1;
        desc.RenderTarget[i].RenderTargetWriteMask = (u8)(v >> 28);
    }

    void* state;
    typedef void (*CreateBlendStateFn)(ID3D11Device*, const D3D11_BLEND_DESC*, void**);
    ((CreateBlendStateFn)g_pD3D11Device_14D3F7668->vtbl[0xa0 / 8])(g_pD3D11Device_14D3F7668, &desc, &state);
    return state;
}
