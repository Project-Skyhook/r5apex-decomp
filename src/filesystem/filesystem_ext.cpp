// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <intrin.h>
#include <cwchar>

// --- Merged from fr1_allocate_archive_read_buffers.cpp ---
namespace src_u0 {
// Source Engine filesystem: AllocateArchiveReadBuffers implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* destructor;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct Worker
{
    byte reserved[0x30];
    byte* data;
    byte pad[0x18];
};

struct ArchiveReader
{
    byte reserved[0x3c];
    u32 blockSize;
    u32 count;
    byte pad[0x233c];
    Worker* workers;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140398950 symbol=AllocateArchiveReadBuffers_140398950 status=cleaned name=AllocateArchiveReadBuffers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AllocateArchiveReadBuffers_140398950(ArchiveReader* reader, u32 count)
{
    Allocator* allocator = g_Allocator_14D40B538;
    reader->count = count;
    const u32 blockSize = 0x100000;
    size_t bytes = count * blockSize;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* chunk = static_cast<byte*>(allocator->methods->Allocate(allocator, bytes));
    Clear_14119FFD0(chunk, 0, reader->count * blockSize);
    for (u32 i = 0; i < reader->count; ++i)
    {
        reader->workers[i].data = chunk;
        chunk += blockSize;
    }
    reader->blockSize = blockSize;
}
} // namespace src_u0

// --- Merged from fr1_archive_format_path.cpp ---
namespace src_u1 {
// Source Engine filesystem: Archive_FormatPath implementation.

namespace
{
struct ArchivePath
{
    byte reserved[0x34];
    char path[512];
};
}

// @decomp va=0x14037e260 symbol=Archive_FormatPath_14037E260 status=cleaned name=Archive_FormatPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Archive_FormatPath_14037E260(ArchivePath* archive, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char* path = archive->path;
    int length = _vsnprintf(path, sizeof(archive->path), format, args);
    va_end(args);
    if (static_cast<unsigned>(length) > sizeof(archive->path) - 1)
        path[sizeof(archive->path) - 1] = 0;

    for (char* cursor = path; *cursor; ++cursor)
        if (*cursor == '/' || *cursor == '\\')
            *cursor = '\\';
}
} // namespace src_u1

// --- Merged from fr1_archive_id.cpp ---
namespace src_u2 {
// Source Engine filesystem: CBaseFileSystem::vfunc_91 (FileSystem_GetArchiveId) implementation.

namespace
{
struct Archive
{
    byte reserved[0x238];
    int identifier;
};

struct FileSystem
{
    byte reserved[0x298];
    Archive** archives;
};

extern "C" int GetMountedVPKHandle_140383950(FileSystem*, const char*);
}

// @decomp va=0x140383a20 symbol=FileSystem_GetArchiveId_140383A20 status=cleaned name=CBaseFileSystem::vfunc_91 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileSystem_GetArchiveId_140383A20(FileSystem* fs, const char* name)
{
    const int index = GetMountedVPKHandle_140383950(fs, name);
    if (index >= 0)
        return fs->archives[index]->identifier;
    return -1;
}
} // namespace src_u2

// --- Merged from fr1_archive_name.cpp ---
namespace src_u3 {
// Source Engine filesystem: CBaseFileSystem::vfunc_88 (FileSystem_GetArchiveName) implementation.

namespace
{
struct Archive
{
    byte prefix[5];
    char name[1];
};
struct FileSystem
{
    byte reserved[0x298];
    Archive** archives;
    byte pad[0x10];
    int count;
};

extern "C" void NormalizeCase_1411C1878(char*);
}

// @decomp va=0x1403836d0 symbol=FileSystem_GetArchiveName_1403836D0 status=cleaned name=CBaseFileSystem::vfunc_88 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetArchiveName_1403836D0(FileSystem* fs, int index, char* name, u32 capacity)
{
    if (index >= fs->count)
        return false;
    const size_t count = capacity;
    std::strncpy(name, fs->archives[index]->name, count);
    if (count)
        name[count - 1] = 0;
    for (char* cursor = name; *cursor; ++cursor)
        if (*cursor == '/' || *cursor == '\\')
            *cursor = '\\';
    NormalizeCase_1411C1878(name);
    return true;
}
} // namespace src_u3

