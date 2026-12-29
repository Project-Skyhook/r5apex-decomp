// Rendering: dispatches four-texture and downsample draw passes.
#include "tier0/platform.h"

namespace
{
struct DrawState
{
    byte reserved[8];
    u64 combo;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandles[4];
};

struct HandleNode
{
    u16 reserved;
    u16 option;
    u32 padding;
    void** shader;
    u8 flags;
    byte padding2[15];
};

struct ShaderRecord
{
    u16 handle;
    u16 variants[23];
};

struct Context
{
    struct Methods
    {
        void* reserved[9];
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[4];
        void (*SetPsConstants)(Context*, u32, u32, void* const*);
    }* methods;
};

extern "C" s16 g_ActiveShaderRecord_163FE9008;
extern "C" ShaderRecord g_ShaderRecords_163F18FCE[];
extern "C" HandleNode** g_ShaderPages_163F15228;
extern "C" u64 g_ShaderPageMeta_163F15234;
extern "C" void* g_CurrentVsShader_163F151D8;
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" u8 g_ShaderVariant_14171A08A;
extern "C" u64 g_ShaderVariantMask_14171AE78;
extern "C" Context* g_Context_14D3F7F10;
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

extern "C" void* g_ActiveBuffer_14D3F7F40;
extern "C" void* g_PendingBuffer_14D403150;
extern "C" volatile u32 g_PendingCount_14D403210;

static FORCEINLINE void BindShaderPair()
{
    const u16 handle = g_ShaderRecords_163F18FCE[g_ActiveShaderRecord_163FE9008].handle;
    u8 variant = 0xff;
    void* shader;
    if (handle == 0xffff)
    {
        shader = nullptr;
    }
    else
    {
        const u64 meta = g_ShaderPageMeta_163F15234;
        const int shift = static_cast<s32>(meta) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(static_cast<u32>(meta) << 5)) >> 5;
        const HandleNode& node = g_ShaderPages_163F15228[static_cast<u64>(handle) >> shift][static_cast<u64>(mask) & handle];
        void** shaders = node.shader;
        shader = shaders[0];
        if (node.flags & 2)
            shader = nullptr;
        else
            variant = *reinterpret_cast<u8*>(shaders + node.option);
    }

    if (g_CurrentVsShader_163F151D8 != shader)
    {
        g_CurrentVsShader_163F151D8 = shader;
        g_Context_14D3F7F10->methods->SetVsShader(g_Context_14D3F7F10, shader, nullptr, 0);
    }
    if (variant != g_ShaderVariant_14171A08A)
    {
        g_ShaderVariant_14171A08A = variant;
        g_ShaderVariantMask_14171AE78 = ~0ull;
    }
    if (Shader_SelectPS_1404189A0(0, 0, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
}

// @decomp va=0x14041eba0 symbol=DrawDownsample4x4_14041EBA0 status=cleaned name=DrawDownsample4x4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawDownsample4x4_14041EBA0(void*, void*, void*, DrawState* state)
{
    BindShaderPair();
    Shader_BindTextures_1404132D0(state->textureHandles, 1);
    return static_cast<u32>(state->combo);
}

// @decomp va=0x14041c3c0 symbol=DrawFourTextures_14041C3C0 status=cleaned name=DrawFourTextures subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawFourTextures_14041C3C0(void*, void*, void*, DrawState* state)
{
    Shader_BindTextures_1404132D0(state->textureHandles, 4);
    BindShaderPair();
    return static_cast<u32>(state->combo);
}

// @decomp va=0x14041f200 symbol=DrawDownsample_14041F200 status=cleaned name=DrawDownsample subsys=rendering
extern "C" DECOMP_NOINLINE u64 DrawDownsample_14041F200(void*, void*, void*, DrawState* state)
{
    BindShaderPair();
    Shader_BindTextures_1404132D0(state->textureHandles, 1);
    const u64 combo = state->combo;
    if (combo & 1)
    {
        g_PendingBuffer_14D403150 = g_ActiveBuffer_14D3F7F40;
        const u32 count = g_PendingCount_14D403210;
        g_PendingCount_14D403210 = count <= 1 ? 1 : count;
    }
    return combo;
}
