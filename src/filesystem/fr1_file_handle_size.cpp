// Source Engine filesystem: CBaseFileSystem::vfunc_7 (FileSystem_GetHandleSize) implementation.
#include "tier0/platform.h"

namespace
{
struct FileBackend
{
    byte reserved[0x18];
    s64 size;
};

struct FileHandle
{
    byte reserved[0x10];
    FileBackend* backend;
    int packIndex;
    byte reserved1C[12];
    s64 packSize;
    byte reserved30[0x38];
    s64 archiveSize;
    byte reserved70[8];
    void* archive;
};
}

// @decomp va=0x140387540 symbol=FileSystem_GetHandleSize_140387540 status=cleaned name=CBaseFileSystem::vfunc_7 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 FileSystem_GetHandleSize_140387540(void*, FileHandle* file)
{
    if (!file)
        return 0;
    s64 size = -1;
    if (file->packIndex != size)
        return file->packSize;
    if (file->archive)
        return file->archiveSize;
    if (file->backend)
        size = file->backend->size;
    return size;
}
