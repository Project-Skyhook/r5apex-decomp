// Source Engine filesystem: VPK record median-guess partition specialization.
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
        const Entry& left = directory->entries[a.index];
        const Entry& right = directory->entries[b.index];
        if (left.priority != right.priority)
            return left.priority > right.priority;

        char* first = directory->first;
        char* second = directory->second;
        FormatName_14047CBE0(first, sizeof(directory->first), PathFormat_141354EB8, left.path, left.name, left.extension);
        FormatName_14047CBE0(second, sizeof(directory->second), PathFormat_141354EB8, right.path, right.name, right.extension);
        return strcmp(first, second) > 0;
    }
};
}

using namespace VpkSort;

template void std::_Sort_unchecked(Record*, Record*, long long, Compare);

// @decomp va=0x14039a800 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@VpkSort@@UCompare@2@@std@@YA?AU?$pair@PEAURecord@VpkSort@@PEAU12@@0@PEAURecord@VpkSort@@0UCompare@3@@Z status=cleaned name=VpkSort::Partition subsys=files_and_rpak
