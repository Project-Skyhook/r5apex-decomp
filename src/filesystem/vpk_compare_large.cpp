// Source Engine filesystem: CompareVpkRecords implementation.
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

struct Directory
{
    void* owner;
    Entry* entries;
    char first[260];
    char second[260];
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
    Directory* directory;
};
}

// @decomp va=0x14039b330 symbol=CompareVpkRecords_14039B330 status=cleaned name=CompareVpkRecords subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CompareVpkRecords_14039B330(const Compare* compare, const Record& a, const Record& b)
{
    Directory* dir = compare->directory;
    const Entry& left = dir->entries[a.index];
    const Entry& right = dir->entries[b.index];
    if (left.priority != right.priority)
        return left.priority > right.priority;

    FormatName_14047CBE0(dir->first, sizeof(dir->first), PathFormat_141354EB8, left.path, left.name, left.extension);
    FormatName_14047CBE0(dir->second, sizeof(dir->second), PathFormat_141354EB8, right.path, right.name, right.extension);
    return strcmp(dir->first, dir->second) > 0;
}
