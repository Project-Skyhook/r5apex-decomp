// Source Engine filesystem: file handle seek, EOF check, and buffered read operations.
#include "tier0/platform.h"

namespace {
struct Pack {
    u8 pad[0x234];
    u32 generation;
};

struct FileSystem {
    u8 pad[0x298];
    Pack** mounts;
    u8 pad2[16];
    u32 lastMount;
};

struct MemoryFile {
    u64 start;
    u64 cursor;
    void* archive;
    u64 size;
    int index;
};

struct Stdio {
    struct Methods {
        void* reserved[111];
        void (*seek)(Stdio*, void*, s64, int);
        s64 (*tell)(Stdio*, void*);
        s64 (*read)(Stdio*, void*, s64, s64, void*);
    }* ops;
};

struct Handle {
    u8 reserved[16];
    MemoryFile* memory;
    int packIndex;
    u8 pad[12];
    s64 size;
    s64 cursor;
    u8 pad2[16];
    struct Pack* pack;
    u8 padPack[16];
    u32 generation;
    int mount;
    s64 fileSize;
    u8 pad3[4];
    bool filter;
    u8 pad4[3];
    void* file;
    Stdio* owner;
};
}

// @decomp va=0x14038d080 symbol=FileHandle_Seek_38D080 status=cleaned name=FileHandle_Seek subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 FileHandle_Seek_38D080(Handle* handle, s64 offset, int origin)
{
    if (handle->packIndex != -1)
    {
        switch (origin)
        {
        case 1: offset += handle->cursor; break;
        case 2: offset += handle->size; break;
        }
        s64 result = handle->size < offset ? handle->size : offset;
        return handle->cursor = result < 0 ? 0 : result;
    }
    if (handle->file)
    {
        handle->owner->ops->seek(handle->owner, handle->file, offset, origin);
        return 0;
    }
    MemoryFile* memory = handle->memory;
    if (memory)
    {
        s64 delta = static_cast<s32>(offset);
        if (origin == 0)
            memory->cursor = delta;
        else if (origin == 1)
            memory->cursor += delta;
        else if (origin == 2)
            memory->cursor = memory->size + delta;
        if (memory->cursor > memory->size)
            memory->cursor = memory->size;
        return memory->cursor;
    }
    return -1;
}

// @decomp va=0x1403879b0 symbol=BaseFileSystem_EndOfFile_3879B0 status=cleaned name=CBaseFileSystem::EndOfFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BaseFileSystem_EndOfFile_3879B0(void*, Handle* handle)
{
    if (!handle)
        return true;

    s64 position;
    if (handle->packIndex != -1)
        position = handle->cursor;
    else if (handle->file)
        position = handle->owner->ops->tell(handle->owner, handle->file);
    else if (handle->memory)
        position = handle->memory->cursor;
    else
        position = -1;

    s64 size = -1;
    if (handle->packIndex != -1)
        size = handle->size;
    else if (handle->file)
        size = handle->fileSize;
    else if (handle->memory)
        size = handle->memory->size;
    return position >= size;
}

extern "C" s64 FileHandle_Read_38CF30(Handle*, void*, s64, s64);
extern "C" bool g_ReadFilter_14D40B2D2;
extern "C" void FilterRead_1404595B0(void*, s64*);

// @decomp va=0x140385980 symbol=BaseFileSystem_Read_385980 status=cleaned name=BaseFileSystem_Read subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 BaseFileSystem_Read_385980(FileSystem* fs, void* output, s64 capacity, s64 bytes, Handle* handle)
{
    if (!handle)
        return 0;
    if (bytes < 0)
        return 0;
    if (handle->packIndex != -1)
    {
        if (fs->lastMount < static_cast<u32>(handle->mount) ||
            fs->mounts[handle->mount] != handle->pack ||
            handle->pack->generation != handle->generation)
            return 0;
    }
    s64 copied = FileHandle_Read_38CF30(handle, output, capacity, bytes);
    if (handle->filter)
    {
        s64 adjusted = copied;
        if (g_ReadFilter_14D40B2D2)
            FilterRead_1404595B0(output, &adjusted);
        return adjusted;
    }
    return copied;
}
