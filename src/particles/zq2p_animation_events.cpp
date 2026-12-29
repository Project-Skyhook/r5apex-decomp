// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace ServerAnimation
{
constexpr int NewEvent = 0x400;
constexpr int ServerEvent = 1;
constexpr int EventClient = 5000;
constexpr int Indexed = 0x2000;
constexpr int Looping = 1;

struct StudioEvent
{
    float cycle;
    union { int legacy; struct { u16 clientId, id; }; };
    int type;
    char options[256];
    int nameOffset;
    int Event() const { return type & NewEvent ? id : legacy; }
};

struct AnimEvent
{
    union { int legacy; struct { u16 clientId, id; }; };
    const char* options;
    float cycle, eventTime;
    int type;
    void* source;
};

struct Sequence
{
    byte prefix[12];
    int flags;
    byte padding[8];
    int count, eventOffset;
    byte data[0xb0];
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

    Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
struct Globals { byte reserved[16]; float curtime; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void IndexEvents_140B401B0(Sequence*);

// @decomp va=0x140b41750 symbol=GetAnimationEvent_140B41750 status=cleaned name=GetAnimationEvent subsys=particles
extern "C" DECOMP_NOINLINE int GetAnimationEvent_140B41750(StudioHdr* hdr, int sequence, AnimEvent* out, float start, float end, int index)
{
    if (sequence >= hdr->Count() || !out)
        return 0;
    Sequence* desc = hdr->Get(sequence);
    if (!desc->count || index >= desc->count)
        return 0;
    if (!(desc->flags & Indexed))
        IndexEvents_140B401B0(desc);
    StudioEvent* events = reinterpret_cast<StudioEvent*>(reinterpret_cast<byte*>(desc) + desc->eventOffset);
    if (index >= desc->count)
        return 0;
    byte* cursor = reinterpret_cast<byte*>(&events[index].type);
    for (; index < desc->count; ++index, cursor += sizeof(StudioEvent))
    {
        if (*reinterpret_cast<int*>(cursor) & NewEvent)
        {
            if (!(*reinterpret_cast<int*>(cursor) & ServerEvent))
                continue;
        }
        else if (*reinterpret_cast<int*>(cursor - 4) >= EventClient)
            continue;

        const float cycle = *reinterpret_cast<float*>(cursor - 8);
        bool overlap = false;
        if (cycle >= start && cycle < end)
            overlap = true;
        else if ((desc->flags & Looping) && end < start)
        {
            if (cycle >= start || cycle < end)
                overlap = true;
        }
        if (overlap)
        {
            out->source = nullptr;
            out->cycle = events[index].cycle;
            out->eventTime = g_Globals_14D4EC368->curtime;
            out->type = events[index].type;
            int id = events[index].Event();
            if (out->type & NewEvent)
                out->id = u16(id);
            else
                out->legacy = id;
            out->options = events[index].options;
            return index + 1;
        }
    }
    return 0;
}
}
