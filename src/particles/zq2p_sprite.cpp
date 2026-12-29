#include "tier0/platform.h"

namespace
{
struct View;
struct ParticleDefinition
{
    byte reserved[0x8c];
    u32 renderFlags;
    byte reserved90[0x116];
    bool disableFastPath;
};
struct ParticleCollection
{
    byte reserved[0x40];
    u32 flags;
    byte reserved44[0x18];
    int count;
    byte reserved60[0x20];
    float minLength, maxLength;
    byte reserved88[0x10];
    ParticleDefinition* definition;
    byte reservedA0[0x20];
    bool fastPath;
    int orientation;
    float coefficient, depthBias, minSize, maxSize;
    byte reservedD8[4];
    int blendMode;
    bool useDepth;
};
struct RenderSprites
{
    byte reserved[0x70];
    byte spriteConfig[0x50];
    int orientation;
    bool allowFastPath;
    float depthBias;
    byte reservedCC[4];
    float coefficient, minSize, maxSize;
    byte reservedDC[0xc];
    byte cullConfig[0xd];
    bool useDepth;
    int blendMode;
};
struct VertexData
{
    void* vertices;
    int handle;
};
struct RenderEntry
{
    void* collection;
    VertexData* data;
    u16 renderer, flags;
};
struct SpriteContext
{
    byte reserved[0x24];
    float maxLength, minLength;
    byte reserved2C[4];
    bool buildGeometry;
    byte reserved31[3];
    byte geometryState[0x14];
    u32 stride, vertsPerParticle;
};

struct ParticleQuery
{
    struct Methods
    {
        void* reserved[8];
        bool (*UseAlternatePath)(ParticleQuery*);
    }* methods;
};
struct ParticleSystem
{
    byte reserved[0x1a0];
    ParticleQuery* query;
};
struct ConVarValue
{
    byte reserved[0x6c];
    int enabled;
};
extern "C" ParticleSystem* g_ParticleSystem_14D4E6D68;
extern "C" ConVarValue* g_AllowFastPath_142348088;
extern "C" ConVarValue* g_EnableFastPath_142347FE8;
extern "C" bool CullSpriteTrail_140AF33D0(const void*, const ParticleCollection*, const View*);
extern "C" VertexData* (*g_Allocate_14C1DF350)(u32, byte);
extern "C" void BuildSpriteTrailGeometry_140AF2EA0(ParticleCollection*, SpriteContext*, const void*, void*, const View*);
}

// @decomp va=0x140af3e70 symbol=PrepareParticleSprites_140AF3E70 status=cleaned name=C_OP_RenderSprites::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool PrepareParticleSprites_140AF3E70(const RenderSprites* op, RenderEntry* entry,
    const View* view, ParticleCollection* collection, u32 flags, SpriteContext* context)
{
    if (CullSpriteTrail_140AF33D0(op->cullConfig, collection, view))
        return false;
    if (!(flags & collection->definition->renderFlags))
        return false;
    if (collection->count == 0)
        return false;

    auto* query = g_ParticleSystem_14D4E6D68->query;
    const bool alternate = query->methods->UseAlternatePath(query);
    const bool allowsFastPath = g_AllowFastPath_142348088->enabled ? true : !collection->definition->disableFastPath;
    const bool canUseFastPath = !(collection->flags & 0x3000000) && allowsFastPath;
    collection->fastPath = (g_EnableFastPath_142347FE8->enabled || op->allowFastPath) && canUseFastPath && !alternate;
    collection->orientation = op->orientation;
    collection->depthBias = op->depthBias;
    collection->coefficient = op->coefficient;
    collection->minSize = op->minSize;
    collection->maxSize = op->maxSize;
    collection->blendMode = op->blendMode;
    collection->useDepth = op->useDepth;

    entry->flags |= 2;
    entry->data = g_Allocate_14C1DF350(context->vertsPerParticle * context->stride * collection->count + 16, 0xf0);
    entry->data->vertices = entry->data + 1;
    entry->data->handle = -1;
    if (context->buildGeometry)
        BuildSpriteTrailGeometry_140AF2EA0(collection, context, op->spriteConfig, context->geometryState, view);

    collection->minLength = context->minLength;
    collection->maxLength = context->maxLength;
    return true;
}