// --- Merged from fr1_begin_map_large.cpp ---
namespace src_u4 {
// Source Engine filesystem: CBaseFileSystem::vfunc_94 (BeginMapAccess) implementation.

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
} // namespace src_u4

// --- Merged from fr1_clear_search_state.cpp ---
namespace src_u5 {
// Source Engine filesystem: SearchState_Clear implementation.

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

struct SearchState
{
    void* items;
    size_t capacity;
    ptrdiff_t growth;
    u64 count;
    u64 cursor;
    bool active;
    u64 current;
    u64 next;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x14037dbb0 symbol=SearchState_Clear_14037DBB0 status=cleaned name=SearchState_Clear subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SearchState_Clear_14037DBB0(SearchState* state)
{
    state->count = 0;
    state->cursor = 0;
    state->next = 0;
    state->current = 0;
    state->active = false;

    if (state->growth >= 0)
    {
        void* items = state->items;
        if (items)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                items = state->items;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, items);
            state->items = nullptr;
        }
        state->capacity = 0;
    }
}
} // namespace src_u5

// --- Merged from fr1_create_zip_temp_file.cpp ---
namespace src_u6 {
// Source Engine filesystem: CreateZipTempFile implementation.

namespace
{
struct DirectoryName
{
    const char* text;
    byte reserved[16];
    size_t lengthWithTerminator;
};

struct SystemTime
{
    u16 year;
    u16 month;
    u16 dayOfWeek;
    u16 day;
    u16 hour;
    u16 minute;
    u16 second;
    u16 milliseconds;
};
}

extern "C" char* TemporaryName_1411C0580(char*);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void Error_140464C60(const char*, ...);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int Print_1401DBD00(char*, const char*, ...);
extern "C" void SetText_14047FA30(void*, const char*, size_t);
extern "C" __declspec(dllimport) void GetLocalTime(SystemTime*);
extern "C" __declspec(dllimport) intptr_t CreateFileA(const char*, u32, u32, void*, u32, u32, void*);

namespace
{
FORCEINLINE void NormalizeSlashes(char* path)
{
    for (; *path; ++path)
        if (*path == '/' || *path == '\\')
            *path = '\\';
}

template<size_t N>
FORCEINLINE void AppendSlash(char (&path)[N])
{
    ptrdiff_t len = strlen(path);
    if (len > 0 && path[len - 1] != '\\' && path[len - 1] != '/')
    {
        if (len + 1 >= static_cast<ptrdiff_t>(N))
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[len] = '\\';
        path[len + 1] = 0;
    }
}

template<size_t N>
FORCEINLINE void AppendPath(char (&out)[N], const char* name)
{
    size_t used = strlen(out);
    size_t count = strlen(name);
    if (used + count >= N)
        count = N - used - 1;
    if (count)
        Append_1411C1A80(out, name, count)[N - 1] = 0;
}
}

// @decomp va=0x14038f110 symbol=CreateZipTempFile_14038F110 status=cleaned name=CreateZipTempFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE intptr_t CreateZipTempFile_14038F110(DirectoryName* directory, void* output)
{
    char path[260];
    size_t length = directory->lengthWithTerminator;
    if ((length ? length - 1 : 0) == 0)
    {
        char* temporary = TemporaryName_1411C0580(nullptr);
        if (!temporary)
            return -1;
        if (*temporary == '\\')
            ++temporary;
        if (temporary[strlen(temporary) - 1] == '.')
            temporary[strlen(temporary) - 1] = 0;
        Format_14047CBE0(path, sizeof(path), "_%s.tmp", temporary);
    }
    else
    {
        SystemTime time;
        GetLocalTime(&time);
        char name[260];
        Print_1401DBD00(name, "%d_%d_%d_%d_%d.tmp", time.day, time.hour, time.minute, time.second, time.milliseconds);

        const char* basePath = g_EmptyPath_141324120;
        if (directory->lengthWithTerminator)
            basePath = directory->text;
        CopyText_1411BD6D0(path, basePath, sizeof(path));
        path[sizeof(path) - 1] = 0;
        NormalizeSlashes(path);
        AppendSlash(path);
        AppendPath(path, name);
        NormalizeSlashes(path);
    }

    SetText_14047FA30(output, path, strlen(path) + 1);
    return CreateFileA(path, 0xc0000000u, 0, nullptr, 2, 0x80, nullptr);
}
} // namespace src_u6

