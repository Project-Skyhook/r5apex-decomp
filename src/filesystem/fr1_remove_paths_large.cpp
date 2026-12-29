// Source Engine filesystem: CBaseFileSystem::vfunc_15 (RemoveSearchPaths) implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct Lock
{
    void* section;
    explicit Lock(void* p) : section(p) { EnterCriticalSection(section); }
    ~Lock() { LeaveCriticalSection(section); }
};
struct AsyncFile
{
    intptr_t handle;
    byte state[64];
};
struct Pack
{
    virtual ~Pack() = default;
    virtual bool CanDelete() = 0;
    long refs;
    byte reserved[4];
    byte lock[0x38];
    const char* path;
    size_t capacity, grow, length;
    bool isMap;
    byte padding[11];
    int users;
    void* file;
    AsyncFile async;

    const char* Name() const { return length ? path : ""; }
};
struct SearchPath
{
    void* data0;
    u16* pathInfo;
    byte reserved[0x10];
    Pack* pack;
    void* data;
};
struct FileSystem
{
    struct Methods
    {
        void* slots[108];
        void* (*Open)(FileSystem*, const char*, const char*, int, void*);
    }* methods;
    byte reserved[0x48];
    byte mutex[0x30];
    SearchPath* paths;
    size_t capacity, grow;
    int count;
    byte padding[0x9c];
    int mapUsers;
};

extern "C" char g_PathSymbols_1635A3C10;
extern "C" const char* String_14033D690(void*, const u16*);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE void Release(Pack* pack)
{
    if (pack && _InterlockedExchangeAdd(&pack->refs, -1) == 1 && pack->CanDelete())
        delete pack;
}
}

// @decomp va=0x140385240 symbol=RemoveSearchPaths_140385240 status=cleaned name=CBaseFileSystem::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RemoveSearchPaths_140385240(FileSystem* fs, const char* pathId)
{
    Lock lock(fs->mutex);
    for (int i = fs->count - 1; i >= 0; --i)
    {
        u16 symbol = fs->paths[i].pathInfo[1];
        const char* current = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
        if (!Compare_140466D30(current, pathId))
        {
            SearchPath* paths = fs->paths;
            Release(reinterpret_cast<Pack*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<intptr_t>(paths[i].pack)))));
            if (fs->count > 0)
            {
                if (i != fs->count - 1)
                    fs->paths[i] = fs->paths[fs->count - 1];
                --fs->count;
            }
        }
    }
}
