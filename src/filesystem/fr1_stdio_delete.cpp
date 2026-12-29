// Source Engine filesystem: CFileSystem_Stdio::vfunc_0 (FileSystemStdio_Delete) implementation.
#include "tier0/platform.h"

namespace
{
struct FileSystemStdio
{
    const void* vtable;
    const void* secondaryVtable;
    byte storage[0x2E8];
};

extern "C" const void* g_FileSystemStdioVTable_141356610[];
extern "C" const void* g_FileSystemStdioSecondaryVTable_141356B00[];
extern "C" void DestroyBaseFileSystem_14037E5B0(FileSystemStdio*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x14038dcd0 symbol=FileSystemStdio_Delete_14038DCD0 status=cleaned name=CFileSystem_Stdio::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE FileSystemStdio* FileSystemStdio_Delete_14038DCD0(FileSystemStdio* fs, unsigned flags)
{
    fs->vtable = g_FileSystemStdioVTable_141356610;
    fs->secondaryVtable = g_FileSystemStdioSecondaryVTable_141356B00;
    DestroyBaseFileSystem_14037E5B0(fs);
    if (flags & 1)
        FreeStorage_14117FCF0(fs, sizeof(*fs));
    return fs;
}
