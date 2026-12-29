// Source Engine filesystem: std::equal_range<VpkSearch::Record> implementation.
#include <algorithm>
#include "tier0/platform.h"
#include <string.h>

extern "C" int FormatName_14047CBE0(char*, int, const char*, ...);
extern "C" const char PathFormat_141354EB8[];

namespace VpkSearch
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

    bool operator()(const Record& record, const char* path)
    {
        const Entry& entry = entries[record.index];
        if (hash != entry.priority)
            return entry.priority > hash;
        FormatName_14047CBE0(first, sizeof(first), PathFormat_141354EB8, entry.path, entry.name, entry.extension);
        return strcmp(first, path) > 0;
    }

    bool operator()(const char* path, const Record& record)
    {
        const Entry& entry = entries[record.index];
        if (hash != entry.priority)
            return hash > entry.priority;
        FormatName_14047CBE0(second, sizeof(second), PathFormat_141354EB8, entry.path, entry.name, entry.extension);
        return strcmp(path, second) > 0;
    }

};
}


using namespace VpkSearch;

template std::pair<Record*, Record*> std::equal_range(Record*, Record*, const char* const&, Compare);

// @decomp va=0x14039a350 symbol=??$equal_range@PEAURecord@VpkSearch@@PEBDUCompare@2@@std@@YA?AU?$pair@PEAURecord@VpkSearch@@PEAU12@@0@PEAURecord@VpkSearch@@0AEBQEBDUCompare@3@@Z status=cleaned name=std::equal_range<VpkSearch::Record> subsys=files_and_rpak
