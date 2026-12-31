#include "tier0/pointer_bits.h"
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
extern "C" Context* g_Context_14D3F7F10;

struct RangeParameters
{
    byte reserved[40];
    Texture* texture;
    Pair transform[3];
    u32 exposure[2];
    float lower, upper;
};

struct RangeConstants
{
    u32 exposure[2];
    float scale;
    float offset;
};
}

// @decomp va=0x14041d890 symbol=UploadRange_14041D890 status=cleaned name=UploadRange subsys=rendering
extern "C" DECOMP_NOINLINE void UploadRange_14041D890(void*, const RangeParameters* params, DrawState* __restrict state)
{
    Texture* texture = params->texture;
    state->handle = texture->methods->GetHandle(texture, 0);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<RangeConstants*>(mapped.data);
        out->exposure[0] = params->exposure[1];
        out->exposure[1] = params->exposure[0];
        float offset = 0.0f;
        float scale;
        const float lower = params->lower;
        if (params->upper > 0 && params->upper > lower)
        {
            scale = 1.0f / (params->upper - lower);
            offset = -(scale * lower);
        }
        else
            scale = 1.0f;
        out->scale = scale;
        out->offset = offset;
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, PointerOps::ThroughSimd(state)->buffer, 0);
}
