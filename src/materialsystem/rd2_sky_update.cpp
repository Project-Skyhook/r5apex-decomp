// Source Engine materialsystem: Sky::CShader::UpdateSkyShader implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[3];
        int (*GetWidth)(Texture*);
        int (*GetHeight)(Texture*);
        void* slots5[18];
        unsigned (*GetFormat)(Texture*);
        void* slots24[19];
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
    u64 reserved;
    u64 flags;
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
    byte reserved[8];
    float color[3];
    byte padding[28];
    Pair transform[3];
    Texture* baseTexture;
    Texture* hdrTexture;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" u16 g_TextureHandleBase_141322DF8;
}

// @decomp va=0x140423bb0 symbol=UpdateSkyShader_140423BB0 status=cleaned name=Sky::CShader::UpdateSkyShader subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateSkyShader_140423BB0(void*, const Parameters* params, DrawState* __restrict state)
{
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u64*>(mapped.data);
        float width = 0.0f;
        float scale = 1.0f;
        float height = 0.0f;
        float offsetX = 0.0f;
        float offsetY = 0.0f;

        if (state->flags & 1)
        {
            Texture* texture = params->hdrTexture;
            state->handle = texture->methods->GetHandle(texture, 0);
            width = static_cast<float>(params->hdrTexture->methods->GetWidth(params->hdrTexture));
            height = static_cast<float>(params->hdrTexture->methods->GetHeight(params->hdrTexture));
            scale = 8.0f;
            offsetX = -0.5f / width;
            offsetY = -0.5f / height;
        }
        else if (params->baseTexture)
        {
            Texture* texture = params->baseTexture;
            state->handle = texture->methods->GetHandle(texture, 0);
            switch (params->baseTexture->methods->GetFormat(params->baseTexture))
            {
                case 24:
                case 25:
                    scale = 16.0f;
                    break;
            }
        }
        else
        {
            state->handle = static_cast<u16>(g_TextureHandleBase_141322DF8 + 2);
        }

        union
        {
            Pair pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = {params->transform[2].x + offsetX, params->transform[2].y + offsetY};
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        packed.pair = {width, height};
        reinterpret_cast<volatile u64*>(out)[3] = packed.bits;

        struct Color
        {
            float r, g, b;
        };
        *reinterpret_cast<Color*>(out + 4) = {
            scale * params->color[0], scale * params->color[1], scale * params->color[2]
        };
        reinterpret_cast<u32*>(out)[11] = 0;
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
