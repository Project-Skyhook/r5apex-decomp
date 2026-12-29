// @decomp-flags /volatile:iso
// Initialization and reset helpers for server record state blocks.
#include "tier0/platform.h"
#include <string.h>

#pragma pack(push, 4)
namespace
{
struct RecordData
{
    union
    {
        struct
        {
            int index;
            int reserved;
            u64* storage;
            u64 values[2];
            int flags;
            float scale;
            bool active;
        };
        u64 words[6];
    };
};

struct Record
{
    u64 fields[2];
    int mode;
    bool enabled;
    byte pad[19];
    RecordData data;
    int index;
    int reserved;
};

struct Sample
{
    u64 fields[3];
    bool active;
    byte pad[3];
};

struct ServerRecords
{
    Record records[9];
    u64 storage[6];
    RecordData data;
    int reserved;
    Sample samples[6];
    int pad;
    u64 last;
};
}
#pragma pack(pop)
static_assert(sizeof(ServerRecords) == 0x478, "Server records size");
static_assert(sizeof(Record) == 0x60, "Record stride");

// Keep the individual word clears separate from the ordered member writes.
template<bool initialize>
static FORCEINLINE void ResetRecord(Record& record)
{
    volatile Record& r = record;
    if (initialize)
    {
        r.data.index = -1;
        r.data.scale = 1.0f;
    }
    r.fields[0] = 0;
    memset(&record.data.words[0], 0, sizeof(u64));
    memset(&record.data.words[1], 0, sizeof(u64));
    memset(&record.data.words[2], 0, sizeof(u64));
    memset(&record.data.words[3], 0, sizeof(u64));
    memset(&record.data.words[4], 0, sizeof(u64));
    memset(&record.data.words[5], 0, sizeof(u64));
    r.data.scale = 1.0f;
    r.fields[1] = 0;
    r.mode = 9;
    r.enabled = false;
    r.index = -1;
}

static FORCEINLINE void ResetSample(volatile Sample& sample)
{
    sample.fields[0] = 0;
    sample.fields[1] = 0;
    sample.fields[2] = 0;
    sample.active = false;
}

static FORCEINLINE void ResetSamples(volatile ServerRecords& s)
{
    ResetSample(s.samples[0]);
    ResetSample(s.samples[1]);
    ResetSample(s.samples[2]);
    ResetSample(s.samples[3]);
    ResetSample(s.samples[4]);
    ResetSample(s.samples[5]);
}

// Local linkage lets MSVC preserve the state pointer across the reset call.
extern "C"
{
static void ServerRecords_Reset(ServerRecords* state);
}

// @decomp va=0x140d8eaf0 symbol=ServerRecords_Reset status=cleaned name=ServerRecords_Reset subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerRecords_Reset(ServerRecords* state)
{
    volatile ServerRecords& s = *state;
    memset(&state->data.words[0], 0, sizeof(u64));
    memset(&state->data.words[2], 0, sizeof(u64));
    memset(&state->data.words[3], 0, sizeof(u64));
    memset(&state->data.words[4], 0, sizeof(u64));
    memset(&state->data.words[5], 0, sizeof(u64));
    u64* storage = state->storage;
    s.data.storage = storage;
    s.data.scale = 1.0f;
    volatile u64* slots = storage;
    slots[0] = 0;
    slots[1] = 0;
    slots[2] = 0;
    slots[3] = 0;
    slots[4] = 0;
    slots[5] = 0;
    ResetRecord<false>(state->records[0]);
    ResetRecord<false>(state->records[1]);
    ResetRecord<false>(state->records[2]);
    ResetRecord<false>(state->records[3]);
    ResetRecord<false>(state->records[4]);
    ResetRecord<false>(state->records[5]);
    ResetRecord<false>(state->records[6]);
    ResetRecord<false>(state->records[7]);
    ResetRecord<false>(state->records[8]);
    ResetSamples(s);
    s.last = 0;
}

// @decomp va=0x140d8e640 symbol=ServerRecords_Init status=cleaned name=ServerRecords_Init subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerRecords* ServerRecords_Init(ServerRecords* state)
{
    volatile ServerRecords& s = *state;
    ResetRecord<true>(state->records[0]);
    ResetRecord<true>(state->records[1]);
    ResetRecord<true>(state->records[2]);
    ResetRecord<true>(state->records[3]);
    ResetRecord<true>(state->records[4]);
    ResetRecord<true>(state->records[5]);
    ResetRecord<true>(state->records[6]);
    ResetRecord<true>(state->records[7]);
    ResetRecord<true>(state->records[8]);
    s.data.index = -1;
    s.data.storage = nullptr;
    s.data.values[0] = 0;
    s.data.values[1] = 0;
    s.data.flags = 0;
    s.data.scale = 1.0f;
    s.data.active = false;
    ResetSamples(s);
    ServerRecords_Reset(state);
    return state;
}
