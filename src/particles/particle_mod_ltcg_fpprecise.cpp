// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <climits>

// --- Merged from zq2p_prefer_sequence.cpp ---
namespace src_m0 {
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
} // namespace src_m0

// --- Merged from zq2p_select_weighted_sequence.cpp ---
namespace src_m1 {
namespace WeightedSequence
{
static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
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

struct U16Group { u16 id; bool flag; byte pad; };
struct Tuple
{
    short sequence, weight;
    byte pad[4];
    U16Group* items;
    int count;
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
    Header* header;
    VirtualModel* model;
};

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
extern "C" __declspec(dllexport) unsigned KeepWeightedLookup(Table* table, Entry* query)
{
    return Find_14033F6A0(table, query);
}

static DECOMP_NOINLINE s32 U16GroupList_Score_140B40550(
    Tuple* self, const u16* targets, s32 targetCount)
{
    s32 score = self->count;
    for (s32 i = 0; i < self->count; ++i)
    {
        U16Group& grp = self->items[i];
        if (grp.flag)
        {
            bool found = false;
            for (s32 j = 0; j < targetCount; ++j)
            {
                if (grp.id == targets[j])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                continue;
            score -= 1001;
        }
        else
        {
            bool found = false;
            for (s32 j = 0; j < targetCount; ++j)
            {
                if (grp.id == targets[j])
                {
                    found = true;
                    break;
                }
            }
            if (found)
                continue;
            score -= 1001;
        }
    }
    return score;
}


extern "C" ActivityMapping g_Empty_1634F4390;
extern "C" int g_Mismatch_16981D020;
extern "C" void RefreshMapping_14033EC00(ActivityMapping*, StudioHdr*);
extern "C" int PickWeight_140B40460(int, void*, void*, int);

// @decomp va=0x140b40b50 symbol=SelectWeightedSequence_140B40B50 status=cleaned name=SelectWeightedSequence subsys=particles
extern "C" DECOMP_NOINLINE int SelectWeightedSequence_140B40B50(ActivityMapping* self, int mode, void* state,
    void* context, StudioHdr* header, int activity, bool useGroups, const u16* targets, int targetCount, int current)
{
    if (current >= 0)
    {
        const Sequence* seq = header->Get(current);
        if (seq->id == activity && seq->weight < 0)
            return current;
    }
    if (self != &g_Empty_1634F4390 && (self->header != header->header || self->model != header->model))
    {
        if (g_Mismatch_16981D020 < 1)
            ++g_Mismatch_16981D020;
        RefreshMapping_14033EC00(self, header);
    }
    Tuple* tuples = self->tuples;
    if (!tuples)
        return -1;
    Entry query = {activity, 0, 0, 0};
    Table& table = self->table;
    unsigned handle = Find_14033F6A0(&table, &query);
    int bucket = handle >> 16;
    if (bucket >= table.count)
        return -1;
    u64 offset = sizeof(Bucket) * Index(bucket);
    u64 storage = reinterpret_cast<u64>(const_cast<Bucket* volatile&>(table.buckets));
    const Bucket& list = *reinterpret_cast<const Bucket*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(storage)) + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
    if (u16(handle) >= list.count)
        return -1;
    const Bucket& group = *reinterpret_cast<const Bucket*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(storage)) + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
    const Entry& info = group.entries[u16(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)))];
    if (useGroups)
    {
        // Each valid activity maps to at least one sequence.
        Tuple* choices[64];
        int best = INT_MIN;
        int count = 0;
        int total = 0;
        for (s64 i = 0; i < info.count; ++i)
        {
            Tuple* tuple = tuples + info.first + i;
            int score = U16GroupList_Score_140B40550(tuple, targets, targetCount);
            if (score > best)
            {
                choices[0] = tuple;
                total = tuple->weight;
                count = 1;
                best = score;
            }
            else if (score == best && s64(count) < 64)
            {
                choices[count] = tuple;
                ++count;
                total += tuple->weight;
            }
        }
        if (total > 0)
        {
            int choice = PickWeight_140B40460(mode, state, context, total);
            for (int i = 0; i < count; ++i)
            {
                choice -= choices[i]->weight;
                if (choice < 0)
                    return choices[i]->sequence;
            }
        }
        return choices[0]->sequence;
    }
    if (info.total <= 0)
        return tuples[info.first].sequence;
    int choice = PickWeight_140B40460(mode, state, context, info.total);
    Tuple* tuple = self->tuples + info.first;
    Tuple* end = tuple + info.count;
    while (choice >= tuple->weight && tuple < end)
    {
        choice -= tuple->weight;
        ++tuple;
    }
    return tuple->sequence;
}
}
} // namespace src_m1

// --- Merged from zq2p_sequence_weight.cpp ---
namespace src_m2 {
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
} // namespace src_m2