// --- Merged from fr1_current_directory.cpp ---
namespace src_u7 {
// Source Engine filesystem: CBaseFileSystem::vfunc_40 (FileSystem_GetCurrentDirectory) implementation.

extern "C" __declspec(dllimport) u32 GetCurrentDirectoryA(u32, char*);

// @decomp va=0x14038bd90 symbol=FileSystem_GetCurrentDirectory_14038BD90 status=cleaned name=CBaseFileSystem::vfunc_40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetCurrentDirectory_14038BD90(void*, char* path, u32 capacity)
{
    if (!GetCurrentDirectoryA(capacity, path))
        return false;
    for (char* cursor = path; *cursor; ++cursor)
        if (*cursor == '/' || *cursor == '\\')
            *cursor = '\\';
    size_t length = std::strlen(path);
    if (path[length - 1] == '\\')
        path[length - 1] = 0;
    return true;
}
} // namespace src_u7

// --- Merged from fr1_destroy_zip_storage.cpp ---
namespace src_u8 {
// Source Engine filesystem: DestroyZipStorage implementation.

namespace
{
struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t growth;
    size_t count;
};

struct ZipStorage
{
    byte reserved[0x10];
    void* compare;
    void* entries;
    size_t entryCapacity;
    ptrdiff_t entryGrowth;
    byte pad30[8];
    int freeHead;
    int lastEntry;
    byte pad40[8];
    bool active;
    byte pad49[0xf];
    Storage offsets;
    Storage sizes;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void CZipTemp_Reset(ZipStorage*);
extern "C" void Zip_RemoveAll_1403928F0(void*);

FORCEINLINE void Purge(void*& data, size_t& capacity, ptrdiff_t growth)
{
    if (growth >= 0)
    {
        void* allocation = data;
        if (allocation)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                allocation = data;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
            data = nullptr;
        }
        capacity = 0;
    }
}
}

// @decomp va=0x14038f530 symbol=DestroyZipStorage_14038F530 status=cleaned name=DestroyZipStorage subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyZipStorage_14038F530(void* opaque)
{
    auto* storage = static_cast<ZipStorage*>(opaque);
    storage->active = false;
    CZipTemp_Reset(storage);
    storage->sizes.count = 0;
    Purge(storage->sizes.data, storage->sizes.capacity, storage->sizes.growth);
    storage->offsets.count = 0;
    Purge(storage->offsets.data, storage->offsets.capacity, storage->offsets.growth);
    Zip_RemoveAll_1403928F0(&storage->compare);
    storage->freeHead = -1;
    Purge(storage->entries, storage->entryCapacity, storage->entryGrowth);
    storage->lastEntry = -1;
    Purge(storage->entries, storage->entryCapacity, storage->entryGrowth);
}
} // namespace src_u8

// --- Merged from fr1_dispatch_callbacks.cpp ---
namespace src_u9 {
// Source Engine filesystem: CBaseFileSystem::vfunc_57 (FileSystem_DispatchCallbacks) implementation.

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
} // namespace src_u9

// --- Merged from fr1_file_handle_size.cpp ---
namespace src_u10 {
// Source Engine filesystem: CBaseFileSystem::vfunc_7 (FileSystem_GetHandleSize) implementation.

namespace
{
struct FileBackend
{
    byte reserved[0x18];
    s64 size;
};

struct FileHandle
{
    byte reserved[0x10];
    FileBackend* backend;
    int packIndex;
    byte reserved1C[12];
    s64 packSize;
    byte reserved30[0x38];
    s64 archiveSize;
    byte reserved70[8];
    void* archive;
};
}

// @decomp va=0x140387540 symbol=FileSystem_GetHandleSize_140387540 status=cleaned name=CBaseFileSystem::vfunc_7 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 FileSystem_GetHandleSize_140387540(void*, FileHandle* file)
{
    if (!file)
        return 0;
    s64 size = -1;
    if (file->packIndex != size)
        return file->packSize;
    if (file->archive)
        return file->archiveSize;
    if (file->backend)
        size = file->backend->size;
    return size;
}
} // namespace src_u10

