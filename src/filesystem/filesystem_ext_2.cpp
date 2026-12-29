// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from fr1_reader_memory.cpp ---
namespace src_u0 {
// Source Engine filesystem: ReleaseReaderStorage and ReleaseTable implementations.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}
}

// @decomp va=0x14037a710 symbol=ReleaseReaderStorage_14037A710 status=cleaned name=ReleaseReaderStorage subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseReaderStorage_14037A710(void* memory)
{
    if (memory)
    {
        if (!(reinterpret_cast<uintptr_t>(memory) & 15))
        {
            Allocator* allocator = GetAllocator();
            allocator->methods->Free(allocator, memory);
        }
    }
}

// @decomp va=0x14037bc50 symbol=ReleaseTable_14037BC50 status=cleaned name=ReleaseTable subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseTable_14037BC50(void* table)
{
    if (!table)
        return;
    auto* words = static_cast<u32*>(table);
    if (words[-1] != ~words[-2])
        return;
    void* header = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(table) - 16);
    if (header && !(reinterpret_cast<uintptr_t>(header) & 15))
    {
        Allocator* allocator = GetAllocator();
        allocator->methods->Free(allocator, header);
    }
}
} // namespace src_u0

// --- Merged from fr1_reader_release_buffers.cpp ---
namespace src_u1 {
// Source Engine filesystem: Reader_ReleaseBuffers implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Buffer
{
    void* data;
    size_t sizeAndCapacity;
};

struct Reader
{
    byte reserved[0x48];
    Buffer buffers[3];
};

extern "C" void UtlResetObj_Clear(Reader*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();

FORCEINLINE void ReleaseBuffer(Buffer& buffer)
{
    void* data = buffer.data;
    if (data)
    {
        if (!(reinterpret_cast<uintptr_t>(data) & 15))
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = InitAllocator_140462930();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
        }
        buffer.data = nullptr;
        buffer.sizeAndCapacity = 0;
    }
}
}

// @decomp va=0x14037c990 symbol=Reader_ReleaseBuffers_14037C990 status=cleaned name=Reader_ReleaseBuffers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Reader_ReleaseBuffers_14037C990(Reader* reader)
{
    UtlResetObj_Clear(reader);
    ReleaseBuffer(reader->buffers[0]);
    ReleaseBuffer(reader->buffers[1]);
    ReleaseBuffer(reader->buffers[2]);
}
} // namespace src_u1

// --- Merged from fr1_release_deferred_files.cpp ---
namespace src_u2 {
// Source Engine filesystem: ReleaseDeferredFileHandles implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct DeferredFile
{
    byte next[0x10];
    void* handle;
    bool closeHandle;
};

extern "C" byte g_DeferredFiles_1635A3C80[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" __declspec(dllimport) DeferredFile* InterlockedPopEntrySList(void*);
extern "C" __declspec(dllimport) DeferredFile* InterlockedFlushSList(void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
}

// @decomp va=0x14038f080 symbol=ReleaseDeferredFileHandles_14038F080 status=cleaned name=ReleaseDeferredFileHandles subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseDeferredFileHandles_14038F080()
{
    for (DeferredFile* entry = InterlockedPopEntrySList(g_DeferredFiles_1635A3C80);
         entry;
         entry = InterlockedPopEntrySList(g_DeferredFiles_1635A3C80))
    {
        if (entry)
        {
            if (entry->handle && entry->closeHandle)
                CloseHandle(entry->handle);
            Allocator* allocator = g_Allocator_14D40B538;
            void* allocation = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(entry) & ~uintptr_t(7))[-1];
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
        }
    }
    InterlockedFlushSList(g_DeferredFiles_1635A3C80);
}
} // namespace src_u2

// --- Merged from fr1_remove_callbacks.cpp ---
namespace src_u3 {
// Source Engine filesystem: CBaseFileSystem::vfunc_56 (FileSystem_RemoveCallback) and CBaseFileSystem::vfunc_54 (FileSystem_RemoveCallback) implementations.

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
} // namespace src_u3

