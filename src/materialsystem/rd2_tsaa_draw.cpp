// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine materialsystem: TSAA::CShader::DrawTemporalAntialiasing implementation.
#include "tier0/platform.h"

namespace
{
struct TemporalParameters
{
    byte reserved[100];
    int halfResolution;
};
struct TemporalState
{
    byte reserved[8];
    u32 combo;
    byte padding[108];
    void* textureState;
};
struct ShaderState { void* unused; void* buffer; };
struct JitterSettings
{
    byte reserved[104];
    union { float value; u32 bits; };
};
struct MapData { void* data; u32 rowPitch, depthPitch; };
struct TextureState
{
    u16 handles[6];
    u32 first, second;
    float previousX, previousY;
};
struct Pair { float x, y; };
struct Constants
{
    u32 first, second;
    u32 settings[6];
    float inverseSetting;
    u32 trailingSettings[2];
    u32 reserved;
    float deltaX, deltaY;
    u64 jitter;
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
        void* slots12[2];
        int (*Map)(Context*, void*, u32, u32, u32, MapData*);
        void (*Unmap)(Context*, void*, u32);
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
extern "C" unsigned g_Width_14D3FC818, g_Height_14D3FC81C;
extern "C" float g_ViewportX_14D3FC808, g_ViewportY_14D3FC80C;
extern "C" float g_JitterX_14198A040, g_JitterY_14198A044;
extern "C" JitterSettings* g_TsaaSetting_141F06708;
extern "C" JitterSettings* g_TsaaSetting_141F067A8;
extern "C" JitterSettings* g_TsaaSetting_141F06848;
extern "C" JitterSettings* g_TsaaSetting_141F068E8;
extern "C" JitterSettings* g_TsaaSetting_141F06988;
extern "C" JitterSettings* g_TsaaSetting_141F06A28;
extern "C" JitterSettings* g_TsaaSetting_141F06AC8;
extern "C" JitterSettings* g_TsaaSetting_141F06B68;
extern "C" JitterSettings* g_TsaaSetting_141F06C08;
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

// @decomp va=0x140424b20 symbol=DrawTemporalAntialiasing_140424B20 status=cleaned name=TSAA::CShader::DrawTemporalAntialiasing subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawTemporalAntialiasing_140424B20(ShaderState* owner, int, const TemporalParameters* const* params, TemporalState* state)
{
    const unsigned width = g_Width_14D3FC818;
    const unsigned height = g_Height_14D3FC81C;
    const auto* settings = *params;
    auto* textures = static_cast<TextureState*>(state->textureState);
    float jitterX = g_JitterX_14198A040;
    float jitterY = g_JitterY_14198A044;
    const bool halfResolution = settings->halfResolution != 0;
    const float pixelWidth = static_cast<float>(static_cast<s64>(width));
    const float pixelHeight = static_cast<float>(static_cast<s64>(height));
    const float viewportX = g_ViewportX_14D3FC808 / pixelWidth;
    const float viewportY = g_ViewportY_14D3FC80C / pixelHeight;
    if (halfResolution)
    {
        jitterX = jitterX * 0.5f - 0.5f / static_cast<float>(static_cast<s64>(width * 2));
        jitterY = jitterY * 0.5f - 0.5f / static_cast<float>(static_cast<s64>(height * 2));
    }
    else
    {
        jitterX -= 0.5f / pixelWidth;
        jitterY -= 0.5f / pixelHeight;
    }

    MapData mapped;
    g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, owner->buffer, 0, 4, 0, &mapped);
    auto* constants = static_cast<Constants*>(mapped.data);
    const int permutation = g_TsaaSetting_141F06708->value != 1.0f ||
                            g_TsaaSetting_141F067A8->value != 1.0f ||
                            g_TsaaSetting_141F06AC8->value != -1.0f ||
                            g_TsaaSetting_141F06C08->value != 1.0f ||
                            g_TsaaSetting_141F06B68->value != 0.0f;
    constants->settings[0] = g_TsaaSetting_141F06988->bits;
    constants->settings[1] = g_TsaaSetting_141F06708->bits;
    constants->settings[2] = g_TsaaSetting_141F067A8->bits;
    constants->settings[3] = g_TsaaSetting_141F06AC8->bits;
    constants->settings[4] = g_TsaaSetting_141F06C08->bits;
    constants->settings[5] = g_TsaaSetting_141F068E8->bits;
    constants->inverseSetting = 1.0f / g_TsaaSetting_141F06A28->value;
    constants->trailingSettings[0] = g_TsaaSetting_141F06848->bits;
    constants->trailingSettings[1] = g_TsaaSetting_141F06B68->bits;
    constants->first = textures->first;
    constants->second = textures->second;
    constants->deltaX = textures->previousX / viewportX;
    union { Pair pair; u64 bits; } jitter;
    const float previousY = textures->previousY;
    jitter.pair.x = jitterX;
    jitter.pair.y = jitterY;
    static_cast<volatile Constants*>(constants)->jitter = jitter.bits;
    constants->deltaY = previousY / viewportY;
    textures->previousX = viewportX;
    textures->previousY = viewportY;
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, owner->buffer, 0);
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
    if (Shader_SelectPS_1404189A0(0, permutation, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 1, 1, &owner->buffer);
    Shader_BindTextures_1404132D0(textures->handles, 6);
    return state->combo;
}
