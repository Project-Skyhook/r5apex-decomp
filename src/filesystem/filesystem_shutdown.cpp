#include "tier1/utlvector.h"
#include <intrin.h>

namespace FileSystemShutdown
{
struct Lock { byte state[0x30]; };
struct Handle { void* key; void* data; };
struct Search
{
    byte data[0x210];
    u16 previous, next;
    byte reserved[4];
};
struct SearchList
{
    CUtlMemory<Search> entries;
    u16 head, tail, freeHead, count, reserved, last;
    void* tree;
};
struct Log
{
    void* compare;
    CUtlMemory<byte> storage;
    u32 root, count, freeHead, last;
};
struct FileSystem
{
    void* table;
    void* secondary;
    CUtlVector<void*> paths, files;
    Lock pathsLock;
    CUtlVector<void*> packages, mounts;
    SearchList searches;
    CUtlVector<void*> pending;
    Lock pendingLock;
    CUtlVector<void*> cache;
    byte stats[0x30];
    Lock cacheLock;
    CUtlVector<Handle> handles;
    byte state[16];
    byte index[0xa8];
    CUtlVector<void*> queue;
    Log log;
};

static_assert(sizeof(Search) == 0x218, "Search entry size");
static_assert(offsetof(FileSystem, handles) == 0x1c0, "Handle vector offset");
static_assert(offsetof(FileSystem, log) == 0x2b8, "File system log offset");
extern "C" byte Table_1413560A0[], Secondary_141355FA8[], BaseTable_141324A78[];
extern "C" void FreeStorage_14117FCF0(void*, size_t);
extern "C" void TreeFreeValues_140224560(Log*);
extern "C" void PurgeTree_140224700(Log*);
extern "C" void DualVecBase_Dtor(void*);
extern "C" void DestroyFindIterator_14038A090(Search*);
extern "C" void ReleasePackages_14038D780(CUtlVector<void*>*);
extern "C" void (*DeleteCriticalSection_1412969A0)(void*);

// Keep the member address available across calls that can release storage.
template <typename T>
static FORCEINLINE T& Member(T& field)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(&field), &address);
    return *reinterpret_cast<T*>(address);
}

static FORCEINLINE u64 Address(u64 value)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(value));
}

// Release both the vector and its backing CUtlMemory.
template <typename T>
static FORCEINLINE void Shutdown(CUtlVector<T>& vector)
{
    vector.Purge();
    vector.m_Memory.Purge();
}

static FORCEINLINE void ClearSearches(SearchList& list)
{
    if (list.last != 0xffff)
    {
        u16 id = list.head;
        while (id != 0xffff)
        {
            u64 offset = Address(id * sizeof(Search));
            u64 base = Address(reinterpret_cast<u64>(list.entries.Base()));
            u64 address = offset + base;
            Search& item = *reinterpret_cast<Search*>(address);
            const u16 next = item.next;
            DestroyFindIterator_14038A090(&item);
            item.previous = id;
            item.next = next == 0xffff ? list.freeHead : next;
            id = next;
        }
        if (list.head != 0xffff)
            list.freeHead = list.head;
        list.head = list.tail = 0xffff;
        list.count = 0;
    }
    list.entries.Purge();
}

// @decomp va=0x14037e5b0 symbol=DestroyBaseFileSystem_14037E5B0 status=cleaned name=CBaseFileSystem::~CBaseFileSystem subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyBaseFileSystem_14037E5B0(FileSystem* self)
{
    self->table = Table_1413560A0;
    self->secondary = Secondary_141355FA8;
    FileSystem* fs = reinterpret_cast<FileSystem*>(Address(reinterpret_cast<u64>(self)));
    for (int i = 0; i < fs->mounts.Count(); ++i)
    {
        u64 addr = Address(reinterpret_cast<u64>(fs->mounts.Base())) + static_cast<u64>(i) * sizeof(void*);
        FreeStorage_14117FCF0(*reinterpret_cast<void**>(addr), 16);
    }
    fs->mounts.Purge();

    auto& log = Member(fs->log);
    TreeFreeValues_140224560(&log);
    PurgeTree_140224700(&log);
    PurgeTree_140224700(&log);
    log.storage.Purge();
    Shutdown(fs->queue);

    auto& index = Member(fs->index);
    DualVecBase_Dtor(index + 0x50);
    DualVecBase_Dtor(index);
    for (int i = fs->handles.Count() - 1; i >= 0; --i)
    {
        void* data = fs->handles[i].data;
        MemAlloc_Get()->FreeImpl(data);
    }
    Shutdown(fs->handles);
    DeleteCriticalSection_1412969A0(&fs->cacheLock);
    Shutdown(fs->cache);
    DeleteCriticalSection_1412969A0(&fs->pendingLock);
    Shutdown(fs->pending);
    ClearSearches(fs->searches);
    Shutdown(fs->mounts);
    ReleasePackages_14038D780(&fs->packages);
    fs->packages.m_Memory.Purge();
    fs->packages.m_Memory.Purge();
    DeleteCriticalSection_1412969A0(&fs->pathsLock);
    Shutdown(fs->files);
    Shutdown(fs->paths);
    fs->table = BaseTable_141324A78;
}
} // namespace FileSystemShutdown
