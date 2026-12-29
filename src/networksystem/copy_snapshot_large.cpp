// Source Engine networksystem: copies entity state records into network snapshots.
#include "tier0/platform.h"
#include <string.h>

namespace SnapshotCopy
{
struct Entity
{
    byte data[24];
};

struct Frame
{
    byte pad[16];
    int count, fields, words, last;
    byte reserved[0x50c0 - 32];
    Entity entities[16384];
};

struct FieldSpan
{
    u32 count : 11;
    u32 offset : 21;
    int words;
};

struct FieldData
{
    FieldSpan spans[16384];
    u64* values;
};

struct WordData
{
    int offsets[16384];
    u32* values;
};

struct Snapshot
{
    void* owner;
    Frame* frame;
    FieldData* fields;
    WordData* words;
};
}
using namespace SnapshotCopy;

// @decomp va=0x14033ae10 symbol=CopySnapshotEntity_14033AE10 status=cleaned name=CopySnapshotEntity subsys=network
extern "C" DECOMP_NOINLINE void CopySnapshotEntity_14033AE10(void*, const Snapshot* src, Snapshot* dst, int from, int to, int* cursor)
{
    const FieldSpan& span = src->fields->spans[from];
    int count = span.count;
    unsigned start = span.offset;
    int words = span.words;
    s64 offset = dst->frame->fields;
    ++dst->frame->count;
    dst->frame->last = to;
    dst->frame->fields += count;
    dst->frame->words += words;
    dst->frame->entities[to] = src->frame->entities[from];
    dst->fields->spans[to].offset = offset;
    dst->fields->spans[to].count = count;
    dst->fields->spans[to].words = words;
    dst->words->offsets[to] = *cursor;
    int write = dst->words->offsets[to];
    int read = src->words->offsets[from];
    memcpy(dst->fields->values + offset, src->fields->values + start, count * sizeof(u64));
    memcpy(dst->words->values + write, src->words->values + read, words * 4);
    *cursor += words;
    int end = *cursor;
    dst->frame->words = end;
}
