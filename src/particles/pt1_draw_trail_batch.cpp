// Source Engine particles: C_OP_RenderSpritesTrail::vfunc_52 (RenderSpriteTrailBatch) implementation.
#include "tier0/platform.h"

namespace
{
struct RenderContext { void* view; };
struct TrailState
{
    byte reserved[0x40];
    void* material;
    u32 format;
    int handle;
};
struct ParticleDefinition
{
    byte reserved[0x328];
    size_t* offsets;
};
struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    ParticleDefinition* definition;
    byte reservedA0[0xc0];
    byte* storage;
};
struct RenderEntry
{
    ParticleCollection* collection;
    void* output;
    u16 renderer, group;
    u32 flags;
};

extern "C" void PrepareView_1403FB040(void*);
extern "C" void DrawTrailBatch_140AF6880(RenderEntry*, RenderEntry*, void*, u32, bool, RenderContext*);
}

// @decomp va=0x140af5cd0 symbol=RenderSpriteTrailBatch_140AF5CD0 status=cleaned name=C_OP_RenderSpritesTrail::vfunc_52 subsys=particles
extern "C" DECOMP_NOINLINE void RenderSpriteTrailBatch_140AF5CD0(void*, RenderEntry** current,
    RenderEntry* end, RenderContext* context)
{
    RenderEntry** output = current;
    PrepareView_1403FB040(context->view);
    RenderEntry* entry = *current;
    RenderEntry* first = entry;
    int vertexCount = 0;
    int batchCount = 0;
    void* material = nullptr;
    u32 format = 0;
    bool indexed = false;
    const u16 group = entry->group;
    do
    {
        const ParticleCollection* collection = entry->collection;
        const TrailState* state = reinterpret_cast<const TrailState*>(collection->storage +
            collection->definition->offsets[entry->renderer]);

        if (state->material != material || batchCount == 64)
        {
            if (vertexCount)
                DrawTrailBatch_140AF6880(first, entry, material, format, indexed, context);
            material = state->material;
            format = state->format;
            vertexCount = 0;
            indexed = false;
            batchCount = 0;
            first = entry;
        }

        indexed |= state->handle != -1;
        ++batchCount;
        ++entry;
        vertexCount += collection->count * 4;
    } while (entry != end && entry->group == group);

    if (vertexCount)
        DrawTrailBatch_140AF6880(first, entry, material, format, indexed, context);
    *output = entry;
}
