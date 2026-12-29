// Particles/animation: resolves an activity index against StudioHdr sequences.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cstddef>

namespace ServerActivity
{
struct Sequence
{
    byte prefix[8];
    int nameOffset;
    int flags;
    int id;
    byte data[0xb0];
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
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" int g_ActivityVersion_141724334;
extern "C" int GetVersion_14033DF50(StudioHdr*);
extern "C" void SetVersion_14033E070(StudioHdr*, int);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" int GetSequenceCount_1401D1F60(StudioHdr*);
extern "C" void SetActivity_140B40390(StudioHdr*, int);
extern "C" void IndexEvents_140B401B0(Sequence*);
extern "C" void* GetMapping_14033EC70(StudioHdr*);

// @decomp va=0x140b41320 symbol=LookupActivity_140B41320 status=cleaned name=LookupActivity subsys=particles
extern "C" DECOMP_NOINLINE int LookupActivity_140B41320(StudioHdr* hdr, const char* name)
{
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
    if (!hdr->mapping)
        hdr->mapping = GetMapping_14033EC70(hdr);

    int count = hdr->Count();
    for (int i = 0; i < count; ++i)
    {
        if (!hdr->Valid(i))
            continue;
        Sequence* sequence = hdr->Get(i);
        if (!Compare_140466D30(reinterpret_cast<const char*>(sequence) + sequence->nameOffset, name))
            return sequence->id;
    }
    return -1;
}
}
