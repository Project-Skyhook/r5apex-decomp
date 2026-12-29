// Server world: reads animation layer sequence data from an entity studio header.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cstddef>
#include <intrin.h>

namespace ServerAnimation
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
    int order, state;
    float weight, cycle, previous;
    bool enabled;
    byte pad[3];
    float blend, duration, start;
    int reserved, modelIndex;
    byte gap[12];
    int sequence, padding, activity;
    float lastCycle, lastWeight, rate;
    bool looping;
    byte tail[7];
    int flags;
};

struct History
{
    byte reserved[0x1474];
    float weight[9], cycle[9], previous[9], blend[9], duration[9], start[9];
};

#pragma pack(push, 4)
struct Layer
{
    int order, slot;
    byte reserved[12];
    int flags;
    byte gap[12];
    History* history;
    byte pad[4];
};
#pragma pack(pop)

struct Entity
{
    byte pad[0xde];
    short modelIndex;
    byte gap[0xd08 - 0xe0];
    float pose[0xb4];
    StudioHdr* studio;
    byte tail[0x11fc - 0xfe0];
    Layer layerData[9];
    byte reserved[9];
    bool enabled[9];
    byte extra[0x13e4 - 0x13be];
    int sequence[9], state[9];
    float lastWeight[9], lastCycle[9], rate[9];
};
static_assert(offsetof(Entity, studio) == 0xfd8, "Studio header");
static_assert(offsetof(Entity, sequence) == 0x13e4, "Layer sequences");

struct Models
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" Models* models_14D4EC360;
extern "C" void LoadHeader_140B4F170(Entity*);
extern "C" float CycleRate_1401D6000(StudioHdr*, Sequence*, int, float*);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" Sequence* GetSequence_1401D1F80(StudioHdr*, int);

// The base animation uses the slot immediately before the overlays.
template<class T>
static FORCEINLINE T LayerValue(Entity* entity, ptrdiff_t offset, int index)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset + ptrdiff_t(index) * sizeof(T));
}

// @decomp va=0x140de4610 symbol=ReadAnimation_140DE4610 status=cleaned name=ReadAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadAnimation_140DE4610(Entity* entity, int index, Animation* out)
{
    s64 layerIndex = index != -1 ? index : 0;
    Layer& layer = entity->layerData[layerIndex];
    out->order = layer.order;
    out->previous = layer.history->previous[layer.slot];
    out->cycle = layer.history->cycle[layer.slot];
    out->enabled = LayerValue<bool>(entity, offsetof(Entity, enabled), index);
    out->flags = layer.flags;
    out->blend = layer.history->blend[layer.slot];
    out->weight = layer.history->weight[layer.slot];
    out->duration = layer.history->duration[layer.slot];
    out->start = layer.history->start[layer.slot];
    out->modelIndex = entity->modelIndex;
    out->sequence = LayerValue<int>(entity, offsetof(Entity, sequence), index);
    out->state = LayerValue<int>(entity, offsetof(Entity, state), index);
    out->lastCycle = LayerValue<float>(entity, offsetof(Entity, lastCycle), index);
    out->lastWeight = LayerValue<float>(entity, offsetof(Entity, lastWeight), index);
    out->rate = LayerValue<float>(entity, offsetof(Entity, rate), index);
    out->looping = false;
    out->activity = 0;
    if (!entity->studio && models_14D4EC360->GetModel(entity->modelIndex))
        LoadHeader_140B4F170(entity);
    StudioHdr* hdr = entity->studio;
    if (!hdr || !hdr->header)
        return;
    out->rate *= CycleRate_1401D6000(hdr, hdr->Get(out->sequence), out->sequence, entity->pose);
    index = out->sequence;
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

}
