// @decomp-ltcg
#include "message_checked_bits.h"

namespace
{
using namespace NetMessageWriter;
static FORCEINLINE void WriteOneBit(Writer* writer, byte value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (!writer->overflow)
    {
        s64 bit = writer->position;
        auto* base = reinterpret_cast<byte*>(writer->data);
        byte& target = base[bit >> 3];
        if (value)
            target |= 1u << (bit & 7);
        else
            target &= ~(1u << (bit & 7));
        ++writer->position;
    }
}
}

namespace NetMessageWriter
{
// @decomp va=0x14046d090 symbol=WriteSigned_14046D090 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void WriteSigned_14046D090(Writer* writer, int value, int bits)
{
    if (value < 0)
    {
        WriteCheckedBits_1401F9620(writer, unsigned(value) + 0x80000000u, bits - 1);
        WriteOneBit(writer, true);
    }
    else
    {
        WriteCheckedBits_1401F9620(writer, value, bits - 1);
        WriteOneBit(writer, false);
    }
}
}
