// @decomp-flags /fp:strict
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct DrawState
{
    byte reserved[8];
    u32 combo;
    u32 padding;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandle[2];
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

struct Pair { float x, y; };
struct Texture
{
    struct Methods
    {
        void* slots[3];
        int (*Width)(Texture*);
        int (*Height)(Texture*);
    }* methods;
};
struct Params
{
    byte pad[40];
    Texture* texture;
    byte more[32];
    int mode;
    byte pad2[12];
    int option;
};
struct Constants { u64 scale; float dx, dy; };
extern "C" float g_ScaleX_14198A040, g_ScaleY_14198A044;
extern "C" byte g_Mode_167171C4B;
struct Mapping { Constants* data; u32 rowPitch, depthPitch; };
struct Owner { void* reserved; void* buffer; };
struct Context
{
    struct Methods
    {
        void* reserved[9];
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[2];
        int (*Map)(Context*, void*, u32, u32, u32, Mapping*);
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
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

// @decomp va=0x14041ee80 symbol=DrawWithTexelSize_14041EE80 status=cleaned name=DrawWithTexelSize subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawWithTexelSize_14041EE80(Owner* owner, void*, Params** params, DrawState* state)
{
    Params* p = *params;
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
    int permutation = (g_Mode_167171C4B * 6 + p->mode) * 3 + p->option;
    if (Shader_SelectPS_1404189A0(0, permutation, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    float x = g_ScaleX_14198A040, y = g_ScaleY_14198A044;
    const int width = p->texture->methods->Width(p->texture);
    const float horizontal = 0.5f / width;
    x -= horizontal;
    const int height = p->texture->methods->Height(p->texture);
    const float vertical = 0.5f / height;
    y -= vertical;

    Mapping map;
    g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, owner->buffer, 0, 4, 0, &map);
    Constants* data = map.data;
    const Pair scale = { x, y };
    memcpy(&data->scale, &scale, sizeof(scale));
    data->dx = 1.0f / p->texture->methods->Width(p->texture);
    data->dy = 1.0f / p->texture->methods->Height(p->texture);
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, owner->buffer, 0);
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 0, 1, &state->constantBuffer);
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 1, 1, &owner->buffer);
    Shader_BindTextures_1404132D0(state->textureHandle, 2);
    return state->combo;
}
