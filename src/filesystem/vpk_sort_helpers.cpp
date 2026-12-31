// Source Engine filesystem: VPK record sort helpers (InsertionSort and Med3).
#include <algorithm>
#include <string.h>

extern "C" int FormatName_14047CBE0(char*, int, const char*, ...);
extern "C" const char PathFormat_141354EB8[];

namespace VpkSort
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
    volatile unsigned h0, h1;
    unsigned flags;
    unsigned index;

    Record(const Record& other) { *this = other; }
    Record& operator=(const Record& other)
    {
        offset = other.offset;
        size = other.size;
        h0 = other.h0;
        h1 = other.h1;
        flags = other.flags;
        index = other.index;
        return *this;
    }
};

struct Compare
{
    Directory* directory;

    bool operator()(const Record& a, const Record& b) const
    {
        Directory* dir = directory;
        const Entry& left = dir->entries[a.index];
        const Entry& right = dir->entries[b.index];
        if (left.priority != right.priority)
            return left.priority > right.priority;

        FormatName_14047CBE0(dir->first, sizeof(dir->first), PathFormat_141354EB8, left.path, left.name, left.extension);
        FormatName_14047CBE0(dir->second, sizeof(dir->second), PathFormat_141354EB8, right.path, right.name, right.extension);
        return strcmp(dir->first, dir->second) > 0;
    }
};
}

using namespace VpkSort;

template void std::_Sort_unchecked(Record*, Record*, long long, Compare);

// @decomp va=0x14039b330 symbol=??RCompare@VpkSort@@QEBA_NAEBURecord@1@0@Z status=cleaned name=CompareVpkRecords subsys=files_and_rpak
// @decomp va=0x14039b410 symbol=??$_Insertion_sort_unchecked@PEAURecord@VpkSort@@UCompare@2@@std@@YAXPEAURecord@VpkSort@@0UCompare@2@@Z status=cleaned name=VpkSort::InsertionSort subsys=files_and_rpak
// @decomp va=0x14039ba80 symbol=??$_Med3_unchecked@PEAURecord@VpkSort@@UCompare@2@@std@@YAXPEAURecord@VpkSort@@00UCompare@2@@Z status=cleaned name=VpkSort::Med3Unchecked subsys=files_and_rpak
