// Source Engine filesystem: CBaseFileSystem::WriteFile implementation.
#include "tier0/platform.h"
struct FileWriter
{
    virtual void Slot0() = 0;
    virtual s64 Write(const void*, s64, void*) = 0;
    virtual void* Open(const char*, const char*, const char*, int) = 0;
    virtual void Close(void*) = 0;
};

struct FileWriteBuffer
{
    void* data;
    byte pad[0x21];
    byte flags;
    s64 maxPut;
};

// @decomp va=0x140385cc0 symbol=BaseFileSystem_WriteFile_140385CC0 status=cleaned name=CBaseFileSystem::WriteFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BaseFileSystem_WriteFile_140385CC0(FileWriter* fs, const char* name, const char* path, FileWriteBuffer* buffer)
{
    const char* mode = "wb";
    if ((buffer->flags & 1) && (buffer->flags & 5) != 5)
        mode = "wt";
    void* file = fs->Open(name, mode, path, 0);
    if (!file)
        return false;
    s64 written = fs->Write(buffer->data, buffer->maxPut, file);
    fs->Close(file);
    return written != 0;
}
