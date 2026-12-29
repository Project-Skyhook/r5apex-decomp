// Source Engine materialsystem: Modulate::CShader::Modulate implementation.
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
};
extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x1404216e0 symbol=Modulate_1404216E0 status=cleaned name=Modulate::CShader::Modulate subsys=rendering
extern "C" DECOMP_NOINLINE void Modulate_1404216E0(void*, const Parameters* params, DrawState* __restrict state)
{
    Texture* texture = params->texture;
    state->handle = texture->methods->GetHandle(texture, params->frame);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<Pair*>(mapped.data);
        union
        {
            Pair pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = params->transform[2];
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        reinterpret_cast<volatile u64*>(out)[3] = 0x3f800000ull;
        reinterpret_cast<volatile u32*>(out)[8] = 0;
    }
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
