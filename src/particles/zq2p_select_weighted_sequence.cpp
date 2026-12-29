// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <climits>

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
