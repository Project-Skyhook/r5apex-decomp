// Source Engine: Networked 64-bit integer property bitstream decoder with sign handling.

#include "tier0/platform.h"

namespace
{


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


    FORCEINLINE bool ReadOne()
    {
        unsigned result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result != 0;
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


struct Property
{
    int type, bits;
    byte reserved[0x50];
    byte flags;
};

union Integer64
{
    u64 value;
    struct
    {
        u32 low, high;
    };
};
}

// @decomp va=0x140218100 symbol=DecodeInteger64_140218100 status=cleaned name=DecodeInteger64_140218100 subsys=engine_core
extern "C" DECOMP_NOINLINE void DecodeInteger64_140218100(void*, Property* property, MessageReader* reader, Integer64* out)
{
    bool negative = false;
    u32 low, high;
    if (byte(~property->flags) & 1)
    {
        negative = reader->ReadOne();
        low = reader->Read(32);
        high = reader->Read(property->bits - 33);
    }
    else
    {
        low = reader->Read(32);
        high = reader->Read(property->bits - 32);
    }
    out->low = low;
    out->high = high;
    if (negative)
        out->value = -out->value;
}
