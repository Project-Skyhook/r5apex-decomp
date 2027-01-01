#include "tier0/index_bits.h"
#include "tier0/platform.h"

// The caller provides room for 20 digits, six separators, and the terminator.
// @decomp va=0x1403c7df0 symbol=FormatCommaU64_1403C7DF0 status=cleaned name=FormatCommaU64 subsys=rendering
extern "C" DECOMP_NOINLINE void FormatCommaU64_1403C7DF0(char* buf, s32 unused, u64 value)
{
    (void)unused;
    u32 digits = 0;
    for (u64 t = value; t != 0; t /= 10)
        ++digits;
    u32 commas = 0;
    if (digits > 3)
        commas = (digits - 4) / 3 + 1;
    u32 width = digits + commas;
    u32 pos = 15 < width ? width : 15;
    buf[pos] = 0;
    u32 group = 0;
    while (pos != 0 && value != 0)
    {
        const u8 digit = static_cast<u8>(value % 10);
        const u32 next = pos - 1;
        buf[IndexOps::ThroughSimd(next)] = static_cast<char>('0' + digit);
        ++group;
        pos = IndexOps::ThroughSimd(next);
        value /= 10;
        if (group % 3 == 0 && value != 0)
            buf[--pos] = ',';
    }
    if (pos == 15)
    {
        buf[14] = '0';
        pos = 14;
    }
    while (pos != 0)
    {
        pos = IndexOps::ThroughSimd(pos) - 1;
        buf[pos] = ' ';
    }
}
