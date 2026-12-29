// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine particles: C_OP_RenderRope::vfunc_5 (InitParticleRopeContext) implementation.
#include "tier0/platform.h"
#include <cfloat>
#include <intrin.h>

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[6];
        int (*Width)(Material*);
        void* reserved38[15];
        bool (*UsesVertexLighting)(Material*);
        void* reservedB8[69];
        byte (*RopeFlags)(Material*);
    }* methods;
};

struct Definition
{
    byte reserved[0x30];
    Material* primary;
    byte reserved38[8];
    Material* fallback;
    byte reserved48[0x15f];
    bool requiresNormal, requiresTangent;
    byte reserved1A9[0x22f];
    byte flags;
};

struct ParticleCollection
{
    byte reserved[0x98];
    Definition* definition;
    byte reservedA0[0x660];
    u32 randomIndex;
    u32 seed;
};

struct RopeOperator
{
    struct Methods
    {
        void* reserved[20];
        bool (*UsesLighting)(RopeOperator*);
    }* methods;
    byte reserved08[0xa8];
    int subdivisions;
    byte reservedB4[4];
    float textureScale;
    byte reservedBC[0x28];
    float animationOffset, textureRate;
};

struct RopeContext
{
    int count;
    float minX, minY, minZ;
    int reserved10;
    byte reserved14[0x14];
    int previousSegment;
    float animationOffset;
    byte flags;
    byte reserved31[7];
};

extern "C" const float g_ParticleRandomTable_14131BD50[4096];
extern "C" const float g_One_1415BB7F4;
}

// @decomp va=0x140af6fc0 symbol=InitParticleRopeContext_140AF6FC0 status=cleaned name=C_OP_RenderRope::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void InitParticleRopeContext_140AF6FC0(RopeOperator* op, ParticleCollection* collection,
    RopeContext* context)
{
    auto& previousSegment = context->previousSegment;
    previousSegment = -1;
    auto& count = context->count;
    auto& minX = context->minX;
    count = 0;
    minX = FLT_MAX;
    context->minY = FLT_MAX;
    context->minZ = FLT_MAX;
    context->reserved10 = 0;
    auto* fraction = reinterpret_cast<float*>(reinterpret_cast<byte*>(context) + 0x38);
    for (int i = 0; i < op->subdivisions; ++i)
        *fraction++ = float(i) / float(op->subdivisions);

    const u32 index = collection->randomIndex;
    const float span = op->animationOffset - 0.0f;
    collection->randomIndex = index + 1;
    context->animationOffset = span * g_ParticleRandomTable_14131BD50[(collection->seed + index) & 4095] + 0.0f;

    Material* material = nullptr;
    float rate;
    Definition* definition = collection->definition;
    if (!(definition->flags & 2))
        rate = g_One_1415BB7F4;
    else
    {
        material = definition->primary;
        if (!material)
            material = definition->fallback;
        rate = g_One_1415BB7F4;
        if (material)
            rate /= material->methods->Width(material) * op->textureScale;
    }
    op->textureRate = rate;

    definition = collection->definition;
    byte flags = definition->requiresTangent || definition->requiresNormal ? 2 : 0;
    context->flags &= ~2;
    context->flags |= flags;
    flags = !op->methods->UsesLighting(op) && !material->methods->UsesVertexLighting(material) ? 4 : 0;
    context->flags &= ~4;
    context->flags |= flags;
    const byte materialFlags = material->methods->RopeFlags(material);
    context->flags &= ~8;
    context->flags |= (materialFlags & 1) << 3;
}
