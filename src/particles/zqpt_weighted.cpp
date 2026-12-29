// Particles/animation: selects a weighted sequence using the activity mapping.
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


extern "C" int CStudioHdr_GetSeqActivityInfo(StudioHdr*, int, int*);
extern "C" void* GetMapping_14033EC70(StudioHdr*);
extern "C" byte g_Stream_14241D000[];
extern "C" void* g_DefaultStream_14D415020;
extern "C" int SelectWeighted_140B40B50(void*, int, void*, void*, StudioHdr*, int, bool, const void*, int, int);

// @decomp va=0x140b405d0 symbol=SelectWeightedSequence_140B405D0 status=matched name=SelectWeightedSequence subsys=particles
extern "C" DECOMP_NOINLINE int SelectWeightedSequence_140B405D0(int seed, void* context, StudioHdr* hdr,
    int activity, bool option, const void* modifiers, int count, int current)
{
    if (!hdr)
        return -1;
    if (!SequencesAvailable_14033D9C0(hdr))
        return -1;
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

    if (hdr->Count() == 1)
        return CStudioHdr_GetSeqActivityInfo(hdr, 0, nullptr) == activity ? 0 : -1;
    void* stream = !seed ? g_DefaultStream_14D415020 : g_Stream_14241D000;
    if (!hdr->mapping)
        hdr->mapping = GetMapping_14033EC70(hdr);
    return SelectWeighted_140B40B50(hdr->mapping, seed, stream, context, hdr, activity, option, modifiers, count, current);
}
}
