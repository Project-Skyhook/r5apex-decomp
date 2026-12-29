// Network: V_vsnprintf-based text formatting helpers.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <cstdarg>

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
