// Source Engine filesystem: FindArchiveRecord implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Record
{
    u64 offset, size;
    u32 hash[2], flags, index;
};
struct Entry
{
    const char* path;
    const char* name;
    const char* extension;
    byte* metadata;
    byte pad[48];
};
struct Archive
{
    byte state[0x238];
    u32 count;
    Record* records;
    Entry* entries;
};
struct Compare
{
    u32 hash, length;
    Entry* entries;
    char path[260], scratch[260];
};
struct Range
{
    Record* first;
    Record* last;
};
extern "C" void EqualRange_14039A350(Range*, Record*, Record*, const char* const&, Compare);

static FORCEINLINE u32 Hash(const char* name, u32 length)
{
    u32 hash = 0;
    const char* end = name + length;
    size_t count = length;
    if (name > end)
        count = 0;
    for (const char* p = name; size_t(p - name) < count; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
        hash += hash << 3;
        hash ^= hash >> 11;
        hash += hash << 15;
    }
    return hash;
}
}

// @decomp va=0x140399b40 symbol=FindArchiveRecord_140399B40 status=cleaned name=FindArchiveRecord subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Record* FindArchiveRecord_140399B40(Archive* archive, const char* name)
{
    Compare compare;
    compare.entries = archive->entries;
    compare.length = static_cast<u32>(strlen(name));
    compare.hash = Hash(name, compare.length);
    Range range;
    EqualRange_14039A350(&range, archive->records, archive->records + archive->count, name, compare);
    if (range.first == range.last)
        return nullptr;
    if (!(archive->entries[range.first->index].metadata[9] & 1))
        return nullptr;
    return range.first;
}
