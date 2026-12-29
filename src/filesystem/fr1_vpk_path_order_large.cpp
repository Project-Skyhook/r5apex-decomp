// Source Engine filesystem: EntryBeforePath and PathBeforeEntry implementations.
#include "tier0/platform.h"
#include <string.h>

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
