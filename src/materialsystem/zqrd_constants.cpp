// Rendering: updates shader constants and active texture handles.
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
    u16 handle, secondHandle;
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
    Texture* secondTexture;
    u32 constants[7];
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

// @decomp va=0x14041ed80 symbol=UpdateShaderConstants_14041ED80 status=cleaned name=UpdateShaderConstants subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateShaderConstants_14041ED80(void*, const Parameters* params, DrawState* __restrict state)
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

    state->secondHandle = params->secondTexture->methods->GetHandle(params->secondTexture, 0);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        u32* constants = static_cast<u32*>(mapped.data);
        constants[1] = params->constants[1];
        constants[0] = params->constants[2];
        constants[2] = params->constants[5];
        constants[3] = params->constants[6];
        constants[4] = params->constants[3];
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
