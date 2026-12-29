// Source Engine engine: SetExecutablePath, GetFileSystemDLL, and LaunchVConfig helpers.
#include <process.h>
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct FileSystem
{
    void** vtable;
};
extern "C" bool g_UseProjectPath_14D40B2D0;
extern "C" const char* GetProject_140448E00();
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" int SetupError_140448E50(bool, int, const char*, ...);

FORCEINLINE void FixSlashes(char* path)
{
    for (char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '\\';
}

template<size_t N>
FORCEINLINE void StripSuffix(char* path, const char (&suffix)[N])
{
    size_t length = strlen(path);
    if (length >= N - 1)
    {
        char* tail = path + length - (N - 1);
        if (!memcmp(tail, suffix, N - 1))
            *tail = 0;
    }
}

FORCEINLINE bool GetExecutableDir(char (&path)[MAX_PATH])
{
    path[0] = 0;
    if (g_UseProjectPath_14D40B2D0)
    {
        const char* project = GetProject_140448E00();
        if (!project)
            project = getenv("VProject");
        if (!project)
            return false;
        Format_14047CBE0(path, MAX_PATH, "%s%c..%cbin%c%s", project, '\\', '\\', '\\', "x64_retail");
        return true;
    }
    if (!GetModuleFileNameA(GetModuleHandleA(nullptr), path, MAX_PATH))
        return false;
    ptrdiff_t index = strlen(path) - 1;
    if (index > 0)
    {
        while (index > 0 && path[index] != '\\' && path[index] != '/')
            --index;
        path[index] = 0;
    }
    FixSlashes(path);
    StripSuffix(path, "\\x64_retail");
    StripSuffix(path, "\\bin");
    size_t length = strlen(path);
    size_t append = 15;
    if (length + append >= MAX_PATH)
        append = MAX_PATH - 1 - length;
    if (append)
        strncat(path, "\\bin\\x64_retail", append)[MAX_PATH - 1] = 0;
    FixSlashes(path);
    return true;
}
}

// @decomp va=0x14044a440 symbol=SetExecutablePath status=cleaned name=SetExecutablePath subsys=engine_core
extern "C" DECOMP_NOINLINE int SetExecutablePath(FileSystem* fs)
{
    using Remove = void (*)(FileSystem*, const char*);
    using Add = void (*)(FileSystem*, const char*, const char*, int);
    reinterpret_cast<Remove>(fs->vtable[15])(fs, "EXECUTABLE_PATH");
    char path[MAX_PATH];
    if (!GetExecutableDir(path))
        return SetupError_140448E50(false, 3, "FileSystem_GetExecutableDir failed.");
    reinterpret_cast<Add>(fs->vtable[12])(fs, path, "EXECUTABLE_PATH", 1);
    return 0;
}

// @decomp va=0x14044a680 symbol=GetFileSystemDLL status=cleaned name=GetFileSystemDLL subsys=engine_core
extern "C" DECOMP_NOINLINE int GetFileSystemDLL(char* out, int capacity, bool* __restrict steam)
{
    *steam = false;
    char path[MAX_PATH];
    if (!GetExecutableDir(path))
        return SetupError_140448E50(false, 3, "FileSystem_GetExecutableDir failed.");
    Format_14047CBE0(out, capacity, "%s%cfilesystem_stdio.dll", path, '\\');
    return 0;
}

extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x140448b30 symbol=LaunchVConfig status=cleaned name=LaunchVConfig subsys=engine_core
extern "C" DECOMP_NOINLINE void LaunchVConfig()
{
    char path[MAX_PATH];
    GetExecutableDir(path);
    ptrdiff_t len = strlen(path);
    if (len > 0 && path[len - 1] != '\\' && path[len - 1] != '/')
    {
        if (len + 1 >= MAX_PATH)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[len] = '\\';
        path[len + 1] = 0;
    }
    size_t length = strlen(path);
    size_t append = 11;
    if (length + append >= MAX_PATH)
        append = MAX_PATH - 1 - length;
    if (append)
        strncat(path, "vconfig.exe", append)[MAX_PATH - 1] = 0;
    const char* args[] = { path, "-allowdebug", nullptr };
    _spawnv(_P_NOWAIT, path, args);
}
