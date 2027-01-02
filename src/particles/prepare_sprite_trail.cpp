#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderTrailOperator
{
    byte reserved[0x70];
    byte spriteConfig[0x68];
    byte cullConfig[8];
};
struct TrailRenderData
{
    void* vertices;
    int handle;
};
struct RenderEntry
{
    byte reserved[8];
    TrailRenderData* data;
    u16 renderer, flags;
};
struct TrailContext
{
    byte reserved[0x24];
    float maxLength, minLength;
    byte reserved2C[4];
    bool buildGeometry;
    byte reserved31[7];
    byte geometryState[0x10];
    u32 stride, vertexStart;
};
struct ParticleDefinition
{
    byte reserved[0x40];
    void* material;
    byte reserved48[0x44];
    u32 renderFlags;
    byte reserved90[0x348];
    byte flags;
};
struct ParticleCollection
{
    byte reserved[0x5c];
    u32 count;
    byte reserved60[0x20];
    float minLength, maxLength;
    byte reserved88[0x10];
    ParticleDefinition* definition;
};
extern "C" bool CullSpriteTrail_140AF33D0(const void* config, const ParticleCollection*, const void* view);
extern "C" TrailRenderData* (*g_AllocParticleData_14C1DF350)(u32, byte);
extern "C" volatile long g_TrailVertexCount_1694B44C0;
extern "C" volatile long g_TrailBatchCount_1694B44C4;
extern "C" void BuildSpriteTrailGeometry_140AF2EA0(ParticleCollection*, TrailContext*, const void*, void*, const void*);
}

// @decomp va=0x140af6510 symbol=PrepareSpriteTrail_140AF6510 status=cleaned name=C_OP_RenderSpritesTrail::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool PrepareSpriteTrail_140AF6510(const RenderTrailOperator* op,
    RenderEntry* entry, const void* view, ParticleCollection* collection, u32 flags, TrailContext* context)
{
    if (CullSpriteTrail_140AF33D0(op->cullConfig, collection, view))
        return false;
    if (!(collection->definition->renderFlags & flags))
        return false;

    entry->flags |= 3;
    const u32 count = collection->count;
    entry->data = g_AllocParticleData_14C1DF350(IndexOps::ThroughSimd((context->stride * count) << 2) + 16, 0xf1);
    entry->data->vertices = entry->data + 1;
    entry->data->handle = -1;

    const ParticleDefinition* definition = collection->definition;
    if ((definition->flags & 2) && definition->material)
    {
        context->vertexStart = _InterlockedExchangeAdd(&g_TrailVertexCount_1694B44C0, count * 4);
        _InterlockedIncrement(&g_TrailBatchCount_1694B44C4);
    }
    if (context->buildGeometry)
        BuildSpriteTrailGeometry_140AF2EA0(collection, context, op->spriteConfig, context->geometryState, view);

    collection->minLength = context->minLength;
    collection->maxLength = context->maxLength;
    return true;
}
