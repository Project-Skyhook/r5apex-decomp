// Source Engine networksystem: CLC_VoiceData bitstream deserialization (ReadFromBuffer).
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

extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" u64 ReadLong_14047A230(MessageReader*);
static FORCEINLINE bool SkipBits(MessageReader* reader, s64 bits)
{
    return Seek_140479E60(reader, reader->Position() + bits);
}

struct CLC_VoiceData
{
    byte pad[32];
    int bits;
    MessageReader payload;
    byte reserved[32];
    u64 id;
};

// @decomp va=0x1403511b0 symbol=CLC_VoiceData_Read status=cleaned name=CLC_VoiceData::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_VoiceData_Read(CLC_VoiceData* msg, MessageReader* reader)
{
    msg->bits = reader->Read(16) * 8;
    msg->id = ReadLong_14047A230(reader);
    msg->payload = *reader;
    return SkipBits(reader, msg->bits);
}
