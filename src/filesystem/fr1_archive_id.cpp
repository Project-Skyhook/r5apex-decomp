// Source Engine filesystem: CBaseFileSystem::vfunc_91 (FileSystem_GetArchiveId) implementation.
#include "tier0/platform.h"

namespace
{
struct Archive
{
    byte reserved[0x238];
    int identifier;
};

struct FileSystem
{
    byte reserved[0x298];
    Archive** archives;
};

extern "C" int GetMountedVPKHandle_140383950(FileSystem*, const char*);
}

// @decomp va=0x140383a20 symbol=FileSystem_GetArchiveId_140383A20 status=cleaned name=CBaseFileSystem::vfunc_91 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileSystem_GetArchiveId_140383A20(FileSystem* fs, const char* name)
{
    const int index = GetMountedVPKHandle_140383950(fs, name);
    if (index >= 0)
        return fs->archives[index]->identifier;
    return -1;
}
