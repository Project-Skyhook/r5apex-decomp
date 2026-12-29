// Source Engine filesystem: CBaseFileSystem::vfunc_57 (FileSystem_DispatchCallbacks) implementation.
#include "tier0/platform.h"

namespace
{
using Callback = void (*)(const char*, int, const void*);
struct FileSystemCallbacks
{
    byte reserved[0x30];
    Callback* callbacks;
    size_t capacity;
    size_t growth;
    int count;
};
}

// @decomp va=0x14038c400 symbol=FileSystem_DispatchCallbacks_14038C400 status=cleaned name=CBaseFileSystem::vfunc_57 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_DispatchCallbacks_14038C400(FileSystemCallbacks* fs, const void* context, const char* path)
{
    for (int i = 0; i < fs->count; ++i)
        fs->callbacks[i](path, 0, context);
}
