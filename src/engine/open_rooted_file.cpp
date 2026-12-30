#include "tier0/pointer_bits.h"
#include <malloc.h>
#include <string.h>

namespace
{
struct FileSystem
{
    struct Methods
    {
        void* read;
        void* write;
        void* (*open)(FileSystem*, const char*, const char*, const char*, int);
    }* methods;
};
struct PathRoot
{
    char prefix[260];
};
extern "C" FileSystem* g_fs_14B35CC68;
extern "C" int g_PathRootCount_14910575C;
extern "C" PathRoot g_PathRoots_1660ABBF0[];
extern "C" bool ParseRootedPath_1401E0C80(const char*, size_t*);
extern "C" void Warning_140464C60(const char*, ...);

static FORCEINLINE void* OpenFile(const char* path)
{
    FileSystem* fs = g_fs_14B35CC68;
    return fs->methods->open(fs, path, "rb", nullptr, 0);
}
}

// @decomp va=0x1401e0e00 symbol=Open_1401E0E00 status=cleaned name=OpenRootedFile subsys=engine_core
extern "C" DECOMP_NOINLINE void* Open_1401E0E00(const char* path)
{
    size_t offset = 0;
    if (*path != '\\' && *path != '/' && !ParseRootedPath_1401E0C80(path, &offset))
    {
        void* file = OpenFile(path);
        if (!file)
            Warning_140464C60("Error opening %s", path);
        return file;
    }

    path += offset;
    for (int i = 0; i < g_PathRootCount_14910575C; ++i)
    {
        const char* prefix = PointerOps::ThroughCarry(g_PathRoots_1660ABBF0)[i].prefix;
        const size_t prefixLength = strlen(prefix);
        const size_t pathLength = strlen(path);
        auto* candidate = static_cast<char*>(_alloca((prefixLength + pathLength + 16) & ~size_t(15)));
        strcpy(candidate, PointerOps::ThroughCarry(prefix));
        strcat(candidate, path);
        if (void* file = OpenFile(candidate))
            return file;
    }
    Warning_140464C60("Error opening %s\n", path);
    return nullptr;
}
