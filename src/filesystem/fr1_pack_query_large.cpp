// Source Engine filesystem: CBaseFileSystem::vfunc_106 (QueryPack) implementation.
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
struct Pack
{
    struct Methods
    {
        void* slots[10];
        int (*GetID)(Pack*);
        bool (*Query)(Pack*, int, void*, void*);
    }* methods;
    byte reserved[0x60];
    bool disabled;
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
    size_t capacity, grow;
    int count;
};
}

// @decomp va=0x14038cc90 symbol=QueryPack_14038CC90 status=cleaned name=CBaseFileSystem::vfunc_106 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool QueryPack_14038CC90(FileSystem* fs, int id, int index, void* data, void* size)
{
    Lock lock(fs->mutex);
    ptrdiff_t count = fs->count;
    if (count <= 0)
        return false;
    for (ptrdiff_t i = 0; i < count; ++i)
    {
        Pack* pack = fs->paths[i].pack;
        if (pack && !pack->disabled && id == pack->methods->GetID(pack))
            return pack->methods->Query(pack, index, data, size);
    }
    return false;
}
