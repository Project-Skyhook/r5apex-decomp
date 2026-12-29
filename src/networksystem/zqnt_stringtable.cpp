// Network: deserializes an SVC_CreateStringTable message from a bitstream reader.
// @decomp-ltcg
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    byte pad[8];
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

    FORCEINLINE int One()
    {
        int result = word & 1;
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


extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}

}
extern "C" char Seek_140479E60(MessageReader*, s64);

struct CreateStringTable
{
    byte header[32];
    char* name;
    int maximum, entries;
    bool fixed;
    int userBytes, userBits, flags, bits;
    MessageReader payload;
    byte reserved[32];
    bool compressed;
    char storage[256];
};

// @decomp va=0x140359af0 symbol=CreateStringTable_Read_140359AF0 status=cleaned name=SVC_CreateStringTable::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CreateStringTable_Read_140359AF0(CreateStringTable* msg, MessageReader* reader)
{
    msg->name = msg->storage;
    BitRead_ReadString(reader, msg->storage, 256, false, nullptr);
    msg->maximum = reader->Read(16);
    int width = 0;
    for (unsigned n = msg->maximum; n >>= 1;)
        ++width;
    msg->entries = reader->Read(width + 1);
    msg->bits = reader->Read(22);
    msg->fixed = reader->One() != 0;
    if (msg->fixed)
    {
        msg->userBytes = reader->Read(12);
        msg->userBits = reader->Read(4);
    }
    else
    {
        msg->userBytes = 0;
        msg->userBits = 0;
    }
    msg->compressed = reader->One() != 0;
    msg->flags = reader->Read(2);
    s64 bits = static_cast<volatile CreateStringTable*>(msg)->bits;
    msg->payload = *reader;
    return Seek_140479E60(reader, reader->Position() + bits) != 0;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadTableName(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
