// Source Engine filesystem: CBaseFileSystem::ReadFile implementation.
#include "tier0/platform.h"

namespace BufferedRead {
struct Buffer {
    u8 storage[0x29];
    u8 flags;
};
struct FileSystem {
    struct Methods {
        void* reserved[68];
        bool (*read)(FileSystem*, void*, Buffer*, u64, void*);
    }* ops;
};
struct Stdio {
    struct Methods {
        void* reserved[2];
        void* (*open)(Stdio*, const char*, const char*, const char*, int);
        void (*close)(Stdio*, void*);
        void (*seek)(Stdio*, void*, u64, int);
    }* ops;
};
extern "C" u32 g_FileNameTls_1635A3B9C;
extern "C" int (*SetTls_141296588)(u32, const char*);
}
using namespace BufferedRead;

// @decomp va=0x140385a20 symbol=BaseFileSystem_ReadFile_385A20 status=cleaned name=CBaseFileSystem::ReadFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BaseFileSystem_ReadFile_385A20(Stdio* io, const char* path, const char* pathId, Buffer* buffer, u64 limit, u64 offset, void* allocator)
{
    bool binary = !(buffer->flags & 1) || (buffer->flags & 5) == 5;
    void* file = io->ops->open(io, path, binary ? "rb" : "rt", pathId, 0);
    if (!file)
        return false;
    if (offset)
        io->ops->seek(io, file, offset, 0);
    if (allocator && g_FileNameTls_1635A3B9C != ~0u)
        SetTls_141296588(g_FileNameTls_1635A3B9C, path);
    auto* fs = reinterpret_cast<FileSystem*>(io) - 1;
    bool result = fs->ops->read(fs, file, buffer, limit, allocator);
    io->ops->close(io, file);
    return result;
}
