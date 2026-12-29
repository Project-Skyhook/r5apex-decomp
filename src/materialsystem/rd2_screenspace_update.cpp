// Source Engine materialsystem: screenspace_general::CShader::UpdateScreenSpaceShader implementation.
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
    u32 rowPitch;
    u32 depthPitch;
};

struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, u32, u32, u32, MapData*);
        void (*Unmap)(Context*, void*, u32);
    }* methods;
};

struct DrawState
{
    u64 reserved;
    u64 flags;
    void* buffer;
    byte padding[96];
    u16 handles[4];
};

struct Parameters
{
    byte reserved[40];
    Texture* baseTexture;
    byte padding[24];
    u32 constants[20];
    byte padding2[8];
    Texture* textures[4];
    byte padding3[80];
    u32 textureFlags[4];
};

extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x1404235d0 symbol=UpdateScreenSpaceShader_1404235D0 status=cleaned name=screenspace_general::CShader::UpdateScreenSpaceShader subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateScreenSpaceShader_1404235D0(void*, const Parameters* params, DrawState* __restrict state)
{
    state->flags &= ~0xfull;
    for (size_t i = 0; i < 4; ++i)
    {
        Texture* texture = i == 0 ? params->baseTexture : params->textures[i];
        if (texture)
        {
            state->handles[i] = texture->methods->GetHandle(texture, 0);
            if (params->textureFlags[i])
                state->flags |= 1ull << i;
        }
        else
        {
            state->handles[i] = 0;
        }
    }
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u32*>(mapped.data);
        for (size_t index = 0; index < 20; ++index)
            out[index] = params->constants[index];
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
