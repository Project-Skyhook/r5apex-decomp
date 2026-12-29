// Source Engine filesystem: heap-sort sift-down specialization for VPK record sorting.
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
    unsigned hash[2];
    unsigned flags;
    unsigned index;

    Record(const Record& other) { *this = other; }
    Record& operator=(const Record& other)
    {
        offset = other.offset;
        size = other.size;
        hash[0] = other.hash[0];
        hash[1] = other.hash[1];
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

template void std::_Pop_heap_hole_by_index(Record*, long long, long long, Record&&, Compare);

// @decomp va=0x14039b750 symbol=??$_Pop_heap_hole_by_index@PEAURecord@VpkSort@@U12@UCompare@2@@std@@YAXPEAURecord@VpkSort@@_J1$$QEAU12@UCompare@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<VpkSort::Record> subsys=files_and_rpak
