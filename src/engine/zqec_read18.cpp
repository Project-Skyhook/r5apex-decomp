// Engine networking: reads historical snapshot entries from a message reader.
#include <string.h>
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


extern "C" u64 ReadLong_14047A230(MessageReader*);
extern "C" byte g_MessageReaderTable_141332628[];
struct Entry
{
    u64 key;
    int tick;
};

struct History
{
    byte pad[28];
    int tick, baseTick, reserved, count;
    Entry* entries;
    int active;
    byte pad2[12];
    int* buckets;
    u64 first, last;
    unsigned mask;
};

// @decomp va=0x14025ba40 symbol=ReadHistory_14025BA40 status=cleaned name=ReadHistory subsys=engine_core
extern "C" bool ReadHistory_14025BA40(History* history, MessageReader* reader)
{
    history->count = 0;
    history->baseTick = history->tick;
    if (history->active)
    {
        history->active = 0;
        memset(history->buckets, -1, (history->mask + 1) * sizeof(int));
        history->first = 0;
        history->last = 0;
    }
    reader->vtable = g_MessageReaderTable_141332628;
    int count = reader->Read(16);
    for (int i = 0; i < count; ++i)
    {
        history->entries[i].key = ReadLong_14047A230(reader);
        history->entries[i].tick = history->tick;
    }
    return true;
}
