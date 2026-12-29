// Source Engine filesystem: CBaseFileSystem::vfunc_56 (FileSystem_RemoveCallback) and CBaseFileSystem::vfunc_54 (FileSystem_RemoveCallback) implementations.
#include "tier0/platform.h"

namespace
{
using Callback = void (*)();
struct CallbackList
{
    Callback* items;
    size_t capacity;
    size_t growth;
    int count;
};

struct FileSystemCallbacks
{
    byte reserved[0x10];
    CallbackList first;
    CallbackList second;
};

extern "C" void MoveMemory_14119E100(void* destination, const void* source, size_t size);

FORCEINLINE void RemoveCallback(CallbackList& list, Callback callback)
{
    int count = list.count;
    int index = 0;
    if (count <= 0)
        return;
    auto* items = list.items;
    auto* current = items;
    do
    {
        if (*current == callback)
            goto found;
        ++index;
        ++current;
    } while (index < count);
    return;
found:
    if (index == -1)
        return;
    ptrdiff_t remaining = static_cast<ptrdiff_t>(count - index - 1);
    if (remaining > 0)
    {
        MoveMemory_14119E100(items + index, items + (index + 1), remaining * sizeof(*items));
        count = list.count;
    }
    list.count = count - 1;
}
}

// @decomp va=0x14038c380 symbol=FileSystem_RemoveCallback_14038C380 status=cleaned name=CBaseFileSystem::vfunc_56 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_RemoveCallback_14038C380(FileSystemCallbacks* fs, Callback callback)
{
    RemoveCallback(fs->second, callback);
}

// @decomp va=0x14038c5b0 symbol=FileSystem_RemoveCallback_14038C5B0 status=cleaned name=CBaseFileSystem::vfunc_54 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_RemoveCallback_14038C5B0(FileSystemCallbacks* fs, Callback callback)
{
    RemoveCallback(fs->first, callback);
}
