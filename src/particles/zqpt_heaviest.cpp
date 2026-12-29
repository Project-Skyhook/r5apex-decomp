// Particles/animation: chooses the heaviest sequence for an activity.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cstdlib>

namespace ServerActivity
{
struct Sequence
{
    byte prefix[8];
    int nameOffset;
    int flags;
    int id;
    int weight;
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
    byte data[0x840];
    void* mapping;

    FORCEINLINE bool Valid(int index) const
    {
        if (index < 0)
            return false;
        if (!model)
            return index < header->count;
        if (index >= model->count)
            return false;
        return model->sequences[index].sequence != nullptr;
    }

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
extern "C" int g_ActivityVersion_141724334;
extern "C" int GetVersion_14033DF50(StudioHdr*);
extern "C" void SetVersion_14033E070(StudioHdr*, int);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" int GetSequenceCount_1401D1F60(StudioHdr*);
extern "C" void SetActivity_140B40390(StudioHdr*, int);
extern "C" void IndexEvents_140B401B0(Sequence*);

// @decomp va=0x140b41100 symbol=SelectHeaviestSequence_140B41100 status=matched name=SelectHeaviestSequence subsys=particles
extern "C" DECOMP_NOINLINE int SelectHeaviestSequence_140B41100(StudioHdr* hdr, int activity)
{
    if (!hdr)
        return 0;
    if (GetVersion_14033DF50(hdr) < g_ActivityVersion_141724334 && SequencesAvailable_14033D9C0(hdr))
    {
        for (int i = 0; i < GetSequenceCount_1401D1F60(hdr); ++i)
        {
            if (!hdr->Valid(i))
                continue;
            SetActivity_140B40390(hdr, i);
            IndexEvents_140B401B0(hdr->Get(i));
        }
        SetVersion_14033E070(hdr, g_ActivityVersion_141724334);
    }

    int maxWeight = 0;
    int best = -1;
    for (int i = 0; i < GetSequenceCount_1401D1F60(hdr); ++i)
    {
        if (!hdr->Valid(i))
            continue;
        int id, weight;
        if (SequencesAvailable_14033D9C0(hdr))
        {
            Sequence* seq = hdr->Get(i);
            if (!(seq->flags & 0x1000))
                SetActivity_140B40390(hdr, i);
            id = seq->id;
            weight = seq->weight;
        }
        else
        {
            id = 0;
            weight = 0;
        }
        if (id == activity && abs(weight) > maxWeight)
        {
            maxWeight = abs(weight);
            best = i;
        }
    }
    return best;
}
}
