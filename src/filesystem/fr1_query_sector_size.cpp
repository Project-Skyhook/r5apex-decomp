// Source Engine filesystem: QuerySectorSize implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct SectorCacheEntry
{
    char drive;
    u32 bytesPerSector;
};
}

extern "C" SectorCacheEntry g_SectorCache_1699EE470[4];
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" int ToUpper_1411BC5AC(int);
extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void Error_140464C60(const char*, ...);
extern "C" __declspec(dllimport) int GetDiskFreeSpaceA(const char*, u32*, u32*, u32*, u32*);

namespace
{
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

template <size_t N>
FORCEINLINE void MakeAbsolutePath(char (&out)[N], const char* path)
{
    if (IsAbsolute(path))
    {
        CopyText_1411BD6D0(out, path, N);
        out[N - 1] = 0;
    }
    else
    {
        if (!Cwd_1411BA754(out, N))
            Error_140464C60("V_MakeAbsolutePath: _getcwd failed.");

        const ptrdiff_t len = strlen(out);
        if (len > 0 && out[len - 1] != '\\' && out[len - 1] != '/')
        {
            if (len + 1 >= static_cast<ptrdiff_t>(N))
                Error_140464C60("V_AppendSlash: ran out of space on %s.", out);
            out[len] = '\\';
            out[len + 1] = 0;
        }
        size_t used = strlen(out);
        size_t count = strlen(path);
        if (used + count >= N)
            count = N - used - 1;
        if (count)
            Append_1411C1A80(out, path, count)[N - 1] = 0;
    }
    if (!V_RemoveDotSlashes_14047D2E0(out, '\\'))
        Error_140464C60("V_MakeAbsolutePath: tried to \"..\" past the root.");
    NormalizeSlashes(out);
}
}

// @decomp va=0x14038e640 symbol=QuerySectorSize_14038E640 status=cleaned name=QuerySectorSize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 QuerySectorSize_14038E640(const char* path)
{
    if (!path[0] || !path[1] || (path[0] == '\\' && path[1] == '\\') ||
        (path[0] == '/' && path[1] == '/'))
        return 0;

    char absolute[512];
    if (path[1] != ':')
    {
        MakeAbsolutePath(absolute, path);
        path = absolute;
    }
    u32 sectorSize = 1;
    char drive = static_cast<char>(ToUpper_1411BC5AC(path[0]));
    int index = 0;
    for (; static_cast<unsigned>(index) < 4; ++index)
    {
        char cached = g_SectorCache_1699EE470[index].drive;
        if (!cached)
            break;
        if (cached == drive)
        {
            sectorSize = g_SectorCache_1699EE470[index].bytesPerSector;
            break;
        }
    }
    u32 result;
    if (sectorSize != 1)
        result = sectorSize;
    else
    {
        char root[] = "X:\\";
        root[0] = path[0];
        u32 unused;
        const bool success = GetDiskFreeSpaceA(root, &unused, &sectorSize, &unused, &unused) != 0;
        result = sectorSize;
        if (!success)
            result = 0;
        if (static_cast<unsigned>(index) < 4)
        {
            g_SectorCache_1699EE470[index].drive = drive;
            g_SectorCache_1699EE470[index].bytesPerSector = result;
        }
    }
    return result;
}