// --- Merged from fr1_file_type.cpp ---
namespace src_u11 {
// Source Engine filesystem: CBaseFileSystem::vfunc_67 (FileSystem_GetFileType) implementation.

namespace
{
struct ShellFileInfo
{
    void* icon;
    int iconIndex;
    u32 attributes;
    wchar_t displayName[260];
    wchar_t typeName[80];
};

extern "C" __declspec(dllimport) int MultiByteToWideChar(u32, u32, const char*, int, wchar_t*, int);
extern "C" __declspec(dllimport) uintptr_t SHGetFileInfoW(const wchar_t*, u32, ShellFileInfo*, u32, u32);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" int FormatWide_14047CAC0(wchar_t*, size_t, const wchar_t*, ...);
}

// @decomp va=0x14038caf0 symbol=FileSystem_GetFileType_14038CAF0 status=cleaned name=CBaseFileSystem::vfunc_67 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetFileType_14038CAF0(void*, const char* path, wchar_t* out, size_t bytes)
{
    wchar_t widePath[512];
    MultiByteToWideChar(65001, 0, path, -1, widePath, 512);
    widePath[511] = 0;
    ShellFileInfo info;
    Clear_14119FFD0(&info, 0, sizeof(info));
    bool foundType;
    if (SHGetFileInfoW(widePath, 0, &info, sizeof(info), 0x400))
    {
        bytes /= sizeof(wchar_t);
        std::wcsncpy(out, info.typeName, bytes);
        foundType = true;
        goto terminate;
    }

    char extension[32];
    extension[0] = 0;
    const char* suffix;
    if (path && *path)
    {
        suffix = path + std::strlen(path) - 1;
        while (suffix != path)
        {
            if (suffix[-1] == '.')
                goto found;
            --suffix;
        }
        goto render;
found:
        if (suffix == path)
            goto render;
        if (*suffix == '\\')
            goto render;
        if (*suffix == '/')
            goto render;
        goto copy;
    }
    else
        suffix = path;
copy:
    if (suffix)
    {
        std::strncpy(extension, suffix, sizeof(extension));
        extension[sizeof(extension) - 1] = 0;
    }

render:
    bytes /= sizeof(wchar_t);
    FormatWide_14047CAC0(out, bytes - 1, L".%S", extension);
    foundType = false;
terminate:
    out[bytes - 1] = 0;
    return foundType;
}
} // namespace src_u11

// --- Merged from fr1_format_time.cpp ---
namespace src_u12 {
// Source Engine filesystem: CBaseFileSystem::vfunc_24 (FileSystem_FormatTime) implementation.

extern "C" const char* TimeString_1411BFB24(const s64*);

// @decomp va=0x140388470 symbol=FileSystem_FormatTime_140388470 status=cleaned name=CBaseFileSystem::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_FormatTime_140388470(void*, char* text, ptrdiff_t capacity, int stamp)
{
    s64 time = stamp;
    const char* rendered = TimeString_1411BFB24(&time);
    std::strncpy(text, rendered, capacity);
    if (capacity > 0)
        text[capacity - 1] = 0;
    size_t length = std::strlen(text);
    if (text[length - 1] == '\n')
        text[length - 1] = 0;
    text[capacity - 1] = 0;
}
} // namespace src_u12

// --- Merged from fr1_free_optimal_buffer.cpp ---
namespace src_u13 {
// Source Engine filesystem: CFileSystem_Stdio::vfunc_71 (FileSystemStdio_FreeOptimalBuffer) implementation.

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

extern "C" bool SupportsAlignedIo_14038DC60();
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" void FreeAligned_1401D1D80(void*);
}

// @decomp va=0x14038df60 symbol=FileSystemStdio_FreeOptimalBuffer_14038DF60 status=cleaned name=CFileSystem_Stdio::vfunc_71 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystemStdio_FreeOptimalBuffer_14038DF60(void*, void* memory)
{
    if (!SupportsAlignedIo_14038DC60())
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = InitAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
    }
    else if (memory)
        FreeAligned_1401D1D80(memory);
}
} // namespace src_u13

