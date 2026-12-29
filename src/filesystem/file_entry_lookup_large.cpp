// Source Engine filesystem: FileEntry_Find implementation.
#include "tier0/platform.h"
#include <cstring>

namespace {
struct Entry {
    const char* name;
    u8 pad[24];
};
struct Request {
    u8 pad[16];
    const char* name;
};
}
extern "C" bool (*g_FileQueryFilter_167170C88)(Request*);
extern "C" u32 g_FileEntryCount_16710AAAC;
extern "C" Entry g_FileEntries_167170C90[];

// @decomp va=0x140399710 symbol=FileEntry_Find_399710 status=cleaned name=FileEntry_Find subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Entry* FileEntry_Find_399710(Request* request)
{
    if (g_FileQueryFilter_167170C88 && !g_FileQueryFilter_167170C88(request))
        return nullptr;
    Entry* match = nullptr;
    for (u32 i = 0; i < g_FileEntryCount_16710AAAC; ++i)
    {
        if (std::strcmp(request->name, g_FileEntries_167170C90[i].name) == 0)
        {
            match = &g_FileEntries_167170C90[i];
            break;
        }
    }
    return match;
}
