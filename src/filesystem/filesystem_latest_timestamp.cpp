#include "tier0/platform.h"

namespace
{
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
struct alignas(16) Search {
    int index;
    u8 reserved[28];
    int count;
    u8 paths[28];
    int visited;
    u8 pad[4];
    u8 fallback[0x148];
    bool active;
};

extern "C" void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void* NextPath_14038BF60(Search*);
extern "C" int FileTime_140387670(void*, void*, const char*);
extern "C" void EndSearch_140384B10(Search*);
}

// @decomp va=0x140388360 symbol=BaseFileSystem_LatestFileTime_388360 status=cleaned name=CBaseFileSystem::GetFileTime subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int BaseFileSystem_LatestFileTime_388360(void* fs, const char* name, const char* pathId)
{
    int latest;
    Search search;
    BeginSearch_14037DD80(&search, fs, &name, pathId, 0);
    char path[260];
    CopyText_1411BD6D0(path, name, sizeof(path));
    path[sizeof(path) - 1] = 0;
    {
        auto* cursor = reinterpret_cast<unsigned char*>(path);
        unsigned char current = *cursor;
        while (current != 0)
        {
            if (current == '/' || current == '\\')
                *cursor = '\\';
            current = *++cursor;
        }
    }
    NormalizeCase_1411C1878(path);

    latest = 0;
    void* current;
    if (search.count)
    {
        search.visited = 0;
        search.index = -1;
        search.active = false;
        current = NextPath_14038BF60(&search);
    }
    else
        current = search.fallback;
    while (current)
    {
        int stamp = FileTime_140387670(fs, current, path);
        if (stamp > latest)
            latest = stamp;
        current = NextPath_14038BF60(&search);
    }
    EndSearch_140384B10(&search);
    return latest;
}
