// Source Engine filesystem: CBaseFileSystem::FPrintf implementation.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

namespace FileOutput {
struct FileSystem {
    struct Methods {
        void* reserved[115];
        s64 (*write)(FileSystem*, const void*, s64, void*);
    }* ops;
};
struct Handle {
    u8 pad[0x78];
    void* file;
    FileSystem* owner;
};
extern "C" void NotifyWrite_14037F9A0(FileSystem*, s64, void*, bool);
}
using namespace FileOutput;

// @decomp va=0x140387d20 symbol=BaseFileSystem_FPrintf_387D20 status=cleaned name=CBaseFileSystem::FPrintf subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 BaseFileSystem_FPrintf_387D20(void*, Handle* handle, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (!handle)
    {
        va_end(args);
        return 0;
    }
    char buffer[65536];
    s64 length = vsnprintf(buffer, sizeof(buffer) - 1, format, args);
    va_end(args);

    s64 written = 0;
    if (handle->file)
    {
        NotifyWrite_14037F9A0(handle->owner, length, handle->file, true);
        written = handle->owner->ops->write(handle->owner, buffer, length, handle->file);
        NotifyWrite_14037F9A0(handle->owner, length, handle->file, false);
    }
    return written;
}
