// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <string.h>

// --- Merged from ec3_pretty_memory_large.cpp ---
namespace src_u0 {
// Source Engine tier1: V_pretifymem implementation.

extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" size_t g_MemBufferIndex_16A289BB0;
extern "C" char g_MemBuffers_16A289FC0[8][64];

// @decomp va=0x14047cd00 symbol=V_pretifymem status=cleaned name=V_pretifymem subsys=engine_core
extern "C" DECOMP_NOINLINE char* V_pretifymem(float value, int decimals, bool binary)
{
    const float kb = binary ? 1024.f : 1000.f;
    const float mb = kb * kb;
    const float gb = mb * kb;
    const float tb = gb * kb;
    char* out = g_MemBuffers_16A289FC0[g_MemBufferIndex_16A289BB0];
    g_MemBufferIndex_16A289BB0 = (g_MemBufferIndex_16A289BB0 + 1) & 7;

    const char* unit;
    if (value > tb)
    {
        value /= tb;
        unit = binary ? "TiB" : "TB";
    }
    else if (value > gb)
    {
        value /= gb;
        unit = binary ? "GiB" : "GB";
    }
    else if (value > mb)
    {
        value /= mb;
        unit = binary ? "MiB" : "MB";
    }
    else if (value > kb)
    {
        value /= kb;
        unit = binary ? "KiB" : "KB";
    }
    else
        unit = "bytes";

    char text[64];
    if (float(fabs(double(value - int(value)))) < 0.00001)
        Format_14047CBE0(text, sizeof(text), "%i %s", int(value), unit);
    else
    {
        char fmt[32];
        Format_14047CBE0(fmt, sizeof(fmt), "%%.%if %s", decimals > 0 ? decimals : 0, unit);
        Format_14047CBE0(text, sizeof(text), fmt, value);
    }

    char* src = text;
    char* dst = out;
    char* dot = strstr(src, ".");
    if (!dot)
        dot = strstr(src, " ");
    ptrdiff_t pos = dot - src - 3;
    while (*src)
    {
        if (pos >= 0 && pos % 3 == 0 && dst != out)
            *dst++ = ',';
        *dst = *src++;
        --pos;
        ++dst;
    }
    *dst = 0;
    return out;
}
} // namespace src_u0

// --- Merged from ec3_read_normal_large.cpp ---
namespace src_u1 {
// Source Engine tier1: CBitRead__ReadBitNormal implementation.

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

// @decomp va=0x14047b6b0 symbol=BitRead_ReadNormal status=cleaned name=CBitRead__ReadBitNormal subsys=engine_core
extern "C" DECOMP_NOINLINE float BitRead_ReadNormal(BitReaderEC3* reader)
{
    int negative = reader->One();
    float value = reader->Read(11) * (1.f / 2047.f);
    return negative ? -value : value;
}
} // namespace src_u1
