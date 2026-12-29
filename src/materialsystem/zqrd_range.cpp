#include "tier0/platform.h"

namespace
{
struct DrawState
{
    byte reserved[8];
    u32 combo;
    u32 padding;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandle;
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

struct Pair { float x,y; };
struct Params { byte pad[104]; Pair start, span; };
struct Mapping { u64* data; u32 rowPitch,depthPitch; };
struct Owner { void* reserved; void* buffer; };
struct Entry { byte pad[78]; u16 sampler; byte rest[8]; };
extern "C" Entry** g_TexturePages_167200588;
extern "C" s16 g_TextureBase_141322F68;

struct Context
{
    struct Methods
    {
        void* reserved[9];
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[2];
        int (*Map)(Context*,void*,u32,u32,u32,Mapping*);
        void (*Unmap)(Context*,void*,u32);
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

// @decomp va=0x14041cb70 symbol=DrawWithRange_14041CB70 status=cleaned name=DrawWithRange subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawWithRange_14041CB70(Owner* owner, void*, Params** params, DrawState* state)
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
    if (Shader_SelectPS_1404189A0(0, 0, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    Mapping map;
    g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, owner->buffer, 0, 4, 0, &map);
    u64* data = map.data;
    union { Pair pair; u64 bits; } value;
    value.pair.x = p->start.x;
    value.pair.y = p->start.y;
    data[0] = value.bits;
    value.pair.x = p->span.x * 2;
    value.pair.y = p->span.y * 2;
    data[1] = value.bits;
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, owner->buffer, 0);
    void* buffers[2] = {state->constantBuffer, owner->buffer};
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 0, 2, buffers);
    u64 index = u32(s16(state->textureHandle) - g_TextureBase_141322F68);
    auto& sampler = g_TexturePages_167200588[index >> 7][index & 127].sampler;
    sampler &= 0xfb8f;
    sampler |= 0x380;
    Shader_BindTextures_1404132D0(&state->textureHandle, 1);
    return state->combo;
}
