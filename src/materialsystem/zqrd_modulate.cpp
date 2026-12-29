#include <intrin.h>
// Source Engine materialsystem: sub_14041d4d0 implementation.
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
    byte reserved[8];
    u64 combo;
    void* buffer;
    byte reserved2[96];
    volatile u16 handle;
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
    int enabled;
};
extern "C" Context* volatile g_Context_14D3F7F10;
}

// @decomp va=0x14041d4d0 symbol=Modulate_14041D4D0 status=cleaned name=sub_14041d4d0 subsys=rendering
extern "C" DECOMP_NOINLINE void Modulate_14041D4D0(void*, const Parameters* params, DrawState* __restrict state)
{
    state->combo &= ~1ull;
    state->combo |= params->enabled != 0;
    Texture* texture = params->texture;
    state->handle = texture ? texture->methods->GetHandle(texture, params->frame) : 0;
    {

        MapData mapped;
        Context* ctx = g_Context_14D3F7F10;
        ctx->methods->Map(ctx, state->buffer, 0, 4, 0, &mapped);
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
    Context* ctx = g_Context_14D3F7F10;
    ctx->methods->Unmap(ctx, state->buffer, 0);
}



