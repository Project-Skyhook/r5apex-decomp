// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteUnsigned(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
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
    writer->pos += bits;
}
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    WriteUnsigned(writer, value, bits);
}

#include <cstring>

// @decomp va=0x14046d130 symbol=WriteBits_14046D130 status=cleaned name=sub_14046d130 subsys=engine_core
extern "C" DECOMP_NOINLINE bool WriteBits_14046D130(Writer* writer, const void* data, s64 bitCount)
{
    if (writer->pos + bitCount > writer->bits)
    {
        writer->overflow = true;
        return false;
    }
    int remaining = int(bitCount);
    const byte* src = static_cast<const byte*>(data);
    while ((uintptr_t(src) & 3) && remaining >= 8)
    {
        WriteUnsigned(writer, *src++, 8);
        remaining -= 8;
    }

    if (remaining >= 32)
    {
        if (!(writer->pos & 7))
        {
            unsigned* start = writer->data;
            int bytes = remaining >> 3;
            int bulk = bytes * 8;
            memcpy(reinterpret_cast<byte*>(start) + (writer->pos >> 3), src, bytes);
            src += bytes;
            remaining -= bulk;
            writer->pos += bulk;
        }
        else
        {
            unsigned offset = writer->pos & 31;
            unsigned word = writer->pos >> 5;
            int available = 32 - offset;
            int stop = _mm_cvtsi128_si32(_mm_cvtsi32_si128(available + 32));
            unsigned pending = writer->data[word] & g_WriteMasks_14D40D6A0[offset][32];
            while (remaining >= stop)
            {
                unsigned val = *reinterpret_cast<const unsigned*>(src);
                writer->data[word++] = pending | (val << offset);
                pending = val >> available;
                writer->pos += 32;
                src += 4;
                remaining -= 32;
            }
            writer->data[word] = pending;
            if (remaining >= 32)
            {
                WriteCheckedBits_1401F9620(writer, *reinterpret_cast<const unsigned*>(src), 32);
                src += 4;
                remaining -= 32;
            }
        }
    }
    while (remaining >= 8)
    {
        WriteUnsigned(writer, *src++, 8);
        remaining -= 8;
    }
    if (remaining)
        WriteCheckedBits_1401F9620(writer, *src, remaining);
    return !writer->overflow;
}
