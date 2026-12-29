// Engine networking: updates historical snapshot entries from a message reader.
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

    FORCEINLINE u32 ReadBit()
    {
        u32 result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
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
extern "C" byte g_MessageReaderTable_141332668[];
struct Entry
{
    u64 key;
    int tick;
};

struct History
{
    byte pad[16];
    const char* name;
    int limit;
    int tick, baseTick, bits, count;
    Entry* entries;
    int active;
    byte pad2[12];
    int* buckets;
    u64 first, last;
    unsigned mask;
};

extern "C" void Host_Error_14022FAB0(const char* fmt, ...);

// @decomp va=0x14025b790 symbol=UpdateHistory_14025B790 status=cleaned name=UpdateHistory subsys=engine_core
extern "C" void UpdateHistory_14025B790(History* history, MessageReader* reader, int count)
{
    reader->vtable = g_MessageReaderTable_141332668;
    int index = -1;
    for (int i = 0; i < count; ++i)
    {
        ++index;
        if (!reader->ReadBit())
            index = reader->Read(history->bits);
        if (index < 0 || index >= history->limit)
            Host_Error_14022FAB0("Server sent bogus index %i for table %s\n", index, history->name);
        u64 key = ReadLong_14047A230(reader);
        history->entries[index].key = key;
        history->entries[index].tick = history->tick;
        history->count = history->count > index + 1 ? history->count : index + 1;
    }
}
