// Source Engine materialsystem: Logluminance::CShader::UpdateLogLuminanceShader implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};
struct MapData
{
    void* data;
    u32 rowPitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MapData*);
        void (*Unmap)(Context*, void*, unsigned);
    }* methods;
};
struct DrawState
{
    byte reserved[16];
    void* buffer;
    byte reserved2[96];
    u16 handle;
};
struct Pair
{
    float x, y;
};
struct Parameters
{
    byte reserved[24];
    int frame;
    byte padding[12];
    Texture* texture;
    Pair transform[3];
    u32 luminance;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[111];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
    }* methods;
};
struct TextureEntry
{
    byte reserved[24];
    void* view;
    byte padding[56];
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" s16 g_TexBase_141322F68;
extern "C" s16 g_CurTex_14D3F7F30;
extern "C" u16 g_FullFrameHandleBase_141322DF8;
extern "C" TextureEntry** g_TexturePages_167200588;
}

// @decomp va=0x1404213d0 symbol=UpdateLogLuminanceShader_1404213D0 status=cleaned name=Logluminance::CShader::UpdateLogLuminanceShader subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateLogLuminanceShader_1404213D0(void*, const Parameters* params, DrawState* __restrict state)
{
    const u64 relative = static_cast<u32>(g_CurTex_14D3F7F30 - g_TexBase_141322F68);
    if (g_TexturePages_167200588[relative >> 7][relative & 127].view &&
        params->texture == g_MaterialSystem_14D40B378->methods->FindTexture(g_MaterialSystem_14D40B378, "_rt_FullFrameFB", true))
    {
        state->handle = static_cast<u16>(g_FullFrameHandleBase_141322DF8 + 32);
    }
    else
    {
        Texture* texture = params->texture;
        state->handle = texture->methods->GetHandle(texture, 0);
    }

    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        *static_cast<u32*>(mapped.data) = params->luminance;
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
