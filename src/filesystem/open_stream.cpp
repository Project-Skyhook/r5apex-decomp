// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "tier0/platform.h"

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

struct ReadAllocator
{
    struct Methods
    {
        void* unused;
        void* (*Allocate)(ReadAllocator*, size_t);
    }* methods;
};
}

extern "C" ConVar* g_FileSystemUnbuffered_141877168;
extern "C" ConVar* g_FileSystemOverlapped_1418772A8;
extern "C" ReadAllocator* g_Allocator_14D40B538;
extern "C" ReadAllocator* CreateAllocator_140462930();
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

// @decomp va=0x14038e8e0 symbol=OpenReadOnlyFile_14038E8E0 status=cleaned linkage=internal name=OpenReadOnlyFile subsys=files_and_rpak
static DECOMP_NOINLINE ReadOnlyFile* OpenReadOnlyFile_14038E8E0(const char* path, OpenParameter, u64* length)
{
    OpenParameter mode;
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
    ReadAllocator* allocator = g_Allocator_14D40B538;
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

namespace
{
struct FileStream
{
    void* vtbl;
    void* fp;
    bool  writable;
};

struct StatBuf
{
    u8  pad_00[0x14];
    s32 size14;
    u8  pad_18[0x18];
};

} // namespace

extern "C" {
extern ConVar* g_UseReadOnlyFile_1418773E8;
extern void*      g_FileStreamVtbl_141356a88;

void* __fastcall OpenStream_1411B2A54(const char* path, const char* mode);
char* __fastcall FindCharacter_14119E744(const char* s, s32 ch);
s32   __fastcall Stat_1411BA30C(const char* path, StatBuf* st);
}

// @decomp va=0x14038dfc0 symbol=CFileSystem_Stdio_vfunc_108 status=cleaned name=CFileSystem_Stdio::vfunc_108 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE FileStream* CFileSystem_Stdio_vfunc_108(void*, const char* path, const char* mode, s32, s64* outSize)
{
    if (mode[0] == 'r' && mode[1] == 'b' && mode[2] == '\0' && g_UseReadOnlyFile_1418773E8->value != 0)
        return reinterpret_cast<FileStream*>(OpenReadOnlyFile_14038E8E0(path, OpenParameter{mode}, reinterpret_cast<u64*>(outSize)));

    FileStream* stream;
    {
        void* fp = OpenStream_1411B2A54(path, mode);
        if (!fp)
            goto failed;

        bool writable = false;
        if (FindCharacter_14119E744(mode, 'w') || FindCharacter_14119E744(mode, 'a'))
            writable = true;

        if (outSize)
        {
            StatBuf st;
            if (Stat_1411BA30C(path, &st) == 0)
                *outSize = st.size14;
        }

        ReadAllocator* alloc = g_Allocator_14D40B538;
        if (!alloc)
        {
            alloc = CreateAllocator_140462930();
            g_Allocator_14D40B538 = alloc;
        }
        stream = static_cast<FileStream*>(alloc->methods->Allocate(alloc, sizeof(FileStream)));
        if (!stream)
            goto failed;
        stream->vtbl = &g_FileStreamVtbl_141356a88;
        stream->fp = fp;
        stream->writable = writable;
        goto done;
    }
failed:
    stream = nullptr;
done:
    return stream;
}
