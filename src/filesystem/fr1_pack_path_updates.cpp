// Source Engine filesystem: CBaseFileSystem::vfunc_63 (FileSystem_UpdatePacks) and CBaseFileSystem::vfunc_64 (FileSystem_ResetPacks) implementations.
#include "tier0/platform.h"

namespace
{
struct Pack
{
    struct Methods
    {
        void* reserved[7];
        void (*Update)(Pack*);
        void (*Reset)(Pack*);
    }* methods;
};

struct SearchPath
{
    byte reserved[0x20];
    Pack* pack;
    void* data;
};

struct FileSystem
{
    byte reserved[0x50];
    byte mutex[0x30];
    SearchPath* paths;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct ScopedLock
{
    void* section;
    explicit ScopedLock(void* lock) : section(lock) { EnterCriticalSection(section); }
    ~ScopedLock() { LeaveCriticalSection(section); }
};

template <bool reset>
FORCEINLINE void UpdatePacks(FileSystem* fs)
{
    ScopedLock lock(fs->mutex);
    for (int i = 0; i < fs->count; ++i)
    {
        Pack* pack = fs->paths[i].pack;
        if (pack)
        {
            if (reset)
                pack->methods->Reset(pack);
            else
                pack->methods->Update(pack);
        }
    }
}
}

// @decomp va=0x140387c10 symbol=FileSystem_UpdatePacks_140387C10 status=cleaned name=CBaseFileSystem::vfunc_63 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_UpdatePacks_140387C10(FileSystem* fs)
{
    UpdatePacks<false>(fs);
}

// @decomp va=0x140387c90 symbol=FileSystem_ResetPacks_140387C90 status=cleaned name=CBaseFileSystem::vfunc_64 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_ResetPacks_140387C90(FileSystem* fs)
{
    UpdatePacks<true>(fs);
}
