// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace SequencePreference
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
extern "C" bool ModelMesh_EnsureCached(StudioHdr*);
extern "C" void SetActivity_140B40390(StudioHdr*, int);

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

extern "C" __declspec(noalias) unsigned Find_14033F6A0(Table*, Entry*);
static FORCEINLINE Tuple* Lookup(ActivityMapping* mapping, int activity, int* count, const volatile int* sequences, Entry& query)
{
    query.activity = activity;
    query.first = 0;
    query.count = 0;
    query.total = 0;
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
    *count = _mm_cvtsi128_si32(_mm_cvtsi32_si128(sequences[0]));
    return nullptr;
}

static DECOMP_NOINLINE Sequence* StudioHdr_GetAnimDesc(StudioHdr* model, int seq) { return model->Get(seq); }
extern "C" int U16GroupList_Score_140B40550(Tuple*, const u16*, int);
static DECOMP_NOINLINE bool Net_IsSlotValid(StudioHdr* model, int index)
{
    return model->Valid(index);
}

// @decomp va=0x140b41d00 symbol=PreferSequence_140B41D00 status=cleaned name=PreferSequence subsys=particles
extern "C" DECOMP_NOINLINE bool PreferSequence_140B41D00(StudioHdr* model, int first, int second, int activity, const u16* targets, int count)
{
    if (!model) return false;
    if (!ModelMesh_EnsureCached(model)) return false;
    if (second == -1) return false;
    if (first == -1)
        return true;
    if (!Net_IsSlotValid(model, first) || first == second)
        return false;

    int sequences[] = {first, second};
    auto* a = StudioHdr_GetAnimDesc(model, first);
    auto* b = StudioHdr_GetAnimDesc(model, second);
    if (!(a->flags & 0x1000))
        SetActivity_140B40390(model, first);
    if (!(b->flags & 0x1000))
        SetActivity_140B40390(model, second);
    if (a->id != activity)
        return true;

    union { Entry query; int scores[4]; };
    int groupCount;
    Tuple* groups = Lookup(static_cast<ActivityMapping*>(model->mapping), activity, &groupCount, sequences, query);
    for (int i = 0; i < 2; ++i)
    {
        int pos = 0;
        while (pos < groupCount && groups[pos].sequence != sequences[i])
            ++pos;
        scores[i] = U16GroupList_Score_140B40550(groups + pos, targets, count);
    }
    return scores[1] > scores[0];
}
}
