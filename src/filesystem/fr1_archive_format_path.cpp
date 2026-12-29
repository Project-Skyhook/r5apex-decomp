// Source Engine filesystem: Archive_FormatPath implementation.
#include "tier0/platform.h"
#include <cstdarg>
#include <cstdio>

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
