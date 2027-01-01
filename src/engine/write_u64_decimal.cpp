#include "tier0/index_bits.h"
#include "tier0/platform.h"

extern "C" const char g_DigitPairs_141325FA0[200];

// Write decimal digits without a terminator and return the next free byte.
// @decomp va=0x1401f36e0 size=1353 symbol=WriteU64_1401F36E0 status=cleaned name=WriteU64 subsys=engine_core
extern "C" DECOMP_NOINLINE char* WriteU64_1401F36E0(u64 value, char* buffer)
{
    constexpr u64 Ten8 = 100'000'000;
    constexpr u64 Ten16 = Ten8 * Ten8;
    const char* digits = g_DigitPairs_141325FA0;
    if (value < Ten8)
    {
        const u32 number = u32(value);
        if (number < 10000)
        {
            const u32 pair1 = (number / 100) * 2;
            const u32 pair2 = (number % 100) * 2;
            if (number >= 1000)
                *buffer++ = digits[pair1];
            if (number >= 100)
                *buffer++ = digits[pair1 + 1];
            if (number >= 10)
                *buffer++ = digits[pair2];
            *buffer++ = digits[pair2 + 1];
        }
        else
        {
            const u32 smallValue = number;
            const u32 smallFirstChunk = smallValue / 10000;
            const u32 smallLastChunk = smallValue % 10000;
            const u32 smallFirst = (smallFirstChunk / 100) * 2;
            const u32 smallSecond = (smallFirstChunk % 100) * 2;
            const u32 smallThird = (smallLastChunk / 100) * 2;
            const u32 smallFourth = (smallLastChunk % 100) * 2;
            if (value >= 10000000)
                *buffer++ = digits[smallFirst];
            if (value >= 1000000)
                *buffer++ = digits[smallFirst + 1];
            if (value >= 100000)
                *buffer++ = digits[smallSecond];
            buffer[0] = digits[smallSecond + 1];
            buffer[1] = digits[smallThird];
            buffer[2] = digits[smallThird + 1];
            buffer[3] = digits[smallFourth];
            buffer[4] = digits[smallFourth + 1];
            return buffer + 5;
        }
        return buffer;
    }
    else if (value < Ten16)
    {
        const u32 leadingValue = u32(value / Ten8);
        const u32 trailingValue = u32(value) - leadingValue * u32(Ten8);
        const u32 leadingFirstChunk = leadingValue / 10000;
        const u32 leadingLastChunk = leadingValue % 10000;
        const u32 leadingFirst = (leadingFirstChunk / 100) * 2;
        const u32 leadingSecond = (leadingFirstChunk % 100) * 2;
        const u32 leadingThird = (leadingLastChunk / 100) * 2;
        const u32 leadingFourth = (leadingLastChunk % 100) * 2;
        const u32 trailingFirstChunk = trailingValue / 10000;
        const u32 trailingLastChunk = trailingValue % 10000;
        const u32 trailingFirst = (trailingFirstChunk / 100) * 2;
        const u32 trailingSecond = (trailingFirstChunk % 100) * 2;
        const u32 trailingThird = (trailingLastChunk / 100) * 2;
        const u32 trailingFourth = (trailingLastChunk % 100) * 2;
        if (value >= 1000000000000000)
            *buffer++ = digits[leadingFirst];
        if (value >= 100000000000000)
            *buffer++ = digits[leadingFirst + 1];
        if (value >= 10000000000000)
            *buffer++ = digits[leadingSecond];
        if (value >= 1000000000000)
            *buffer++ = digits[leadingSecond + 1];
        if (value >= 100000000000)
            *buffer++ = digits[leadingThird];
        if (value >= 10000000000)
            *buffer++ = digits[leadingThird + 1];
        if (value >= 1000000000)
            *buffer++ = digits[leadingFourth];
        *buffer++ = digits[leadingFourth + 1];
        *buffer++ = digits[trailingFirst];
        *buffer++ = digits[trailingFirst + 1];
        *buffer++ = digits[trailingSecond];
        *buffer++ = digits[trailingSecond + 1];
        *buffer++ = digits[trailingThird];
        *buffer++ = digits[trailingThird + 1];
        *buffer++ = digits[trailingFourth];
        *buffer++ = digits[trailingFourth + 1];
        return buffer;
    }
    else
    {
        const u32 leading = u32(value / Ten16);
        value %= Ten16;
        if (leading < 10)
        {
            *buffer++ = char('0' + leading);
        }
        else if (leading < 100)
        {
            const u32 pair = leading * 2;
            *buffer++ = digits[pair];
            *buffer++ = digits[pair + 1];
        }
        else
        {
            const u32 hundreds = leading / 100;
            const u32 pair = (leading % 100) * 2;
            if (leading < 1000)
            {
                _ReadWriteBarrier();
                // Keep the three-digit prefix writes grouped.
                const u32 lastPair = IndexOps::ThroughCarry(pair);
                *buffer++ = char('0' + hundreds);
                *buffer++ = digits[lastPair];
                *buffer++ = digits[lastPair + 1];
            }
            else
            {
                *buffer++ = digits[hundreds * 2];
                *buffer++ = digits[hundreds * 2 + 1];
                *buffer++ = digits[pair];
                *buffer++ = digits[pair + 1];
            }
        }

        const u32 highValue = u32(value / Ten8);
        const u32 lowValue = u32(value) - highValue * u32(Ten8);
        const u32 highFirstChunk = highValue / 10000;
        const u32 highLastChunk = highValue % 10000;
        const u32 highFirst = (highFirstChunk / 100) * 2;
        const u32 highSecond = (highFirstChunk % 100) * 2;
        const u32 highThird = (highLastChunk / 100) * 2;
        const u32 highFourth = (highLastChunk % 100) * 2;
        const u32 lowFirstChunk = lowValue / 10000;
        const u32 lowLastChunk = lowValue % 10000;
        const u32 lowFirst = (lowFirstChunk / 100) * 2;
        const u32 lowSecond = (lowFirstChunk % 100) * 2;
        const u32 lowThird = (lowLastChunk / 100) * 2;
        const u32 lowFourth = (lowLastChunk % 100) * 2;
        *buffer++ = digits[highFirst];
        *buffer++ = digits[highFirst + 1];
        *buffer++ = digits[highSecond];
        *buffer++ = digits[highSecond + 1];
        *buffer++ = digits[highThird];
        *buffer++ = digits[highThird + 1];
        *buffer++ = digits[highFourth];
        *buffer++ = digits[highFourth + 1];
        *buffer++ = digits[lowFirst];
        *buffer++ = digits[lowFirst + 1];
        *buffer++ = digits[lowSecond];
        *buffer++ = digits[lowSecond + 1];
        *buffer++ = digits[lowThird];
        *buffer++ = digits[lowThird + 1];
        *buffer++ = digits[lowFourth];
        *buffer++ = digits[lowFourth + 1];
    }
    return buffer;
}
