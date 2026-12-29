// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>

// --- Merged from fr1_vpk_find_mounted_large.cpp ---
namespace src_u0 {
// Source Engine filesystem: FindMountedEntry implementation.

namespace
{
struct Entry
{
    byte data[80];
};
struct Record
{
    byte data[28];
    unsigned index;
};
struct Pack
{
    byte state[0x248];
    Entry* entries;
    unsigned handle;
};
struct Result
{
    unsigned handle;
    Entry* entry;
    Record* record;
};
struct FileSystem
{
    struct Methods
    {
        void* slots[75];
        Pack* (*GetPack)(FileSystem*, int);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" void SplitPath_1403950C0(const char*, char*, char*, char*);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" Record* FindArchiveRecord_140399B40(Pack*, const char*);
}

// @decomp va=0x140399ce0 symbol=FindMountedEntry_140399CE0 status=cleaned name=FindMountedEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FindMountedEntry_140399CE0(const char* name, Result* result)
{
    char directory[260], base[260], extension[260], path[260];
    SplitPath_1403950C0(name, directory, base, extension);
    Format_14047CBE0(path, sizeof(path), "%s/%s.%s", directory, base, extension);
    for (char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '/';
    for (int i = 0; ; ++i)
    {
        Pack* pack = g_FileSystem_14D40B390->methods->GetPack(g_FileSystem_14D40B390, i);
        if (!pack)
            return false;
        if (pack->entries)
        {
            Record* record = FindArchiveRecord_140399B40(pack, path);
            if (record)
            {
                result->handle = pack->handle;
                result->record = record;
                result->entry = &pack->entries[record->index];
                return true;
            }
        }
    }
}
} // namespace src_u0

// --- Merged from fr1_vpk_lookup_large.cpp ---
namespace src_u1 {
// Source Engine filesystem: FindArchiveRecord implementation.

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
} // namespace src_u1

// --- Merged from fr1_vpk_path_order_large.cpp ---
namespace src_u2 {
// Source Engine filesystem: EntryBeforePath and PathBeforeEntry implementations.

extern "C" int FormatName_14047CBE0(char*, int, const char*, ...);
extern "C" const char PathFormat_141354EB8[];

namespace
{
struct Entry
{
    const char* path;
    const char* name;
    const char* extension;
    char reserved[24];
    unsigned priority;
    char rest[28];
};

struct Record
{
    unsigned long long offset;
    unsigned long long size;
    unsigned hash[2];
    unsigned flags;
    unsigned index;
};

struct Compare
{
    unsigned hash, length;
    Entry* entries;
    char first[260], second[260];
};
}

// @decomp va=0x140399a20 symbol=EntryBeforePath_140399A20 status=cleaned name=EntryBeforePath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool EntryBeforePath_140399A20(Compare* cmp, const Record& record, const char* path)
{
    const Entry& entry = cmp->entries[record.index];
    if (cmp->hash != entry.priority)
        return entry.priority > cmp->hash;
    FormatName_14047CBE0(cmp->first, sizeof(cmp->first), PathFormat_141354EB8, entry.path, entry.name, entry.extension);
    return strcmp(cmp->first, path) > 0;
}

// @decomp va=0x140399ab0 symbol=PathBeforeEntry_140399AB0 status=cleaned name=PathBeforeEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool PathBeforeEntry_140399AB0(Compare* cmp, const char* path, const Record& record)
{
    const Entry& entry = cmp->entries[record.index];
    if (cmp->hash != entry.priority)
        return cmp->hash > entry.priority;
    FormatName_14047CBE0(cmp->second, sizeof(cmp->second), PathFormat_141354EB8, entry.path, entry.name, entry.extension);
    return strcmp(path, cmp->second) > 0;
}
} // namespace src_u2
