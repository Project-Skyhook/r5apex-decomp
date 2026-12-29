// @decomp-ltcg
// Write a packed snapshot value using the property's coordinate or normal encoding.
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    byte *data;
    int bytes, bits, position;
    bool overflow;

    FORCEINLINE void Put(int value)
    {
        if (value)
            data[s64(position) >> 3] |= 1 << (position & 7);
        else
            data[s64(position) >> 3] &= ~(1 << (position & 7));
        ++position;
    }
};
extern "C" void BitWriter_WriteUBitLong_1403380C0(BitWriter *, unsigned, int);
static DECOMP_NOINLINE void WriteOneBit_1401F95E0(BitWriter *out, unsigned value)
{
    out->Put(value);
}
extern "C" int WriteDelta_140338160(BitWriter *, const unsigned *, const unsigned *, int, int);
}

extern "C" __declspec(dllexport) void WriteSnapshotBit(BitWriter *out, unsigned value)
{
    WriteOneBit_1401F95E0(out, value);
}

// @decomp va=0x140338260 symbol=WritePackedValue_140338260 status=cleaned name=WritePackedValue subsys=network
extern "C" DECOMP_NOINLINE int WritePackedValue_140338260(BitWriter *out, const unsigned *src,
    const unsigned *base, int flags, int bits)
{
    if (flags & 512)
        return WriteDelta_140338160(out, src, base, flags, bits);
    unsigned value = *src;
    if (flags & 2)
    {
        unsigned whole = (value >> 8) & 0x7fffff;
        unsigned fraction = byte(value);
        out->Put(whole);
        out->Put(fraction);
        if (whole || fraction)
        {
            out->Put(value & 0x80000000);
            if (whole)
                BitWriter_WriteUBitLong_1403380C0(out, whole - 1, 16);
            if (fraction)
                BitWriter_WriteUBitLong_1403380C0(out, fraction, 5);
        }
    }
    else if (flags & 4)
    {
        unsigned small = value & 0x40000000;
        unsigned whole = value & 0x7fffff;
        out->Put(small);
        out->Put(whole);
        if (whole)
        {
            if (out->position + 1 > out->bits)
                out->overflow = true;
            else if (!out->overflow)
                out->Put(value & 0x80000000);
            if (small)
                BitWriter_WriteUBitLong_1403380C0(out, whole - 1, 11);
            else
                BitWriter_WriteUBitLong_1403380C0(out, whole - 1, 16);
        }
    }
    else if (flags & 8)
        BitWriter_WriteUBitLong_1403380C0(out, value, 32);
    else if (flags & 16)
    {
        WriteOneBit_1401F95E0(out, value & 0x80000000);
        BitWriter_WriteUBitLong_1403380C0(out, value & 0x7fffffff, 11);
    }
    else if (flags & 32)
    {
        BitWriter_WriteUBitLong_1403380C0(out, value >> 5, bits);
        BitWriter_WriteUBitLong_1403380C0(out, value & 31, 5);
    }
    else if (flags & 64)
        goto normal;
    else if ((signed char)flags < 0)
    {
        BitWriter_WriteUBitLong_1403380C0(out, value >> 3, bits);
        BitWriter_WriteUBitLong_1403380C0(out, value & 7, 3);
    }
    else
normal:
        BitWriter_WriteUBitLong_1403380C0(out, value, bits);
    return 1;
}
