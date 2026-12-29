// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cstddef>

// ---------------------------------------------------------------------------
// Source Engine client entities: GetBaseAnimation, GetLayerAnimation.
// ---------------------------------------------------------------------------

namespace ClientAnimation
{
struct Sequence
{
    byte prefix[12];
    int flags;
    byte padding[8];
    byte data[0xac];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
struct Animation
{
    int modelIndex;
    float* pose;
    int sequence;
    int state;
    int activity;
    float cycle;
    float weight;
    float rate;
    bool looping;
};
struct Single
{
    byte reserved[8];
    float weight, cycle, rate;
    byte pad[8];
    int sequence, state;
};
struct Layers
{
    byte reserved[0x14];
    float weight[9], cycle[9], rate[9];
    byte pad[0x24];
    int sequence[9];
};
struct Record
{
    byte reserved[0x60];
    int modelIndex;
    byte pad[0x1c];
    Single* animation;
    Layers* layers;
};
struct Entity
{
    byte reserved[0xa8];
    s16 modelIndex;
    byte pad[0xe8a];
    float pose[0x6b];
    StudioHdr* studio;
};
static_assert(offsetof(Entity, studio) == 0x10e0, "studio header");
extern "C" void LoadHeader_1407CA870(Entity*);
extern "C" float CycleRate_1401D6000(StudioHdr*, Sequence*, int, float*);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" Sequence* GetSequence_1401D1F80(StudioHdr*, int);

static FORCEINLINE void Update(Entity* entity, Record* record, Animation* out)
{
    if (entity->modelIndex != record->modelIndex)
        return;
    using GetModel = void* (*)(byte*);
    if (!entity->studio)
    {
        byte* renderable = reinterpret_cast<byte*>(entity) + 0x10;
        if ((*reinterpret_cast<GetModel**>(renderable))[11](renderable))
            LoadHeader_1407CA870(entity);
    }
    StudioHdr* hdr = entity->studio;
    if (!hdr)
        return;
    out->rate *= CycleRate_1401D6000(hdr, hdr->Get(out->sequence), out->sequence, out->pose);
    int index = out->sequence;
    int flags;
    if (SequencesAvailable_14033D9C0(hdr) && index >= 0 && index < hdr->Count())
        flags = GetSequence_1401D1F80(hdr, index)->flags;
    else
        flags = 0;
    if (flags & 1)
        out->looping = true;
    index = out->sequence;
    out->activity = index >= 0 && index < hdr->Count() ? hdr->Get(index)->activity : 0;
}

// @decomp va=0x1407bf950 symbol=GetBaseAnimation_1407BF950 status=cleaned name=GetBaseAnimation subsys=client_entities
extern "C" DECOMP_NOINLINE void GetBaseAnimation_1407BF950(Entity* entity, Record* record, Animation* out)
{
    out->modelIndex = record->modelIndex;
    out->pose = entity->pose;
    Single* data = record->animation;
    out->sequence = data->sequence;
    out->state = data->state;
    out->cycle = data->cycle;
    out->weight = data->weight;
    out->rate = data->rate;
    out->looping = false;
    out->activity = 0;
    Update(entity, record, out);
}

// @decomp va=0x1407bfb20 symbol=GetLayerAnimation_1407BFB20 status=cleaned name=GetLayerAnimation subsys=client_entities
extern "C" DECOMP_NOINLINE void GetLayerAnimation_1407BFB20(Entity* entity, Record* record, int index, Animation* out)
{
    out->modelIndex = record->modelIndex;
    out->pose = entity->pose;
    Layers* data = record->layers;
    out->sequence = data->sequence[index];
    out->state = 0;
    out->cycle = data->cycle[index];
    out->weight = data->weight[index];
    out->rate = data->rate[index];
    out->looping = false;
    out->activity = 0;
    Update(entity, record, out);
}
}
