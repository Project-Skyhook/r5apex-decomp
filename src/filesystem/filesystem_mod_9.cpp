// Filesystem: sorts key/value pair entries into an output buffer.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct SortEntry
{
    u32 key;
    u32 value;
};

static FORCEINLINE void CountKey(u32* counts, u32 key)
{
    ++counts[key & 255];
    ++counts[256 + ((key >> 8) & 255)];
}
}

// @decomp va=0x140368da0 symbol=SortPairs_140368DA0 status=cleaned name=SortPairs subsys=files_and_rpak
extern "C" DECOMP_NOINLINE SortEntry* SortPairs_140368DA0(u32 count, SortEntry* input, SortEntry* output)
{
    u32 counts[512];
    memset(counts, 0, sizeof(counts));
    const SortEntry* current = input;
    const SortEntry* end = input + (count & ~1u);
    for (; current != end; current += 2)
    {
        u32 first = current[0].key;
        u32 second = current[1].key;
        CountKey(counts, first);
        CountKey(counts, second);
    }
    if (count & 1)
        CountKey(counts, current->key);

    u32 passes = counts[256] == count ? 1 : 2;
    for (u32 pass = 0; pass < passes; ++pass)
    {
        u32 offsets[256];
        const u32* histogram = counts + (pass << 8);
        u32 sum = 0;
        for (u32 i = 0; i < 256; i += 64)
        {
#define PREFIX(idx) offsets[idx] = sum; sum += histogram[idx]
#define PREFIX8(idx) PREFIX(idx); PREFIX(idx + 1); PREFIX(idx + 2); PREFIX(idx + 3); \
                     PREFIX(idx + 4); PREFIX(idx + 5); PREFIX(idx + 6); PREFIX(idx + 7)
            PREFIX8(i);
            PREFIX8(i + 8);
            PREFIX8(i + 16);
            PREFIX8(i + 24);
            PREFIX8(i + 32);
            PREFIX8(i + 40);
            PREFIX8(i + 48);
            PREFIX8(i + 56);
#undef PREFIX8
#undef PREFIX
        }

        u32 shift = pass << 3;
        current = input;
        u64 limit;
        _addcarry_u64(0, u64(input), u64(count & ~1u) * sizeof(SortEntry), &limit);
        end = reinterpret_cast<SortEntry*>(limit);
        for (; current != end; current += 2)
        {
            u32 key1 = current[0].key;
            u32 key2 = current[1].key;
            u32 a = (pass ? key1 >> 8 : key1) & 255;
            u32 b = (pass ? key2 >> 8 : key2) & 255;
            if (a == b)
            {
                u32 index = offsets[a];
                offsets[a] += 2;
                output[index] = current[0];
                output[index + 1] = current[1];
            }
            else
            {
                u32 x = offsets[a]++;
                u32 y = offsets[b]++;
                output[x] = current[0];
                output[y] = current[1];
            }
        }
        if (count & 1)
        {
            u32 bucket = (u64(current->key) >> shift) & 255;
            u32 index = offsets[bucket]++;
            output[index] = *current;
        }
        SortEntry* swap = input;
        input = output;
        output = swap;
    }
    u64 result;
    _addcarry_u64(0, u64(input), 0, &result);
    return reinterpret_cast<SortEntry*>(result);
}
