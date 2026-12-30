#pragma once
#include "tier0/platform.h"

namespace StudioAnimation
{
struct Sequence
{
    byte pad[0xc4];
    int group;
    byte tail[8];
};
struct SequenceRef
{
    void* model;
    Sequence* sequence;
    u64 reserved;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* entries;
    byte pad[16];
    int count;
};
struct StudioHeader
{
    byte pad[0xc0];
    int count;
    int offset;
};
struct Model
{
    void* methods;
    StudioHeader* header;
    VirtualModel* alternate;
};

static FORCEINLINE int SequenceGroup(Model* model, int index)
{
    if (index >= 0)
    {
        auto* alt = model->alternate;
        int count = !alt ? model->header->count : alt->count;
        if (index < count)
        {
            Sequence* result;
            if (!alt)
            {
                auto* hdr = model->header;
                int local = u32(index) < u32(hdr->count) ? index : 0;
                auto* list = reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(hdr) + hdr->offset);
                result = list + local;
            }
            else
                result = alt->entries[index].sequence;
            return result->group;
        }
    }
    return 0;
}
}
