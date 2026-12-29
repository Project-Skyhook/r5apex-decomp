// Source Engine filesystem: CreateZipTempFile implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct DirectoryName
{
    const char* text;
    byte reserved[16];
    size_t lengthWithTerminator;
};

struct SystemTime
{
    u16 year;
    u16 month;
    u16 dayOfWeek;
    u16 day;
    u16 hour;
    u16 minute;
    u16 second;
    u16 milliseconds;
};
}

extern "C" char* TemporaryName_1411C0580(char*);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void Error_140464C60(const char*, ...);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int Print_1401DBD00(char*, const char*, ...);
extern "C" void SetText_14047FA30(void*, const char*, size_t);
extern "C" __declspec(dllimport) void GetLocalTime(SystemTime*);
extern "C" __declspec(dllimport) intptr_t CreateFileA(const char*, u32, u32, void*, u32, u32, void*);

namespace
{
FORCEINLINE void NormalizeSlashes(char* path)
{
    for (; *path; ++path)
        if (*path == '/' || *path == '\\')
            *path = '\\';
}

template<size_t N>
FORCEINLINE void AppendSlash(char (&path)[N])
{
    ptrdiff_t len = strlen(path);
    if (len > 0 && path[len - 1] != '\\' && path[len - 1] != '/')
    {
        if (len + 1 >= static_cast<ptrdiff_t>(N))
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[len] = '\\';
        path[len + 1] = 0;
    }
}

template<size_t N>
FORCEINLINE void AppendPath(char (&out)[N], const char* name)
{
    size_t used = strlen(out);
    size_t count = strlen(name);
    if (used + count >= N)
        count = N - used - 1;
    if (count)
        Append_1411C1A80(out, name, count)[N - 1] = 0;
}
}

// @decomp va=0x14038f110 symbol=CreateZipTempFile_14038F110 status=cleaned name=CreateZipTempFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE intptr_t CreateZipTempFile_14038F110(DirectoryName* directory, void* output)
{
    char path[260];
    size_t length = directory->lengthWithTerminator;
    if ((length ? length - 1 : 0) == 0)
    {
        char* temporary = TemporaryName_1411C0580(nullptr);
        if (!temporary)
            return -1;
        if (*temporary == '\\')
            ++temporary;
        if (temporary[strlen(temporary) - 1] == '.')
            temporary[strlen(temporary) - 1] = 0;
        Format_14047CBE0(path, sizeof(path), "_%s.tmp", temporary);
    }
    else
    {
        SystemTime time;
        GetLocalTime(&time);
        char name[260];
        Print_1401DBD00(name, "%d_%d_%d_%d_%d.tmp", time.day, time.hour, time.minute, time.second, time.milliseconds);

        const char* basePath = g_EmptyPath_141324120;
        if (directory->lengthWithTerminator)
            basePath = directory->text;
        CopyText_1411BD6D0(path, basePath, sizeof(path));
        path[sizeof(path) - 1] = 0;
        NormalizeSlashes(path);
        AppendSlash(path);
        AppendPath(path, name);
        NormalizeSlashes(path);
    }

    SetText_14047FA30(output, path, strlen(path) + 1);
    return CreateFileA(path, 0xc0000000u, 0, nullptr, 2, 0x80, nullptr);
}
