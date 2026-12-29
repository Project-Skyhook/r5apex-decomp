// Source Engine filesystem: RemoveMountedArchive implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Archive
{
    byte prefix[5];
    char sourcePath[260];
};

struct FileSystem
{
    byte prefix[0x298];
    Archive** mounted;
    byte reserved[16];
    int count;
};
}

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void Error_140464C60(const char*, ...);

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

extern "C" char* NormalizeCase_1411C1878(char*);
extern "C" void DestroyArchive_1403946C0(Archive*);
extern "C" void FreeArchive_14117FCF0(Archive*, size_t);

// @decomp va=0x14037fc20 symbol=RemoveMountedArchive_14037FC20 status=cleaned name=RemoveMountedArchive subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RemoveMountedArchive_14037FC20(FileSystem* fs, const char* file)
{
    char path[260];
    MakeAbsolutePath(path, file);
    NormalizeCase_1411C1878(path);
    NormalizeSlashes(path);

    int index = 0;
    int count32 = fs->count;
    if (count32 <= 0)
        return;
    Archive** mounted = fs->mounted;
    ptrdiff_t entries = count32;
    Archive** cursor = mounted;
    ptrdiff_t slot = index;
    do
    {
        if (strcmp((*cursor)->sourcePath, path) == 0)
            goto matched;
        ++index;
        ++slot;
        ++cursor;
    } while (slot < entries);
    return;

matched:

    Archive* archive = mounted[index];
    static_assert(sizeof(Archive*) == 8, "The mount table stores 64-bit pointers.");
    ptrdiff_t offset = static_cast<ptrdiff_t>(index) << 3;
    if (archive)
    {
        DestroyArchive_1403946C0(archive);
        FreeArchive_14117FCF0(archive, 0x7398);
    }
    int count = fs->count;
    const ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        Archive** entries = fs->mounted;
        void* target = reinterpret_cast<byte*>(entries) + offset;
        memmove(target, entries + (index + 1), remaining * sizeof(*mounted));
        count = fs->count;
    }
    fs->count = count - 1;
}
