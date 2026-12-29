// Rendering: computes a 64-bit CRC over a byte buffer.
#include "tier0/platform.h"

extern "C" u64 g_CrcTable_14130e9c0[];
extern "C" u64 HashTail_140436180(const u8*, size_t, u64);

static FORCEINLINE size_t minsize(size_t a, size_t b) { return b < a ? b : a; }
static FORCEINLINE u64 CrcStep(u64 crc)
{
    const u64* t = g_CrcTable_14130e9c0;
    return t[0x700 + (crc >> 56)] ^
           t[0x600 + ((crc >> 48) & 255)] ^
           t[0x500 + ((crc >> 40) & 255)] ^
           t[0x400 + ((crc >> 32) & 255)] ^
           t[0x300 + ((crc >> 24) & 255)] ^
           t[0x200 + ((crc >> 16) & 255)] ^
           t[0x100 + ((crc >> 8) & 255)] ^
           t[crc & 255];
}

// @decomp va=0x1403ef520 symbol=Crc64_1403EF520 status=cleaned name=Crc64 subsys=rendering
extern "C" DECOMP_NOINLINE u64 Crc64_1403EF520(const u8* src, size_t count)
{
    size_t len = count;
    const u8* data = src;
    size_t prefix = minsize(-reinterpret_cast<size_t>(data) & 7, len);
    u64 crc = ~u64(0);
    if (prefix)
    {
        crc = HashTail_140436180(data, prefix, crc);
        data += prefix;
        len -= prefix;
    }
    while (len >= 8)
    {
        crc = CrcStep(crc) ^ *reinterpret_cast<const u64*>(data);
        data += 8;
        len -= 8;
    }
    if (len)
        crc = HashTail_140436180(data, len, crc);
    return CrcStep(crc);
}
