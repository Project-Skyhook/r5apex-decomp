#include "tier0/memalloc.h"

namespace
{
struct FileSystem;
struct Handle;
struct FileSystemOps
{
    void* prefix[25];
    void (*Prepare)(FileSystem*, Handle*, int);
    void* reserved[44];
    void* (*AllocateOptimal)(FileSystem*, Handle*, s64, s64);
};

struct FileSystemIO;
struct FileSystemIOOps
{
    void* prefix[2];
    Handle* (*Open)(FileSystemIO*, const char*, const char*, const char*, int);
    void (*Close)(FileSystemIO*, Handle*);
    void (*Seek)(FileSystemIO*, Handle*, s64, int);
    void* reserved[2];
    s64 (*Size)(FileSystemIO*, Handle*);
};

struct FileSystemIO
{
    const FileSystemIOOps* ops;
};

struct FileSystem
{
    const FileSystemOps* ops;
    FileSystemIO io;
};

using AllocateCallback = void* (*)(const char*, s64);
}

extern "C" s64 FS_AlignReadSize(FileSystem*, Handle*, s64);
extern "C" s64 BaseFileSystem_Read_385980(FileSystem*, void*, s64, s64, Handle*);

// @decomp va=0x140385b10 symbol=ReadFileWithAllocator_140385B10 status=cleaned name=CBaseFileSystem::vfunc_61 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 ReadFileWithAllocator_140385B10(
    FileSystem* fs, const char* name, const char* pathID, void** output, bool terminate,
    bool optimal, s64 maxBytes, s64 offset, AllocateCallback allocate)
{
    s64 copied = 0;
    Handle* file = fs->io.ops->Open(&fs->io, name, "rb", pathID, 0);
    if (!file)
        return 0;
    fs->ops->Prepare(fs, file, 0);

    s64 bytes = fs->io.ops->Size(&fs->io, file);
    if (maxBytes > 0)
    {
        if (maxBytes < bytes)
            bytes = maxBytes;
        if (terminate)
            --bytes;
    }

    if (bytes)
    {
        s64 capacity = maxBytes;
        if (!*output)
        {
            capacity = bytes + terminate;
            union
            {
                IMemAlloc* allocator;
                AllocateCallback callback;
            } source;
            source.callback = allocate;
            if (!source.callback)
            {
                if (!optimal)
                {
                    source.allocator = g_pMemAlloc_14D40B538;
                    if (!source.allocator)
                    {
                        source.allocator = CreateGlobalMemAlloc_140462930();
                        g_pMemAlloc_14D40B538 = source.allocator;
                    }
                    void* storage = source.allocator->AllocImpl(capacity);
                    *output = storage;
                }
                else
                {
                    *output = fs->ops->AllocateOptimal(fs, file, capacity, 0);
                    capacity = FS_AlignReadSize(fs, file, capacity);
                }
            }
            else
                *output = source.callback(name, capacity);
        }

        if (offset)
            fs->io.ops->Seek(&fs->io, file, offset, 0);
        copied = BaseFileSystem_Read_385980(fs, *output, capacity, bytes, file);
        if (terminate)
            static_cast<char*>(*output)[bytes] = 0;
    }

    fs->io.ops->Close(&fs->io, file);
    return copied;
}