// --- Merged from fr1_remove_mounted_archive.cpp ---
namespace src_u4 {
// Source Engine filesystem: RemoveMountedArchive implementation.

namespace
{
struct Archive
{
    byte prefix[5];
    char sourcePath[260];
};

struct FileSystem
{
    byte prefix[0x298];
    Archive** mounted;
    byte reserved[16];
    int count;
};
}

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void Error_140464C60(const char*, ...);

namespace
{
FORCEINLINE bool IsAbsolute(const char* path)
{
    return (*path && path[1] == ':') || *path == '/' || *path == '\\';
}

FORCEINLINE void NormalizeSlashes(char* path)
{
    char ch = *path;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *path = '\\';
        ch = *++path;
    }
}

template <size_t N>
FORCEINLINE void MakeAbsolutePath(char (&out)[N], const char* path)
{
    if (IsAbsolute(path))
    {
        CopyText_1411BD6D0(out, path, N);
        out[N - 1] = 0;
    }
    else
    {
        if (!Cwd_1411BA754(out, N))
            Error_140464C60("V_MakeAbsolutePath: _getcwd failed.");

        const ptrdiff_t len = strlen(out);
        if (len > 0 && out[len - 1] != '\\' && out[len - 1] != '/')
        {
            if (len + 1 >= static_cast<ptrdiff_t>(N))
                Error_140464C60("V_AppendSlash: ran out of space on %s.", out);
            out[len] = '\\';
            out[len + 1] = 0;
        }
        size_t used = strlen(out);
        size_t count = strlen(path);
        if (used + count >= N)
            count = N - used - 1;
        if (count)
            Append_1411C1A80(out, path, count)[N - 1] = 0;
    }
    if (!V_RemoveDotSlashes_14047D2E0(out, '\\'))
        Error_140464C60("V_MakeAbsolutePath: tried to \"..\" past the root.");
    NormalizeSlashes(out);
}
}

extern "C" char* NormalizeCase_1411C1878(char*);
extern "C" void DestroyArchive_1403946C0(Archive*);
extern "C" void FreeArchive_14117FCF0(Archive*, size_t);

// @decomp va=0x14037fc20 symbol=RemoveMountedArchive_14037FC20 status=cleaned name=RemoveMountedArchive subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RemoveMountedArchive_14037FC20(FileSystem* fs, const char* file)
{
    char path[260];
    MakeAbsolutePath(path, file);
    NormalizeCase_1411C1878(path);
    NormalizeSlashes(path);

    int index = 0;
    int count32 = fs->count;
    if (count32 <= 0)
        return;
    Archive** mounted = fs->mounted;
    ptrdiff_t entries = count32;
    Archive** cursor = mounted;
    ptrdiff_t slot = index;
    do
    {
        if (strcmp((*cursor)->sourcePath, path) == 0)
            goto matched;
        ++index;
        ++slot;
        ++cursor;
    } while (slot < entries);
    return;

matched:

    Archive* archive = mounted[index];
    static_assert(sizeof(Archive*) == 8, "The mount table stores 64-bit pointers.");
    ptrdiff_t offset = static_cast<ptrdiff_t>(index) << 3;
    if (archive)
    {
        DestroyArchive_1403946C0(archive);
        FreeArchive_14117FCF0(archive, 0x7398);
    }
    int count = fs->count;
    const ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        Archive** entries = fs->mounted;
        void* target = reinterpret_cast<byte*>(entries) + offset;
        memmove(target, entries + (index + 1), remaining * sizeof(*mounted));
        count = fs->count;
    }
    fs->count = count - 1;
}
} // namespace src_u4

// --- Merged from fr1_remove_paths_large.cpp ---
namespace src_u5 {
// Source Engine filesystem: CBaseFileSystem::vfunc_15 (RemoveSearchPaths) implementation.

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
} // namespace src_u5

