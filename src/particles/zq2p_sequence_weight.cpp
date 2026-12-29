// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace SequenceWeights
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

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

struct Tuple
{
    short sequence, weight;
    byte pad[20];
};
struct Entry
{
    int activity, first, count, total;
};
struct Bucket
{
    Entry* entries;
    byte pad[16];
    int count;
    int reserved;
};
struct Table
{
    Bucket* buckets;
    byte pad[16];
    int count;
    byte spare[6];
    bool useMask;
    unsigned mask;
};
struct ActivityMapping
{
    Tuple* tuples;
    byte pad[8];
    Table table;
};

extern "C" void* GetMapping_14033EC70(StudioHdr*);
// LTCG lookup stub models the registers used by the activity table search.
static DECOMP_NOINLINE unsigned Find_14033F6A0(Table* table, Entry* query)
{
    const int activity = query->activity;
    const unsigned value = static_cast<unsigned>(query->activity);
    const unsigned bucket = table->useMask ? value & table->mask : value % table->count;
    const Bucket& list = table->buckets[bucket];
    int n = list.count;
    int pos = 0;
    const Entry* p = list.entries;
    for (; pos < n; ++pos)
        if (p[pos].activity == activity)
            break;
    return pos == n ? ~0u : (bucket << 16) | pos;
}
extern "C" __declspec(dllexport) unsigned KeepActivityLookup(Table* table, Entry* query)
{
    return Find_14033F6A0(table, query);
}

static FORCEINLINE Tuple* Lookup(ActivityMapping* mapping, int activity, int* count)
{
    Entry query = { activity, 0, 0, 0 };
    unsigned handle = Find_14033F6A0(&mapping->table, &query);
    int bucket = handle >> 16;
    if (bucket < mapping->table.count)
    {
        u64 storage = ByteOffset(reinterpret_cast<u64>(mapping->table.buckets));
        u64 offset = ByteOffset(sizeof(Bucket) * _mm_cvtsi128_si32(_mm_cvtsi32_si128(bucket)));
        const Bucket& list = *reinterpret_cast<const Bucket*>(storage + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
        if (u16(handle) < list.count)
        {
            const Bucket& current = *reinterpret_cast<const Bucket*>(storage + ByteOffset(offset));
            const Entry& info = current.entries[u16(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)))];
            *count = info.count;
            return mapping->tuples + info.first;
        }
    }
    return nullptr;
}

// @decomp va=0x140b40940 symbol=FindSequenceWeight_140B40940 status=cleaned name=FindSequenceWeight subsys=particles
extern "C" DECOMP_NOINLINE int FindSequenceWeight_140B40940(StudioHdr* hdr, int activity, int sequence)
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

    if (!hdr->mapping)
        hdr->mapping = GetMapping_14033EC70(hdr);
    // Lookup writes the count only when the activity is present.
    int count;
    Tuple* tuples = Lookup(static_cast<ActivityMapping*>(hdr->mapping), activity, &count);
    for (int i = 0; i < count; ++i)
        if (tuples[i].sequence == sequence)
            return tuples[i].weight;
    return -1;
}
}
