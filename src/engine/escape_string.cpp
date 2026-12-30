#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<int Capacity>
FORCEINLINE char* EscapeString(char* output, const char* input)
{
    char* end = output + (Capacity - 1);
    char* dest = output;
    while (*input)
    {
        if (*input == '\\' || *input == '"')
        {
            if (dest >= end - 1)
                break;
            *dest++ = '\\';
        }
        else if (*input == '\r')
        {
            if (dest >= end - 1)
                break;
            dest[0] = '\\';
            dest[1] = 'r';
            dest += 2;
            _ReadWriteBarrier();
            ++input;
            continue;
        }
        else if (*input == '\n')
        {
            if (dest >= end - 1)
                break;
            dest[0] = '\\';
            dest[1] = 'n';
            dest += 2;
            ++input;
            continue;
        }
        else
        {
            if (dest == end)
                break;
        }
        *dest++ = *input;
        ++input;
    }
    *dest = 0;
    return output;
}
}

// @decomp va=0x1402690c0 symbol=Engine_EscapeString256 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE char* Engine_EscapeString256(char* output, const char* input)
{
    return EscapeString<256>(output, input);
}

// @decomp va=0x1408ff9a0 symbol=Client_EscapeString512 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE char* Client_EscapeString512(char* output, const char* input)
{
    return EscapeString<512>(output, input);
}
