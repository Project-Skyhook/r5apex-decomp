#include "particle_streams.h"

using namespace ParticleStreams;

namespace
{
struct SpriteOperator
{
    byte reserved00[0xb8];
    float streamScale;
    byte reservedBC[4];
    int renderMode;
};
struct SpriteContext
{
    void* view;
};
struct SortKey;
extern "C" const SortKey* CollectParticleSortKeys_140B07460(Collection*, const void*, bool, byte, bool, int*, void*, SortKey*);
extern "C" void RenderSpriteGroups_140AFCEC0(int, void*, void*, State*, void*, const SortKey*, int, void*);
extern "C" void RenderSpriteGroups_140AFD5A0(SpriteOperator*, void*, void*, State*, void*, const SortKey*, int, void*);

static DECOMP_NOINLINE void ParticleStreams_Init_140AF3740(State* self, Collection* source, bool sorted,
    float x, float y, void* first, void* second)
{
    ParticleStreams::Initialize(self, source, sorted, x, y, first, second);
}
}

// @decomp va=0x140af5870 symbol=RenderParticleSpriteGroups_140AF5870 status=cleaned name=C_OP_RenderSprites::vfunc_22 subsys=particles
extern "C" DECOMP_NOINLINE void RenderParticleSpriteGroups_140AF5870(SpriteOperator* op, bool sorted, SpriteContext* context,
    Collection* collection, void* sortParameters, void* builder, void* renderState)
{
    if (collection->definition->suppressSprites)
        return;

    State streams;
    int count;
    switch (op->renderMode)
    {
    case 1:
    {
        ParticleStreams_Init_140AF3740(&streams, collection, sorted, op->streamScale, 0.0f, collection->streamMaterial, nullptr);
        const SortKey* keys = CollectParticleSortKeys_140B07460(collection, context->view, sorted, 0, true,
            &count, sortParameters, nullptr);
        if (count)
            RenderSpriteGroups_140AFCEC0(count, builder, renderState, &streams, context->view, keys, count, nullptr);
        break;
    }
    case 2:
    {
        ParticleStreams_Init_140AF3740(&streams, collection, sorted, op->streamScale, 0.0f, collection->streamMaterial, nullptr);
        const SortKey* keys = CollectParticleSortKeys_140B07460(collection, context->view, sorted, 0, true,
            &count, sortParameters, nullptr);
        if (count)
            RenderSpriteGroups_140AFD5A0(op, builder, renderState, &streams, context->view, keys, count, nullptr);
        break;
    }
    }
}
