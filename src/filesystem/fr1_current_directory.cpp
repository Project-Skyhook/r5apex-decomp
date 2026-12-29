// Source Engine filesystem: CBaseFileSystem::vfunc_40 (FileSystem_GetCurrentDirectory) implementation.
#include "tier0/platform.h"
#include <cstring>

extern "C" __declspec(dllimport) u32 GetCurrentDirectoryA(u32, char*);

// @decomp va=0x14038bd90 symbol=FileSystem_GetCurrentDirectory_14038BD90 status=cleaned name=CBaseFileSystem::vfunc_40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetCurrentDirectory_14038BD90(void*, char* path, u32 capacity)
{
    if (!GetCurrentDirectoryA(capacity, path))
        return false;
    for (char* cursor = path; *cursor; ++cursor)
        if (*cursor == '/' || *cursor == '\\')
            *cursor = '\\';
    size_t length = std::strlen(path);
    if (path[length - 1] == '\\')
        path[length - 1] = 0;
    return true;
}
