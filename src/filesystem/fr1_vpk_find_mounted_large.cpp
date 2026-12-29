// Source Engine filesystem: FindMountedEntry implementation.
#include "tier0/platform.h"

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
