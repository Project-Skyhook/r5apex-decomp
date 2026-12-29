// Source Engine materialsystem: FormatGroupedInteger implementation.
#include "tier0/platform.h"

extern "C" void ReverseBytes_1411592CC(char*, char*);

// @decomp va=0x140437180 symbol=FormatGroupedInteger_140437180 status=cleaned name=FormatGroupedInteger subsys=rendering
extern "C" DECOMP_NOINLINE char* FormatGroupedInteger_140437180(char* out, s64 value)
{
    *out = 0;
    u64 magnitude = value < 0 ? 0ull - static_cast<u64>(value) : value;
    int length;
    if (magnitude == 0)
    {
        *out = '0';
        length = 1;
    }
    else
    {
        int digits = 0;
        *out = static_cast<char>(magnitude % 10 + '0');
        magnitude /= 10;
        length = 1;
        if (magnitude)
        {
            char* cursor = out + 1;
            do
            {
                ++digits;
                if (digits % 3 == 0)
                {
                    ++length;
                    *cursor++ = ',';
                }
                ++length;
                *cursor++ = static_cast<char>(magnitude % 10 + '0');
                magnitude /= 10;
            } while (magnitude);
        }
    }
    if (value < 0)
        out[length++] = '-';
    char* end = out + length;
    ReverseBytes_1411592CC(out, end);
    *end = 0;
    return out;
}
