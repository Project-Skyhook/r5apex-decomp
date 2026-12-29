// Source Engine materialsystem: ExposureAdaptation::CShader::ExposureAdaptation implementation.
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
    u32 exposure[5];
};
extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x140420d80 symbol=ExposureAdaptation_140420D80 status=cleaned name=ExposureAdaptation::CShader::ExposureAdaptation subsys=rendering
extern "C" DECOMP_NOINLINE void ExposureAdaptation_140420D80(void*, const Parameters* params, DrawState* __restrict state)
{
    Texture* texture = params->texture;
    state->handle = texture->methods->GetHandle(texture, 0);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u32*>(mapped.data);
        out[0] = params->exposure[0];
        out[1] = params->exposure[1];
        out[2] = params->exposure[2];
        out[3] = params->exposure[3];
        out[4] = params->exposure[4];
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
