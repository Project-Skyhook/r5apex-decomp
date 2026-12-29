// Source Engine networksystem: bf_write::WriteUBitLong implementation.
#include "tier0/platform.h"

struct BitWriter
{
    unsigned* data;
    int bytes, bits, position;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// @decomp va=0x1403380c0 symbol=BitWriter_WriteUBitLong_1403380C0 status=cleaned name=bf_write::WriteUBitLong subsys=network
extern "C" DECOMP_NOINLINE void BitWriter_WriteUBitLong_1403380C0(BitWriter* writer, unsigned value, int bits)
{
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;

    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }

    writer->position += bits;
}