// --- Merged from fr1_remove_pointer.cpp ---
namespace src_u6 {
// Source Engine filesystem: PointerVector_Remove implementation.

namespace
{
struct PointerVector
{
    void** items;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x14038d5c0 symbol=PointerVector_Remove_14038D5C0 status=cleaned name=PointerVector_Remove subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PointerVector_Remove_14038D5C0(PointerVector* vector, int index)
{
    const ptrdiff_t item = index;
    const int count = vector->count;
    const ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        void** items = vector->items;
        MoveMemory_14119E100(items + item, items + (index + 1), remaining * sizeof(*items));
        --vector->count;
    }
    else
        vector->count = count - 1;
}
} // namespace src_u6

// --- Merged from fr1_remove_temporary_packs.cpp ---
namespace src_u7 {
// Source Engine filesystem: CBaseFileSystem::vfunc_105 (FileSystem_RemoveTemporaryPacks) implementation.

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
} // namespace src_u7

// --- Merged from fr1_search_next_path.cpp ---
namespace src_u8 {
// Source Engine filesystem: NextPath implementation.

namespace
{
struct Pack
{
    byte reserved[0x68];
    bool temporary;
};
struct PathId
{
    bool restricted;
    u16 symbol;
};
struct SearchPath
{
    int storeId;
    PathId* pathId;
    byte reserved[0x10];
    Pack* pack;
    bool excluded;
};
struct VisitedPaths
{
    int* ids;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};
struct Search
{
    int index;
    u16 pathId;
    SearchPath* paths;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    VisitedPaths visited;
    byte reserved[0x40];
    int mode;
};

extern "C" u16 g_TemporaryPathId_14172DC8C;
extern "C" u16 g_TemporaryPackId_14172DA2C;
extern "C" bool VisitedPaths_CheckAndAdd_14037DCF0(VisitedPaths*, const int*);
}

// @decomp va=0x14038bf60 symbol=NextPath_14038BF60 status=cleaned name=NextPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE SearchPath* NextPath_14038BF60(Search* search)
{
    ++search->index;
    SearchPath* path = nullptr;
    for (; search->index < search->count; ++search->index)
    {
        path = &search->paths[search->index];
        int mode = search->mode;
        if (mode == 1)
        {
            if (path->pack)
                continue;
        }
        else
        {
            if (static_cast<unsigned>(mode - 2) > 1)
                goto checkFour;
            if (!path->pack)
                continue;
            if (mode == 3)
                goto checkExcluded;
checkFour:
            if (mode != 4)
                goto checkId;
checkExcluded:
            if (path->excluded)
                continue;
        }

checkId:
        u16 id = search->pathId;
        PathId* actual = path->pathId;
        bool rejected;
        if (id == 0xffff)
            rejected = actual->restricted;
        else if (id == g_TemporaryPathId_14172DC8C)
        {
            u16 special = *reinterpret_cast<volatile u16*>(&g_TemporaryPackId_14172DA2C);
            if (actual->symbol != special || !path->pack || !path->pack->temporary)
                continue;
            goto visit;
        }
        else
            rejected = actual->symbol != id;
        if (rejected)
            continue;
visit:
        if (!VisitedPaths_CheckAndAdd_14037DCF0(&search->visited, &path->storeId))
            break;
    }
    return search->index < search->count ? path : nullptr;
}
} // namespace src_u8

// --- Merged from fr1_set_file_writable.cpp ---
namespace src_u9 {
// Source Engine filesystem: CBaseFileSystem::vfunc_12 (SetFileWritable) implementation.

namespace
{
struct FileSystem
{
    struct Ops
    {
        void* reserved[122];
        int (*Chmod)(FileSystem*, const char*, int);
    }* ops;
};

struct SearchPath
{
    byte prefix[0x10];
    u16 symbol;
};

struct alignas(16) Search
{
    int index;
    byte reserved[28];
    int count;
    byte paths[28];
    int visited;
    byte pad[4];
    SearchPath fallback;
    byte rest[0x148 - sizeof(SearchPath)];
    bool active;
};

extern "C" void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
extern "C" SearchPath* NextPath_14038BF60(Search*);
extern "C" void EndSearch_140384B10(Search*);

FORCEINLINE bool IsAbsolute(const char* path)
{
    return (*path && path[1] == ':') || *path == '/' || *path == '\\';
}

FORCEINLINE void NormalizeSlashes(char* path)
{
    char ch = *path;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *path = '\\';
        ch = *++path;
    }
}
}

extern "C" void ParsePathID_140386B30(FileSystem*, const char**, const char**, char*);
extern "C" char g_PathSymbols_1635A3C10;
extern "C" const char* String_14033D690(void*, const u16*);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x1403887a0 symbol=SetFileWritable_1403887A0 status=cleaned name=CBaseFileSystem::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool SetFileWritable_1403887A0(byte* base, const char* name, bool writable, const char* pathID)
{
    int mode = (writable + 2) << 7;
    char pathIDBuffer[260];
    pathIDBuffer[0] = 0;
    if (name)
        ParsePathID_140386B30(reinterpret_cast<FileSystem*>(base - 8), &name, &pathID, pathIDBuffer);

    if (IsAbsolute(name))
    {
        const auto* ops = *reinterpret_cast<const FileSystem::Ops* const*>(base - 8);
        return ops->Chmod(reinterpret_cast<FileSystem*>(base - 8), name, mode) == 0;
    }

    FileSystem* fs = reinterpret_cast<FileSystem*>(base - 8);
    Search search;
    BeginSearch_14037DD80(&search, fs, &name, pathID, 1);
    SearchPath* current;
    if (search.count)
    {
        search.visited = 0;
        search.index = -1;
        search.active = false;
        current = NextPath_14038BF60(&search);
    }
    else
        current = &search.fallback;

    bool found;
    if (current)
    {
        const char* file = name;
        do
        {
            u16 symbol = current->symbol;
            const char* path = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
            char fullPath[512];
            Format_14047CBE0(fullPath, sizeof(fullPath), "%s%s", path, file);
            NormalizeSlashes(fullPath);
            if (fs->ops->Chmod(fs, fullPath, mode) == 0)
            {
                found = true;
                goto done;
            }
            current = NextPath_14038BF60(&search);
        } while (current);
    }
    found = false;
done:
    EndSearch_140384B10(&search);
    return found;
}
} // namespace src_u9

