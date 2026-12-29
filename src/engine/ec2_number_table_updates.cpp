// Source Engine engine: CNetworkU64Table::WriteNumberTableUpdates implementation.
#include <cstring>
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow;

    FORCEINLINE void WriteBit(bool bit)
    {
        if (position + 1 > bits)
            overflow = true;
        if (overflow)
            return;
        auto* target = reinterpret_cast<byte*>(data) + (position >> 3);
        unsigned mask = 1u << (position & 7);
        if (bit)
            *target |= mask;
        else
            *target &= ~mask;
        ++position;
    }
};

struct Entry
{
    u64 value;
    int tick;
};

struct NumberTable
{
    byte reserved0[0x10];
    const char* name;
    byte reserved1[12];
    int indexBits;
    int count;
    int capacity;
    const Entry* entries;
};

struct TraceChannel
{
    byte reserved[0x48750];
    int trace;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
extern "C" void WriteCheckedBits_1401F9620(BitWriter*, unsigned, int);
extern "C" void NetChannel_Trace_140306D70(TraceChannel*, int, const char*, ...);

static FORCEINLINE void WriteIndex(BitWriter* writer, unsigned value, int bits)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }

    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        unsigned& next = writer->data[word + 1];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}

// @decomp va=0x14025b580 symbol=WriteNumberTableUpdates_14025B580 status=cleaned name=CNetworkU64Table::WriteNumberTableUpdates subsys=engine_core
extern "C" DECOMP_NOINLINE int WriteNumberTableUpdates_14025B580(
    NumberTable* table, TraceChannel* channel, BitWriter* writer, int tick)
{
    int updated = 0;
    int previous = -1;
    int index = 0;
    ptrdiff_t remaining = table->count;
    if (remaining > 0)
    {
        do
        {
            const Entry& entry = table->entries[index];
            if (entry.tick > tick)
            {
                const u64 value = entry.value;
                unsigned words[2];
                memcpy(words, &value, sizeof(words));
                const int start = writer->position;
                if (index == previous + 1)
                    writer->WriteBit(true);
                else
                {
                    writer->WriteBit(false);
                    WriteIndex(writer, index, table->indexBits);
                }
                WriteCheckedBits_1401F9620(writer, static_cast<unsigned>(value), 32);
                WriteCheckedBits_1401F9620(writer, words[1], 32);
                ++updated;
                previous = index;
                if (channel && channel->trace)
                    NetChannel_Trace_140306D70(channel, writer->position - start, " [%s] %d:%llu ", table->name, index, value);
            }
            ++index;
        } while (--remaining != 0);
    }
    return updated;
}

