// Source Engine filesystem: CBaseFileSystem::vfunc_105 (FileSystem_RemoveTemporaryPacks) implementation.
#include "tier0/platform.h"

namespace
{
struct Pack
{
    byte reserved[0x68];
    bool temporary;
};

struct SearchPath
{
    byte reserved[0x20];
    Pack* pack;
    void* extra;
};

struct SearchPaths
{
    SearchPath* items;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

struct FileSystem
{
    byte reserved[0x50];
    byte mutex[0x30];
    SearchPaths paths;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void SearchPaths_Remove_14038D500(SearchPaths*, int);

struct ScopedLock
{
    void* section;
    explicit ScopedLock(void* mutex) : section(mutex) { EnterCriticalSection(section); }
    ~ScopedLock() { LeaveCriticalSection(section); }
};
}

// @decomp va=0x140382a80 symbol=FileSystem_RemoveTemporaryPacks_140382A80 status=cleaned name=CBaseFileSystem::vfunc_105 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_RemoveTemporaryPacks_140382A80(FileSystem* fs)
{
    ScopedLock lock(fs->mutex);
    for (int i = fs->paths.count - 1; i >= 0; --i)
    {
        Pack* pack = fs->paths.items[i].pack;
        if (pack && pack->temporary)
            SearchPaths_Remove_14038D500(&fs->paths, i);
    }
}
