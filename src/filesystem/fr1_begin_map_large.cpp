// Source Engine filesystem: CBaseFileSystem::vfunc_94 (BeginMapAccess) implementation.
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
struct alignas(8) AsyncFile
{
    int handle;
    byte state[68];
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

    const char* Name() const
    {
        const char* name = "";
        if (length)
            name = path;
        return name;
    }
};
struct SearchPath
{
    byte reserved[0x20];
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

extern "C" AsyncFile* OpenAsync_14038B050(FileSystem*, AsyncFile*, const char*);
extern "C" void* TrackFile_14037F2C0(FileSystem*, const char*, const char*, void*);
}

// @decomp va=0x140383370 symbol=BeginMapAccess_140383370 status=cleaned name=CBaseFileSystem::vfunc_94 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void BeginMapAccess_140383370(FileSystem* fs)
{
    if (fs->mapUsers++ != 0)
        return;
    Lock fileLock(fs->mutex);
    int count = fs->count;
    for (int i = 0; i < count; ++i)
    {
        Pack* pack = fs->paths[i].pack;
        if (pack && pack->isMap)
        {
            _InterlockedIncrement(&pack->refs);
            EnterCriticalSection(pack->lock);
            if (!pack->users && !pack->file && pack->async.handle == -1)
            {
                AsyncFile file;
                pack->async = *OpenAsync_14038B050(fs, &file, pack->Name());
                if (pack->async.handle == -1)
                {
                    const char* name = pack->Name();
                    void* handle = fs->methods->Open(fs, name, "rb", 0, nullptr);
                    pack->file = handle ? TrackFile_14037F2C0(fs, name, "rb", handle) : nullptr;
                }
            }
            ++pack->users;
            LeaveCriticalSection(pack->lock);
        }
    }
}
