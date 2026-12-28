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

struct RTBlendDesc
{
    s32 blendEnable;
    s32 srcBlend;
    s32 destBlend;
    s32 blendOp;
    s32 srcBlendAlpha;
    s32 destBlendAlpha;
    s32 blendOpAlpha;
    u8  renderTargetWriteMask;
};

struct BlendDesc
{
    s32 alphaToCoverageEnable;
    s32 independentBlendEnable;
    RTBlendDesc renderTarget[8];
};

static_assert(sizeof(RTBlendDesc) == 0x20, "RTBlendDesc must be 0x20 bytes");
static_assert(sizeof(BlendDesc) == 0x108, "BlendDesc must be 0x108 bytes");
}
using namespace W9Matsys1;

// @decomp va=0x140419ea0 symbol=CreateBlendState_140419EA0 status=matched name=sub_140419ea0 subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateBlendState_140419EA0(const u32* packed)
{
    BlendDesc desc;
    Clear_14119FFD0(&desc, 0, sizeof(desc));
    desc.alphaToCoverageEnable = 0;
    desc.independentBlendEnable = 1;

    for (int i = 0; i < 8; ++i)
    {
        u32 v = packed[i];
        desc.renderTarget[i].blendEnable = (v >> 1) & 1;
        desc.renderTarget[i].srcBlend = ((v >> 2) & 0x1f) + 1;
        desc.renderTarget[i].destBlend = ((v >> 7) & 0x1f) + 1;
        desc.renderTarget[i].blendOp = ((v >> 12) & 7) + 1;
        desc.renderTarget[i].srcBlendAlpha = ((v >> 15) & 0x1f) + 1;
        desc.renderTarget[i].destBlendAlpha = ((v >> 20) & 0x1f) + 1;
        desc.renderTarget[i].blendOpAlpha = ((v >> 25) & 7) + 1;
        desc.renderTarget[i].renderTargetWriteMask = (u8)(v >> 28);
    }

    void* state;
    typedef void (*CreateFn)(ID3D11Device*, const BlendDesc*, void**);
    ((CreateFn)g_pD3D11Device_14D3F7668->vtbl[0xa0 / 8])(g_pD3D11Device_14D3F7668, &desc, &state);
    return state;
}