// --- Merged from fr1_stdio_delete.cpp ---
namespace src_u10 {
// Source Engine filesystem: CFileSystem_Stdio::vfunc_0 (FileSystemStdio_Delete) implementation.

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
} // namespace src_u10

// --- Merged from fr1_track_path_id.cpp ---
namespace src_u11 {
// Source Engine filesystem: VisitedPaths_CheckAndAdd implementation.

namespace
{
struct VisitedPaths
{
    int* ids;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void UtlMemGrow_1401e9c50(VisitedPaths*, ptrdiff_t);
}

// @decomp va=0x14037dcf0 symbol=VisitedPaths_CheckAndAdd_14037DCF0 status=cleaned name=VisitedPaths_CheckAndAdd subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VisitedPaths_CheckAndAdd_14037DCF0(VisitedPaths* paths, const int* id)
{
    const int count = paths->count;
    int found = 0;
    if (count > 0)
    {
        const int value = *id;
        ptrdiff_t length = count;
        ptrdiff_t visited = 0;
        const int* current = paths->ids;
        do
        {
            if (*current == value)
                goto match;
            ++found;
            ++visited;
            ++current;
        } while (visited < length);
    }
append:
    ptrdiff_t extra = static_cast<ptrdiff_t>(static_cast<int>(count) + 1) - paths->capacity;
    int oldCount = count;
    if (extra > 0)
    {
        UtlMemGrow_1401e9c50(paths, extra);
        oldCount = paths->count;
    }
    int* items = paths->ids;
    paths->count = oldCount + 1;
    items[count] = *id;
    return false;
match:
    if (found == -1)
        goto append;
    return true;
}
} // namespace src_u11
