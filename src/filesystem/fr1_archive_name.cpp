// Source Engine filesystem: CBaseFileSystem::vfunc_88 (FileSystem_GetArchiveName) implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Archive
{
    byte prefix[5];
    char name[1];
};
struct FileSystem
{
    byte reserved[0x298];
    Archive** archives;
    byte pad[0x10];
    int count;
};

extern "C" void NormalizeCase_1411C1878(char*);
}

// @decomp va=0x1403836d0 symbol=FileSystem_GetArchiveName_1403836D0 status=cleaned name=CBaseFileSystem::vfunc_88 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetArchiveName_1403836D0(FileSystem* fs, int index, char* name, u32 capacity)
{
    if (index >= fs->count)
        return false;
    const size_t count = capacity;
    std::strncpy(name, fs->archives[index]->name, count);
    if (count)
        name[count - 1] = 0;
    for (char* cursor = name; *cursor; ++cursor)
        if (*cursor == '/' || *cursor == '\\')
            *cursor = '\\';
    NormalizeCase_1411C1878(name);
    return true;
}
