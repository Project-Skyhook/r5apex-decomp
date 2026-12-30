#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Search
{
    const char* needle;
    const char* entries;
};
extern "C" const char* V_stristr_14047C870(const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
}

// @decomp va=0x14026d140 symbol=CompareSearchMatches_14026D140 status=cleaned name=CompareSearchMatches subsys=engine_core
extern "C" DECOMP_NOINLINE bool CompareSearchMatches_14026D140(const Search** search, const size_t* first, const size_t* second)
{
    const char* needle = (*search)->needle;
    size_t firstOffset = *first * 128;
    const char* baseInput = (*search)->entries;
    u64 baseBits;
    _addcarry_u64(0, reinterpret_cast<u64>(baseInput), 0, &baseBits);
    const char* base = reinterpret_cast<const char*>(baseBits);
    size_t secondOffset = *second * 128;
    const char* secondEntry = base + secondOffset;
    const char* firstEntry = base + firstOffset;
    const char* firstMatch = V_stristr_14047C870(firstEntry, needle);
    if (!firstMatch)
        return false;
    const char* secondMatch = V_stristr_14047C870(secondEntry, needle);
    if (!secondMatch)
        return true;
    size_t firstPosition = firstMatch - base - firstOffset;
    size_t secondPosition = secondMatch - base - secondOffset;
    if (firstPosition == secondPosition)
        return unsigned(Compare_140466D30(firstEntry, secondEntry)) >> 31;
    return firstPosition < secondPosition;
}
