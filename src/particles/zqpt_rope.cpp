// Particles: dispatches rope rendering operator setup for C_OP_RenderRope.
#include "tier0/platform.h"

namespace
{
struct RopeDefinition
{
    u8 pad[0x328];
    size_t* contextOffsets;
};
struct Collection
{
    u8 pad[0x98];
    RopeDefinition* definition;
    u8 padA0[0xc0];
    u8* contexts;
    u8 pad168[0xc0];
    float* data[25];
    size_t stride[25];
};
struct Entry
{
    Collection* particles;
    void* data;
    u16 renderer;
};
struct Context
{
    u8 pad[0x30];
    u8 flags;
};
struct RenderRope
{
    u8 pad[0xb0];
    u8 params[0x3c];
    float scale;
    bool enabled;
};

struct Accessor
{
    Collection* particles;
    struct Stream
    {
        size_t step;
        float* base;
    } streams[13];

    FORCEINLINE void Set(int stream, Collection* source, int attr)
    {
        streams[stream].step = source->stride[attr] / 4;
        streams[stream].base = source->data[attr];
    }

    FORCEINLINE void Init(Collection* source)
    {
        Set(0, source, 0);
        Set(1, source, 4);
        Set(2, source, 12);
        Set(3, source, 6);
        Set(4, source, 23);
        Set(5, source, 8);
        Set(6, source, 9);
        Set(7, source, 13);
        Set(12, source, 7);
        Set(10, source, 3);
        Set(11, source, 21);
        Set(8, source, 16);
    }
};

static DECOMP_NOINLINE Accessor* CParticleAttrAccessor_InitFull(Accessor* accessor, Collection* source)
{
    accessor->Init(source);
    accessor->Set(9, source, 24);
    accessor->particles = source;
    return accessor;
}

static DECOMP_NOINLINE Accessor* CParticleAttrAccessor_InitBasic(Accessor* accessor, Collection* source)
{
    accessor->Init(source);
    accessor->streams[9].base = nullptr;
    accessor->streams[9].step = 0;
    accessor->particles = source;
    return accessor;
}

extern "C" void RenderRope_140B03B90(Entry*, u8*, bool, float, Context*, Accessor);
extern "C" void RenderRope_140B04880(Entry*, u8*, bool, float, Context*, Accessor);
extern "C" void RenderRope_140B053A0(Entry*, u8*, bool, float, Context*, Accessor);
extern "C" void RenderRope_140B05F00(Entry*, u8*, bool, float, Context*, Accessor);
}

// @decomp va=0x140af76e0 symbol=RenderRope_Dispatch_140AF76E0 status=cleaned name=C_OP_RenderRope::vfunc_51 subsys=particles
extern "C" DECOMP_NOINLINE void RenderRope_Dispatch_140AF76E0(RenderRope* self, Entry* entry)
{
    Collection* source = entry->particles;
    auto* context = reinterpret_cast<Context*>(source->contexts + source->definition->contextOffsets[entry->renderer]);
    u8 flags = context->flags;
    Accessor accessor;
    if ((flags & 0x30) == 0x30)
        RenderRope_140B03B90(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitFull(&accessor, source));
    else if (flags & 0x10)
        RenderRope_140B04880(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitBasic(&accessor, source));
    else if (flags & 0x20)
        RenderRope_140B053A0(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitFull(&accessor, source));
    else
        RenderRope_140B05F00(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitBasic(&accessor, source));
}

