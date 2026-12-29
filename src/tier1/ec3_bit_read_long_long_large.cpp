// Source Engine tier1: CBitRead__ReadLongLong implementation.
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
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

// @decomp va=0x14047a230 symbol=BitRead_ReadLongLong status=cleaned name=CBitRead__ReadLongLong subsys=engine_core
extern "C" DECOMP_NOINLINE s64 BitRead_ReadLongLong(BitReaderEC3* reader)
{
    union
    {
        u32 words[2];
        s64 value;
    } result;
    result.words[0] = reader->Read(32);
    result.words[1] = reader->Read(32);
    return result.value;
}