// --- Merged from fr1_intern_path_symbol.cpp ---
namespace src_u14 {
// Source Engine filesystem: CBaseFileSystem::vfunc_41 (FileSystem_GetPathSymbol) implementation.

namespace
{
union SymbolLock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct PathSymbolTable
{
    byte directories[0x50];
    byte filenames[0x50];
    SymbolLock lock;
};

struct FileSystem
{
    byte reserved[0x1f0];
    PathSymbolTable symbols;
};

extern "C" u32 LookupPathSymbol_140480740(PathSymbolTable*, const char*);
extern "C" bool NormalizePath_14047D2E0(char*, char);
extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" void LockSlow_1404630A0(SymbolLock*);
extern "C" u16 InsertSymbol_14047C220(void*, const char*);
}

// @decomp va=0x14038c630 symbol=FileSystem_GetPathSymbol_14038C630 status=cleaned name=CBaseFileSystem::vfunc_41 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 FileSystem_GetPathSymbol_14038C630(FileSystem* fs, const char* path)
{
    auto& table = fs->symbols;
    u32 existing;
    if (!path)
    {
        existing = 0;
        goto done;
    }
    existing = LookupPathSymbol_140480740(&table, path);
    if (existing)
        goto done;

    {

        char fullPath[260];
        char directory[260];
        char filename[260];
        std::strncpy(fullPath, path, sizeof(fullPath));
        fullPath[sizeof(fullPath) - 1] = 0;
        NormalizePath_14047D2E0(fullPath, '\\');
        NormalizeCase_1411C1878(fullPath);

        const size_t length = std::strlen(fullPath);
        const char* end = fullPath + (length ? length - 1 : 0);
        while (end != fullPath)
        {
            char previous = end[-1];
            if (previous == '\\' || previous == '/')
                break;
            --end;
        }
        ptrdiff_t count = 259;
        if (end - fullPath < count)
            count = end - fullPath;
        MoveMemory_14119E100(directory, fullPath, count);
        directory[count] = 0;
        std::strncpy(filename, fullPath + std::strlen(directory), sizeof(filename));
        filename[sizeof(filename) - 1] = 0;

        auto& lock = table.lock;
        if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
            lock.owner = GetCurrentThreadId();
        else
            LockSlow_1404630A0(&lock);
        union
        {
            u16 parts[2];
            u32 combined;
        } key;
        key.parts[0] = InsertSymbol_14047C220(table.directories, directory);
        key.parts[1] = InsertSymbol_14047C220(table.filenames, filename);
        existing = key.combined;
        lock.word = 0;
    }
done:
    return existing;
}
} // namespace src_u14

