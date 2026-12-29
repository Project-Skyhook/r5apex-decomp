// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstdarg>
#include <intrin.h>

// --- Merged from zqnt_format.cpp ---
namespace src_m0 {
// Network: V_vsnprintf-based text formatting helpers.

extern "C" int V_vsnprintf_CRT(char*, size_t, const char*, va_list);
extern "C" size_t TruncateUTF8_140437F50(char*, size_t);

template<size_t Capacity>
static __forceinline size_t FormatNetworkText(char* buffer, const char* format, va_list args)
{
    int count = V_vsnprintf_CRT(buffer, Capacity, format, args);
    if (count < 0 || static_cast<size_t>(count) >= Capacity)
    {
        buffer[Capacity - 1] = 0;
        return TruncateUTF8_140437F50(buffer, Capacity - 1);
    }
    return count;
}

// @decomp va=0x140330e00 symbol=FormatNetworkText_140330E00 status=cleaned name=FormatNetworkText_330E00 subsys=network
extern "C" DECOMP_NOINLINE size_t FormatNetworkText_140330E00(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    size_t length = FormatNetworkText<1024>(buffer, format, args);
    va_end(args);
    return length;
}

// @decomp va=0x14035d3e0 symbol=FormatNetworkText_14035D3E0 status=cleaned name=FormatNetworkText_35D3E0 subsys=network
extern "C" DECOMP_NOINLINE size_t FormatNetworkText_14035D3E0(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    size_t length = FormatNetworkText<256>(buffer, format, args);
    va_end(args);
    return length;
}
} // namespace src_m0

// --- Merged from zqnt_utf8.cpp ---
namespace src_m1 {
// Network: UTF-8 encoding helper.

// @decomp va=0x1402f3360 symbol=EncodeUtf8_1402F3360 status=cleaned name=EncodeUtf8 subsys=network
extern "C" DECOMP_NOINLINE int EncodeUtf8_1402F3360(unsigned codePoint, byte* output)
{
    if (codePoint <= 0x7f)
    {
        output[0] = static_cast<byte>(codePoint);
        return 1;
    }

    const byte tail = (codePoint & 0x3f) | 0x80;
    const unsigned next = codePoint >> 6;
    if (codePoint <= 0x7ff)
    {
        output[1] = tail;
        output[0] = static_cast<byte>(next | 0xc0);
        return 2;
    }

    const unsigned upper = codePoint >> 12;
    const byte middle = (next & 0x3f) | 0x80;
    if (codePoint <= 0xffff)
    {
        output[1] = middle;
        output[0] = static_cast<byte>(upper | 0xe0);
        output[2] = tail;
        return 3;
    }

    output[2] = middle;
    output[0] = static_cast<byte>((codePoint >> 18) | 0xf0);
    output[1] = (upper & 0x3f) | 0x80;
    output[3] = tail;
    return 4;
}
} // namespace src_m1
