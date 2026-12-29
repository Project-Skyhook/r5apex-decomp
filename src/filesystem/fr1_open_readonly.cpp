// Source Engine filesystem: OpenReadOnlyFile implementation.
#include "tier0/platform.h"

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
