// Source Engine: Writes bounded-width bit values into a checked bit-stream writer.
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
}

// @decomp va=0x1401f9620 symbol=WriteCheckedBits_1401F9620 status=cleaned name=WriteCheckedBits subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteCheckedBits_1401F9620(BitWriter* writer, unsigned value, int bits)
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
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
