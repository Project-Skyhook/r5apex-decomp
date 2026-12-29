// Source Engine filesystem: CBaseFileSystem::vfunc_12 (SetFileWritable) implementation.
#include "tier0/platform.h"

namespace
{
struct FileSystem
{
    struct Ops
    {
        void* reserved[122];
        int (*Chmod)(FileSystem*, const char*, int);
    }* ops;
};

struct SearchPath
{
    byte prefix[0x10];
    u16 symbol;
};

struct alignas(16) Search
{
    int index;
    byte reserved[28];
    int count;
    byte paths[28];
    int visited;
    byte pad[4];
    SearchPath fallback;
    byte rest[0x148 - sizeof(SearchPath)];
    bool active;
};

extern "C" void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
extern "C" SearchPath* NextPath_14038BF60(Search*);
extern "C" void EndSearch_140384B10(Search*);

FORCEINLINE bool IsAbsolute(const char* path)
{
    return (*path && path[1] == ':') || *path == '/' || *path == '\\';
}

FORCEINLINE void NormalizeSlashes(char* path)
{
    char ch = *path;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *path = '\\';
        ch = *++path;
    }
}
}

extern "C" void ParsePathID_140386B30(FileSystem*, const char**, const char**, char*);
extern "C" char g_PathSymbols_1635A3C10;
extern "C" const char* String_14033D690(void*, const u16*);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x1403887a0 symbol=SetFileWritable_1403887A0 status=cleaned name=CBaseFileSystem::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool SetFileWritable_1403887A0(byte* base, const char* name, bool writable, const char* pathID)
{
    int mode = (writable + 2) << 7;
    char pathIDBuffer[260];
    pathIDBuffer[0] = 0;
    if (name)
        ParsePathID_140386B30(reinterpret_cast<FileSystem*>(base - 8), &name, &pathID, pathIDBuffer);

    if (IsAbsolute(name))
    {
        const auto* ops = *reinterpret_cast<const FileSystem::Ops* const*>(base - 8);
        return ops->Chmod(reinterpret_cast<FileSystem*>(base - 8), name, mode) == 0;
    }

    FileSystem* fs = reinterpret_cast<FileSystem*>(base - 8);
    Search search;
    BeginSearch_14037DD80(&search, fs, &name, pathID, 1);
    SearchPath* current;
    if (search.count)
    {
        search.visited = 0;
        search.index = -1;
        search.active = false;
        current = NextPath_14038BF60(&search);
    }
    else
        current = &search.fallback;

    bool found;
    if (current)
    {
        const char* file = name;
        do
        {
            u16 symbol = current->symbol;
            const char* path = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
            char fullPath[512];
            Format_14047CBE0(fullPath, sizeof(fullPath), "%s%s", path, file);
            NormalizeSlashes(fullPath);
            if (fs->ops->Chmod(fs, fullPath, mode) == 0)
            {
                found = true;
                goto done;
            }
            current = NextPath_14038BF60(&search);
        } while (current);
    }
    found = false;
done:
    EndSearch_140384B10(&search);
    return found;
}


