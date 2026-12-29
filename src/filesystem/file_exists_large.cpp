// Source Engine filesystem: CBaseFileSystem::FileExists implementation.
#include "tier0/platform.h"

namespace FileSearch {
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
extern "C" void* NextPath_14038BF60(Search*);
extern "C" s64 FileSize_1403877A0(void*, void*, const char*);
extern "C" void EndSearch_140384B10(Search*);
}
using namespace FileSearch;

// @decomp va=0x1403884e0 symbol=BaseFileSystem_FileExists_1403884E0 status=cleaned name=CBaseFileSystem::FileExists subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BaseFileSystem_FileExists_1403884E0(byte* base, const char* name, const char* pathId)
{
    void* fs = base - 8;
    Search search;
    BeginSearch_14037DD80(&search, fs, &name, pathId, 0);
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
    bool found;
    if (current)
    {
        const char* file = name;
        do
        {
            if (FileSize_1403877A0(fs, current, file) >= 0)
            {
                found = true;
                goto done;
            }
            current = NextPath_14038BF60(&search);
        } while (current);
    }
    found = false;
done:
    EndSearch_140384B10(&search);
    return found;
}
