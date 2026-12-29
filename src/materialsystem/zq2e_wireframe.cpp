#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Shader
{
    void** methods;
    void* constants;
};
struct WireframeParameters
{
    u8 flags;
    u8 reserved[0x47];
    float opacity;
};
struct DrawState
{
    u32 unused;
    u32 shaderFamily;
    u64 flags;
    void* sharedConstants;
    u8 reserved[0x60];
    u8 rasterState[8];
};

struct MappedResource
{
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};
struct Rows { __m128 v[2]; };
struct WireframeConstants
{
    float opacity;
    float highlight;
    u64 padding;
    Rows rows;
};

struct Context
{
    struct Methods
    {
        void* reserved[7];
        void (*SetVertexConstants)(Context*, unsigned, unsigned, void* const*);
        void* psResources;
        void (*SetPixelShader)(Context*, void*, void*, unsigned);
        void* unused[4];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MappedResource*);
        void (*Unmap)(Context*, void*, unsigned);
        void (*SetPixelConstants)(Context*, unsigned, unsigned, void* const*);
    }* methods;
};
extern "C" Context* g_pD3D11Ctx_14D3F7F10;
extern "C" u32 g_DrawFlags_14D3FC740;
extern "C" u32 g_ShaderVariant_14D3FC744;
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" const Rows* g_WireframeRows_14171AE88;
extern "C" void SetVertexShaderVariant_140418A80(u32);
extern "C" bool SetShaderVariant_1404189A0(u32, u32, void*);
extern "C" void ApplyRasterState_1404132D0(void*, unsigned);
}

// @decomp va=0x14041bf50 symbol=DrawForceWireframe_14041BF50 status=cleaned name=Basic::BasicForceWireframe::CShader::Draw subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawForceWireframe_14041BF50(Shader* shader, void*, WireframeParameters** params, DrawState* state)
{
    const u32 family = state->shaderFamily;
    const u8 features = (state->flags >> 5) & 1;
    auto* material = *params;
    const u32 globalFlags = g_DrawFlags_14D3FC740;
    const u32 variant = ((family + ((globalFlags >> 2) & 1) * 8) * 2 + (globalFlags & 1)) * 6;
    SetVertexShaderVariant_140418A80(variant);
    u32 pixelVariant = 0;
    if (features)
        pixelVariant = g_ShaderVariant_14D3FC744;
    if (SetShaderVariant_1404189A0(0, pixelVariant, nullptr))
    {
        auto* ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetPixelShader(ctx, g_CurrentPsShader_163F151D0, nullptr, 0);
    }
    ApplyRasterState_1404132D0(state->rasterState, 1);
    if (state->flags & 0x40)
    {
        const float highlight = (material->flags & 4) ? 0.0f : 1.0f;
        MappedResource mapped;
        auto* ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->Map(ctx, shader->constants, 0, 4, 0, &mapped);
        auto* constants = static_cast<WireframeConstants*>(mapped.data);
        const float opacity = (material->flags & 0x10) ? material->opacity : 0.7f;
        const auto* rows = g_WireframeRows_14171AE88;
        constants->opacity = opacity;
        constants->highlight = highlight;
        constants->padding = 0;
        constants->rows = *rows;
        ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->Unmap(ctx, shader->constants, 0);
        ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetPixelConstants(ctx, 1, 1, &shader->constants);
    }
    if (state->flags & 0x5a)
    {
        auto* ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetVertexConstants(ctx, 0, 1, &state->sharedConstants);
        ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetPixelConstants(ctx, 0, 1, &state->sharedConstants);
    }
    return static_cast<u32>(state->flags);
}
