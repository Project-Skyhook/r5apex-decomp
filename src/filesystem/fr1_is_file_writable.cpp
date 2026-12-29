// Source Engine filesystem: CBaseFileSystem::vfunc_11 (IsFileWritable) implementation.
#include "tier0/platform.h"

namespace
{
union FileNameParameter
{
    const char* name;
    u16 symbol;
};
struct FileStat
{
    byte prefix[6];
    u16 mode;
    u64 reserved[5];
};

struct FileSystem
{
    struct Ops
    {
        void* reserved[121];
        int (*Stat)(FileSystem*, const char*, FileStat*);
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

// @decomp va=0x1403885a0 symbol=IsFileWritable_1403885A0 status=cleaned name=CBaseFileSystem::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool IsFileWritable_1403885A0(byte* base, FileNameParameter input, const char* pathID)
{
    FileStat stat;
    char pathIDBuffer[260];
    pathIDBuffer[0] = 0;
    if (input.name)
        ParsePathID_140386B30(reinterpret_cast<FileSystem*>(base - 8), &input.name, &pathID, pathIDBuffer);

    if (IsAbsolute(input.name))
    {
        const auto* ops = *reinterpret_cast<const FileSystem::Ops* const*>(base - 8);
        return ops->Stat(reinterpret_cast<FileSystem*>(base - 8), input.name, &stat) != -1 && (stat.mode & 0x80);
    }

    FileSystem* fs = reinterpret_cast<FileSystem*>(base - 8);
    Search search;
    BeginSearch_14037DD80(&search, fs, &input.name, pathID, 1);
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
        const char* file = input.name;
        // Reuse the path argument storage for the directory symbol.
        do
        {
            input.symbol = current->symbol;
            const char* path = String_14033D690(&g_PathSymbols_1635A3C10, &input.symbol);
            char fullPath[512];
            Format_14047CBE0(fullPath, sizeof(fullPath), "%s%s", path, file);
            NormalizeSlashes(fullPath);
            if (fs->ops->Stat(fs, fullPath, &stat) != -1 && (stat.mode & 0x80))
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