// --- Merged from fr1_is_file_writable.cpp ---
namespace src_u15 {
// Source Engine filesystem: CBaseFileSystem::vfunc_11 (IsFileWritable) implementation.

namespace
{
union FileNameParameter
{
    const char* name;
    u16 symbol;
};
struct FileStat
{
    byte prefix[6];
    u16 mode;
    u64 reserved[5];
};

struct FileSystem
{
    struct Ops
    {
        void* reserved[121];
        int (*Stat)(FileSystem*, const char*, FileStat*);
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

// @decomp va=0x1403885a0 symbol=IsFileWritable_1403885A0 status=cleaned name=CBaseFileSystem::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool IsFileWritable_1403885A0(byte* base, FileNameParameter input, const char* pathID)
{
    FileStat stat;
    char pathIDBuffer[260];
    pathIDBuffer[0] = 0;
    if (input.name)
        ParsePathID_140386B30(reinterpret_cast<FileSystem*>(base - 8), &input.name, &pathID, pathIDBuffer);

    if (IsAbsolute(input.name))
    {
        const auto* ops = *reinterpret_cast<const FileSystem::Ops* const*>(base - 8);
        return ops->Stat(reinterpret_cast<FileSystem*>(base - 8), input.name, &stat) != -1 && (stat.mode & 0x80);
    }

    FileSystem* fs = reinterpret_cast<FileSystem*>(base - 8);
    Search search;
    BeginSearch_14037DD80(&search, fs, &input.name, pathID, 1);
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
        const char* file = input.name;
        // Reuse the path argument storage for the directory symbol.
        do
        {
            input.symbol = current->symbol;
            const char* path = String_14033D690(&g_PathSymbols_1635A3C10, &input.symbol);
            char fullPath[512];
            Format_14047CBE0(fullPath, sizeof(fullPath), "%s%s", path, file);
            NormalizeSlashes(fullPath);
            if (fs->ops->Stat(fs, fullPath, &stat) != -1 && (stat.mode & 0x80))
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
} // namespace src_u15

// --- Merged from fr1_notify_archive_read.cpp ---
namespace src_u16 {
// Source Engine filesystem: NotifyArchiveRead implementation.

namespace
{
struct ReadRequest
{
    byte reserved[0x68];
    bool pending;
};

extern "C" byte g_ReadLock_14C199F00[];
extern "C" byte g_ReadCondition_14C199EC0[];
extern "C" int g_PendingReads_14C199F44;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void WakeConditionVariable(void*);
}

// @decomp va=0x1403988d0 symbol=NotifyArchiveRead_1403988D0 status=cleaned name=NotifyArchiveRead subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void NotifyArchiveRead_1403988D0(ReadRequest* request, bool pending)
{
    bool signal = false;
    AcquireSRWLockExclusive(g_ReadLock_14C199F00);
    if (g_PendingReads_14C199F44 == 0)
        signal = true;
    ++g_PendingReads_14C199F44;
    request->pending = pending;
    ReleaseSRWLockExclusive(g_ReadLock_14C199F00);
    if (signal)
        WakeConditionVariable(g_ReadCondition_14C199EC0);
}
} // namespace src_u16

// --- Merged from fr1_open_file_description.cpp ---
namespace src_u17 {
// Source Engine filesystem: OpenRecord_CopyDescription implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* destructor;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct OpenRecord
{
    void* handle;
    char* description;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x14038be30 symbol=OpenRecord_CopyDescription_14038BE30 status=cleaned name=OpenRecord_CopyDescription subsys=files_and_rpak
extern "C" DECOMP_NOINLINE OpenRecord* OpenRecord_CopyDescription_14038BE30(OpenRecord* destination, const OpenRecord* source)
{
    size_t count = std::strlen(source->description) + 1;
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    char* description = static_cast<char*>(allocator->methods->Allocate(allocator, count));
    destination->description = description;
    std::strncpy(description, source->description, count);
    if (static_cast<ptrdiff_t>(count) > 0)
        description[count - 1] = 0;
    return destination;
}
} // namespace src_u17

// --- Merged from fr1_open_readonly.cpp ---
namespace src_u18 {
// Source Engine filesystem: OpenReadOnlyFile implementation.

namespace
{
struct ConVar
{
    byte reserved[0x6c];
    int value;
};

union OpenParameter
{
    const char* mode;
    u64 length;
    struct
    {
        u32 low;
        u32 high;
    } parts;
};

struct alignas(8) FileAttributes
{
    byte reserved[0x1c];
    u32 high;
    u32 low;
};

struct ReadOnlyFile
{
    const void* methods;
    s64 cursor;
    u64 length;
    intptr_t alignedHandle;
    intptr_t streamHandle;
    byte lock[0x28];
    u32 sectorSize;
    bool overlapped;
};

struct Allocator
{
    struct Methods
    {
        void* unused;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
}

extern "C" ConVar* g_FileSystemUnbuffered_141877168;
extern "C" ConVar* g_FileSystemOverlapped_1418772A8;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" const void* g_ReadOnlyFileVTable_141356598[];
extern "C" bool SupportsAlignedIo_14038DC60();
extern "C" u32 QuerySectorSize_14038E640(const char*);
extern "C" __declspec(dllimport) intptr_t CreateFileA(const char*, u32, u32, void*, u32, u32, void*);
extern "C" __declspec(dllimport) int GetFileAttributesExA(const char*, int, FileAttributes*);
extern "C" __declspec(dllimport) int CloseHandle(intptr_t);
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, u32);

namespace
{
FORCEINLINE intptr_t OpenHandle(const char* path, u32 flags, u64& size, OpenParameter& mode, FileAttributes& attributes)
{
    intptr_t handle = CreateFileA(path, 0x80000000u, 1, nullptr, 3, flags, nullptr);
    if (handle != -1 && !size)
    {
        if (!GetFileAttributesExA(path, 0, &attributes))
        {
            CloseHandle(handle);
            handle = -1;
        }
        mode.parts.high = attributes.high;
        mode.parts.low = attributes.low;
        size = mode.length;
    }
    return handle;
}
}

// @decomp va=0x14038e8e0 symbol=OpenReadOnlyFile_14038E8E0 status=cleaned name=OpenReadOnlyFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ReadOnlyFile* OpenReadOnlyFile_14038E8E0(const char* path, OpenParameter mode, u64* length)
{
    u32 sectorSize = 0;
    const bool aligned = SupportsAlignedIo_14038DC60() && g_FileSystemUnbuffered_141877168->value &&
        (sectorSize = QuerySectorSize_14038E640(path));
    const int overlapped = g_FileSystemOverlapped_1418772A8->value;
    const bool async = overlapped != 0;
    intptr_t alignedHandle = -1;
    u64 size = 0;
    FileAttributes attributes[2];
    if (aligned)
    {
        alignedHandle = OpenHandle(path, 0x20000080, size, mode, attributes[0]);
        if (alignedHandle == -1)
            return nullptr;
    }
    intptr_t stream = OpenHandle(path, !overlapped ? 0x80 : 0x40000080, size, mode, attributes[1]);

    if (stream == -1)
    {
        if (alignedHandle != -1)
            CloseHandle(alignedHandle);
        return nullptr;
    }

    if (length)
        *length = size;
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* file = static_cast<ReadOnlyFile*>(allocator->methods->Allocate(allocator, sizeof(ReadOnlyFile)));
    if (file)
    {
        file->methods = g_ReadOnlyFileVTable_141356598;
        file->cursor = 0;
        file->length = size;
        file->alignedHandle = alignedHandle;
        file->streamHandle = stream;
        InitializeCriticalSectionAndSpinCount(file->lock, 4000);
        file->overlapped = async;
        file->sectorSize = sectorSize ? sectorSize : 1;
    }
    else
        file = nullptr;
    return file;
}
} // namespace src_u18

// --- Merged from fr1_pack_file_destroy.cpp ---
namespace src_u19 {
// Source Engine filesystem: DestroyPack implementation.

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

struct PackFile;
struct FileSystem
{
    struct Methods
    {
        void* slots[110];
        void (*Close)(FileSystem*, void*);
    }* methods;
    byte reserved[0x138];
    PackFile** packs;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

struct PackFile
{
    const void* methods;
    byte reserved08[8];
    byte mutex[0x38];
    void* records;
    size_t capacity;
    ptrdiff_t growth;
    size_t count;
    byte reserved68[0xc];
    int openFiles;
    void* file;
    byte reserved80[0x58];
    FileSystem* fs;
};

extern "C" const void* g_PackVTable_141355F40[];
extern "C" const void* g_BaseVTable_141324D00[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" void Warning_140464C60(const char*, ...);
extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
}

// @decomp va=0x14037e130 symbol=DestroyPack_14037E130 status=cleaned name=DestroyPack subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyPack_14037E130(PackFile* pack)
{
    pack->methods = g_PackVTable_141355F40;
    if (pack->openFiles)
        Warning_140464C60("Closing pack file with %d open files!\n", pack->openFiles);
    if (pack->file)
    {
        pack->fs->methods->Close(pack->fs, pack->file);
        pack->file = nullptr;
    }

    FileSystem* fs = pack->fs;
    int count = fs->count;
    int index = 0;
    if (count > 0)
    {
        auto* items = fs->packs;
        auto* current = items;
        do
        {
            if (*current == pack)
                goto found;
            ++index;
            ++current;
        } while (index < count);
        goto release;
found:
        if (index != -1)
        {
            ptrdiff_t remaining = static_cast<ptrdiff_t>(count - index - 1);
            if (remaining > 0)
            {
                MoveMemory_14119E100(items + index, items + (index + 1), remaining * sizeof(*items));
                count = fs->count;
            }
            fs->count = count - 1;
        }
    }

release:
    pack->count = 0;
    if (pack->growth >= 0)
    {
        void* allocation = pack->records;
        if (allocation)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = InitAllocator_140462930();
                allocation = pack->records;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
            pack->records = nullptr;
        }
        pack->capacity = 0;
    }
    DeleteCriticalSection(pack->mutex);
    pack->methods = g_BaseVTable_141324D00;
}
} // namespace src_u19

// --- Merged from fr1_pack_path_updates.cpp ---
namespace src_u20 {
// Source Engine filesystem: CBaseFileSystem::vfunc_63 (FileSystem_UpdatePacks) and CBaseFileSystem::vfunc_64 (FileSystem_ResetPacks) implementations.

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
} // namespace src_u20

// --- Merged from fr1_pack_query_large.cpp ---
namespace src_u21 {
// Source Engine filesystem: CBaseFileSystem::vfunc_106 (QueryPack) implementation.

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
} // namespace src_u21

// --- Merged from fr1_query_sector_size.cpp ---
namespace src_u22 {
// Source Engine filesystem: QuerySectorSize implementation.

namespace
{
struct SectorCacheEntry
{
    char drive;
    u32 bytesPerSector;
};
}

extern "C" SectorCacheEntry g_SectorCache_1699EE470[4];
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" int ToUpper_1411BC5AC(int);
extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void Error_140464C60(const char*, ...);
extern "C" __declspec(dllimport) int GetDiskFreeSpaceA(const char*, u32*, u32*, u32*, u32*);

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

// @decomp va=0x14038e640 symbol=QuerySectorSize_14038E640 status=cleaned name=QuerySectorSize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 QuerySectorSize_14038E640(const char* path)
{
    if (!path[0] || !path[1] || (path[0] == '\\' && path[1] == '\\') ||
        (path[0] == '/' && path[1] == '/'))
        return 0;

    char absolute[512];
    if (path[1] != ':')
    {
        MakeAbsolutePath(absolute, path);
        path = absolute;
    }
    u32 sectorSize = 1;
    char drive = static_cast<char>(ToUpper_1411BC5AC(path[0]));
    int index = 0;
    for (; static_cast<unsigned>(index) < 4; ++index)
    {
        char cached = g_SectorCache_1699EE470[index].drive;
        if (!cached)
            break;
        if (cached == drive)
        {
            sectorSize = g_SectorCache_1699EE470[index].bytesPerSector;
            break;
        }
    }
    u32 result;
    if (sectorSize != 1)
        result = sectorSize;
    else
    {
        char root[] = "X:\\";
        root[0] = path[0];
        u32 unused;
        const bool success = GetDiskFreeSpaceA(root, &unused, &sectorSize, &unused, &unused) != 0;
        result = sectorSize;
        if (!success)
            result = 0;
        if (static_cast<unsigned>(index) < 4)
        {
            g_SectorCache_1699EE470[index].drive = drive;
            g_SectorCache_1699EE470[index].bytesPerSector = result;
        }
    }
    return result;
}
} // namespace src_u22

// --- Merged from fr1_read_only_file_delete.cpp ---
namespace src_u23 {
// Source Engine filesystem: CWin32ReadOnlyFile::vfunc_0 (Win32ReadOnlyFile_Delete) implementation.

namespace
{
struct Win32ReadOnlyFile
{
    const void* methods;
    byte reserved[0x20];
    byte mutex[0x30];
};

extern "C" const void* g_Win32ReadOnlyFileBaseVTable_141356A10[];
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x14038dc10 symbol=Win32ReadOnlyFile_Delete_14038DC10 status=cleaned name=CWin32ReadOnlyFile::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Win32ReadOnlyFile* Win32ReadOnlyFile_Delete_14038DC10(Win32ReadOnlyFile* file, unsigned flags)
{
    DeleteCriticalSection(file->mutex);
    file->methods = g_Win32ReadOnlyFileBaseVTable_141356A10;
    if (flags & 1)
        FreeStorage_14117FCF0(file, sizeof(*file));
    return file;
}
} // namespace src_u23
