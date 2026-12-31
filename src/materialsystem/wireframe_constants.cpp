#include "materialsystem/mapped_buffer.h"
#include <intrin.h>

using namespace RenderDevice;

namespace
{
struct ShaderTexture {
    struct Methods {
        void* slots[43];
        u16 (*GetHandle)(ShaderTexture*, s32);
    }* methods;
};

struct FloatPair {
    float x;
    float y;
};

struct WireParams {
    u8 pad00[0x18];
    s32 frame;
    u8 pad1c[0x0c];
    ShaderTexture* tex;
    FloatPair pairs[3];
    u8 pad48[0x14];
    float alpha;
    u32 pad60;
    float fogStart;
    float fogEnd;
    u8 pad6c[0x10];
    s32 blendFlagA;
    s32 blendFlagB;
    s32 modeA;
    s32 modeB;
};

struct WireState {
    u8 pad00[0x08];
    u64 flags;
    void* buffer;
    u8 pad18[0x60];
    u16 handle;
};
}

// @decomp va=0x14041bde0 name=UpdateWireframe subsys=rendering status=cleaned symbol=UpdateWireframe_14041BDE0
extern "C" DECOMP_NOINLINE void UpdateWireframe_14041BDE0(void*, const WireParams* params, WireState* state) {
    ShaderTexture* tex = params->tex;
    state->handle = tex ? tex->methods->GetHandle(tex, params->frame) : 0;
    _ReadWriteBarrier();
    u64 flags = state->flags;
    if ((flags & 0x5au) != 0) {
        MapData mapped;
        g_DeviceContext_14D3F7F10->methods->Map(g_DeviceContext_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        u8* out = static_cast<u8*>(mapped.data);
        union {
            FloatPair pair;
            u64 bits;
        } packed;
        packed.pair = params->pairs[0];
        *reinterpret_cast<volatile u64*>(out + 0x00) = packed.bits;
        packed.pair = params->pairs[1];
        *reinterpret_cast<volatile u64*>(out + 0x08) = packed.bits;
        byte alphaFlag = static_cast<byte>(flags >> 3);
        _ReadBarrier();
        packed.pair = params->pairs[2];
        *reinterpret_cast<volatile u64*>(out + 0x10) = packed.bits;
        *reinterpret_cast<volatile float*>(out + 0x18) = (alphaFlag & 1) ? params->alpha : 1.0f;
        float fogEnd = params->fogEnd;
        float fogStart = params->fogStart;
        *reinterpret_cast<volatile float*>(out + 0x1c) = fogStart;
        *reinterpret_cast<volatile float*>(out + 0x20) = (fogStart < fogEnd) ? (1.0f / (fogEnd - fogStart)) : 1.0f;
        u32 bits = params->blendFlagB ? 0x4000u : (params->blendFlagA ? 0x2000u : 0u);
        void* buffer = state->buffer;
        *reinterpret_cast<volatile u32*>(out + 0x2c) = bits;
        *reinterpret_cast<volatile s32*>(out + 0x24) = params->modeA;
        *reinterpret_cast<volatile s32*>(out + 0x28) = params->modeB;
        g_DeviceContext_14D3F7F10->methods->Unmap(g_DeviceContext_14D3F7F10, buffer, 0);
    }
}

namespace
{
struct ShaderDrawState
{
    byte reserved[16];
    void* buffer;
    byte reserved2[96];
    u16 handles[4];
};
struct ShaderParameters
{
    byte reserved[24];
    int frame;
    byte padding[12];
    ShaderTexture* texture;
    FloatPair transform[3];
    ShaderTexture* extra[3];
    u32 settings[10];
};
}

// @decomp va=0x14041ce10 symbol=Shader_UpdateTextures status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_UpdateTextures(void*, const ShaderParameters* params, ShaderDrawState* __restrict state)
{
    auto* texture = params->texture;
    u16 handle = texture->methods->GetHandle(texture, 0);
    texture = params->extra[0];
    state->handles[0] = handle;
    handle = texture ? texture->methods->GetHandle(texture, 0) : 0;
    texture = params->extra[1];
    state->handles[1] = handle;
    handle = texture ? texture->methods->GetHandle(texture, 0) : 0;
    texture = params->extra[2];
    state->handles[2] = handle;
    state->handles[3] = texture ? texture->methods->GetHandle(texture, 0) : 0;
    {
        MapData mapped;
        g_DeviceContext_14D3F7F10->methods->Map(g_DeviceContext_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u32*>(mapped.data);
        out[0] = params->settings[0];
        out[1] = params->settings[1];
        out[2] = params->settings[9];
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + 4), _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(params->settings + 5))));
    }
    return g_DeviceContext_14D3F7F10->methods->Unmap(g_DeviceContext_14D3F7F10, state->buffer, 0);
}
