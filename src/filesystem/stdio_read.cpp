// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct FileSystem;
struct OpenRecord
{
    void* handle;
    char* description;
};

struct FileSystem
{
    byte prefix[0x190];
    byte lock[0x30];
    OpenRecord* records;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    int reserved;
    int logLevel;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

}

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" u32 g_FileSystemThread_1641E443C;
extern "C" double Plat_FloatTime();
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" OpenRecord* OpenRecord_CopyDescription_14038BE30(OpenRecord*, const OpenRecord*);
extern "C" void CBaseFileSystem_Warning(FileSystem*, int, const char*, ...);

namespace
{
FORCEINLINE void FreeDescription(void* description)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, description);
}
}

// 0x14037f7e0. Tell() is evaluated even though logging ignores the position.
static DECOMP_NOINLINE void LogFileRead_14037F7E0(FileSystem* fs, s64, s64 bytes, void* handle, bool quiet)
{
    if (!handle)
        return;

    EnterCriticalSection(fs->lock);
    const OpenRecord key = { handle, nullptr };
    int index = 0;
    for (; index < fs->count; ++index)
        if (key.handle == fs->records[index].handle)
            break;

    if (index >= fs->count)
    {
        if (fs->logLevel < 4)
            CBaseFileSystem_Warning(fs, 4, "Tried to read %i bytes from unknown file pointer %p\n", int(bytes), handle);
    }
    else
    {
        const OpenRecord* entry = &fs->records[index];
        OpenRecord record = { entry->handle, nullptr };
        if (entry->description)
            OpenRecord_CopyDescription_14038BE30(&record, entry);
        if (!quiet && fs->logLevel < 4)
        {
            const char* name = record.description ? record.description : "???";
            bool mainThread = GetCurrentThreadId() == g_FileSystemThread_1641E443C;
            double time = Plat_FloatTime();
            const char* thread = mainThread ? "" : "[a]";
            CBaseFileSystem_Warning(fs, 4, "---FS%s:  read %s %i %p (%.3f)\n", thread, name, int(bytes), handle, time);
        }
        FreeDescription(record.description);
    }
    FreeDescription(key.description);
    LeaveCriticalSection(fs->lock);
}

struct ReadStream
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual s64 Tell() = 0;
    virtual int Eof() = 0;
    virtual s64 Read(void*, s64, s64) = 0;
};

// @decomp va=0x14038e250 symbol=FileSystem_Stdio_Read_14038E250 status=cleaned name=CFileSystem_Stdio::vfunc_114 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 FileSystem_Stdio_Read_14038E250(FileSystem* fs, void* dest, s64 capacity, s64 length, ReadStream* stream)
{
    LogFileRead_14037F7E0(fs, stream->Tell(), length, stream, true);
    s64 bytes = stream->Read(dest, capacity, length);
    LogFileRead_14037F7E0(fs, stream->Tell(), bytes, stream, false);
    return bytes;
}
