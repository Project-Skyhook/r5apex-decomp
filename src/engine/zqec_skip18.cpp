// Engine networking: advances a message reader past an encoded float value.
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


extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" float ReadCoordMP_14047AE60(MessageReader*);
extern "C" float ReadCellCoord_14047B0F0(MessageReader*, int, int);
static FORCEINLINE void Skip(MessageReader* reader, s64 bits)
{
    Seek_140479E60(reader, reader->Position() + bits);
}

struct Property
{
    int type;
    int bits;
    byte pad[80];
    unsigned flags;
};

// @decomp va=0x140216d80 symbol=SkipFloat_140216D80 status=cleaned name=SkipFloat subsys=engine_core
extern "C" void SkipFloat_140216D80(Property* prop, MessageReader* reader)
{
    unsigned flags = prop->flags;
    if (flags & 512)
    {
        if (reader->ReadBit())
        {
            int bits = prop->bits / 4;
            s64 position = reader->Position();
            Seek_140479E60(reader, position + unsigned(bits + 1));
        }
        else
            Skip(reader, prop->bits);
    }
    else if (flags & 2)
    {
        int mode = reader->Read(2);
        if (mode)
        {
            int bits = 1;
            if (mode & 1) bits += 16;
            if (mode & 2) bits += 5;
            Skip(reader, bits);
        }
    }
    else if (flags & 4096)
        ReadCoordMP_14047AE60(reader);
    else if (flags & 4)
        Skip(reader, 32);
    else if (flags & 32)
        Skip(reader, 12);
    else if (flags & 8192)
        ReadCellCoord_14047B0F0(reader, prop->bits, 0);
    else if (flags & 16384)
        ReadCellCoord_14047B0F0(reader, prop->bits, 1);
    else if (flags & 32768)
        ReadCellCoord_14047B0F0(reader, prop->bits, 2);
    else
        Skip(reader, prop->bits);
}
