#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* destroy;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
struct alignas(8) AsyncFile
{
    int handle;
    byte state[64];
};
struct FileSystem
{
    struct Methods
    {
        void* slots[108];
        void* (*Open)(FileSystem*, const char*, const char*, int, void*);
    }* methods;
};
struct Pack
{
    struct Methods
    {
        void* slots[4];
        bool (*Find)(Pack*, const char*, int*, size_t*, size_t*);
    }* methods;
    long refs;
    byte reserved[4];
    byte lock[0x38];
    const char* path;
    size_t capacity, grow, length;
    byte padding[0xc];
    int users;
    void* file;
    AsyncFile async;
    byte padding2[0x10];
    FileSystem* fs;
};
struct PackEntry
{
    size_t offset;
    size_t position;
    Pack* pack;
    size_t size;
    int index;
};
struct FileHandle
{
    void* methods;
    char* path;
    PackEntry* entry;
    int invalid;
    byte reserved[0x3c];
    bool stream;
    byte reserved2[0xf];
    size_t size;
    int mode;
    bool buffered;
    void* buffer;
    FileSystem* fs;
    unsigned signature;
};
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" AsyncFile* OpenAsync_14038B050(FileSystem*, AsyncFile*, const char*);
extern "C" void* TrackFile_14037F2C0(FileSystem*, const char*, const char*, void*);
extern "C" char g_Empty_141324120[];
extern "C" char g_ReadBinary_141323CD0[];
extern "C" char g_Mode_1413559B0[];
extern "C" byte g_FileHandleVtable_141355F30[];
extern "C" char* FindCharacter_14119E548(const char*, const char*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

namespace
{
FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}
}

// @decomp va=0x140380770 symbol=OpenPackEntry_140380770 status=cleaned name=CPackFile::OpenEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE FileHandle* OpenPackEntry_140380770(Pack* pack, const char* path, const char* mode)
{
    int index;
    size_t offset;
    size_t size;
    if (pack->methods->Find(pack, path, &index, &offset, &size))
    {
        EnterCriticalSection(pack->lock);
        if (!pack->users && !pack->file && pack->async.handle == -1)
        {
            AsyncFile file;
            pack->async = *OpenAsync_14038B050(pack->fs, &file, path);
            if (pack->async.handle == -1)
            {
                const char* packPath = g_Empty_141324120;
                if (pack->length)
                    packPath = pack->path;
                FileSystem* fs = pack->fs;
                void* file = fs->methods->Open(fs, packPath, g_ReadBinary_141323CD0, 0, nullptr);
                pack->file = file ? TrackFile_14037F2C0(fs, packPath, g_ReadBinary_141323CD0, file) : nullptr;
            }
        }
        ++pack->users;
        LeaveCriticalSection(pack->lock);

        Allocator* allocator = GetAllocator();
        auto* entry = static_cast<PackEntry*>(allocator->methods->Allocate(allocator, sizeof(PackEntry)));
        if (entry)
        {
            size_t entrySize = size;
            size_t entryOffset = offset;
            int entryIndex = index;
            _ReadWriteBarrier();
            entry->offset = entryOffset;
            entry->size = entrySize;
            entry->pack = pack;
            entry->index = entryIndex;
            entry->position = 0;
            _InterlockedIncrement(&pack->refs);
        }
        else
            entry = nullptr;

        // Keep the pack, path and handle live across allocation.
        u64 packAddress;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(pack), &packAddress);
        pack = reinterpret_cast<Pack*>(packAddress);
        allocator = GetAllocator();
        auto* file = static_cast<FileHandle*>(allocator->methods->Allocate(allocator, sizeof(FileHandle)));
        path = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(path))));
        if (file)
        {
            FileSystem* fs = pack->fs;
            file->methods = g_FileHandleVtable_141355F30;
            file->invalid = -1;
            file->stream = false;
            file->buffered = false;
            file->signature = 0x43464861;
            file->buffer = nullptr;
            file->size = 0;
            file->mode = 0;
            file->entry = nullptr;
            _ReadWriteBarrier();
            file->fs = fs;
            file->path = nullptr;
        }
        else
            file = nullptr;
        u64 fileAddress;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(file), &fileAddress);
        file = reinterpret_cast<FileHandle*>(fileAddress);
        file->entry = entry;
        file->size = size;
        file->mode = FindCharacter_14119E548(mode, g_Mode_1413559B0) ? 1 : 2;
        _ReadWriteBarrier();
        size_t length = -1;
        while (path[++length]) {}
        allocator = GetAllocator();
        char* name = static_cast<char*>(allocator->methods->Allocate(allocator, length + 1));
        file->path = name;
        Copy_14119E100(name, path, length + 1);
        return file;
    }
    return nullptr;
}
