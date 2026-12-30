#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<class T>
static FORCEINLINE void EscapeText(const T* src, T* dest, size_t capacity)
{
    size_t count = 0;
    T* out = dest;
    for (const T* p = src; *p; ++p)
    {
        T ch = *p;
        switch (ch)
        {
        case '\t':
            if (count >= capacity - 4)
                goto done;
            out[0] = ' ';
            out[1] = ' ';
            out[2] = ' ';
            out += 3;
            count += 3;
            *out = ' ';
            break;
        case '\r':
            --out;
            --count;
            break;
        case '%':
            if (count >= capacity - 2)
                goto done;
            *out++ = '%';
            ++count;
            *out = '%';
            break;
        case 96:
            *out = '\'';
            break;
        default:
            *out = ch;
            break;
        }
        ++out;
        ++count;
        if (count >= capacity - 1)
            goto done;
    }
    {
        size_t maxChars = _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity - 1));
        count = maxChars < count ? maxChars : count;
    }
done:
    dest[_mm_cvtsi128_si64(_mm_cvtsi64_si128(count))] = 0;
}
}

// @decomp va=0x140544580 symbol=Surface_EscapeTextA status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Surface_EscapeTextA(void*, const char* src, char* dest, size_t capacity)
{
    EscapeText(src, dest, capacity);
}
