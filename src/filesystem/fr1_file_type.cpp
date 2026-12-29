// Source Engine filesystem: CBaseFileSystem::vfunc_67 (FileSystem_GetFileType) implementation.
#include "tier0/platform.h"
#include <cstring>
#include <cwchar>

namespace
{
struct ShellFileInfo
{
    void* icon;
    int iconIndex;
    u32 attributes;
    wchar_t displayName[260];
    wchar_t typeName[80];
};

extern "C" __declspec(dllimport) int MultiByteToWideChar(u32, u32, const char*, int, wchar_t*, int);
extern "C" __declspec(dllimport) uintptr_t SHGetFileInfoW(const wchar_t*, u32, ShellFileInfo*, u32, u32);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" int FormatWide_14047CAC0(wchar_t*, size_t, const wchar_t*, ...);
}

// @decomp va=0x14038caf0 symbol=FileSystem_GetFileType_14038CAF0 status=cleaned name=CBaseFileSystem::vfunc_67 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetFileType_14038CAF0(void*, const char* path, wchar_t* out, size_t bytes)
{
    wchar_t widePath[512];
    MultiByteToWideChar(65001, 0, path, -1, widePath, 512);
    widePath[511] = 0;
    ShellFileInfo info;
    Clear_14119FFD0(&info, 0, sizeof(info));
    bool foundType;
    if (SHGetFileInfoW(widePath, 0, &info, sizeof(info), 0x400))
    {
        bytes /= sizeof(wchar_t);
        std::wcsncpy(out, info.typeName, bytes);
        foundType = true;
        goto terminate;
    }

    char extension[32];
    extension[0] = 0;
    const char* suffix;
    if (path && *path)
    {
        suffix = path + std::strlen(path) - 1;
        while (suffix != path)
        {
            if (suffix[-1] == '.')
                goto found;
            --suffix;
        }
        goto render;
found:
        if (suffix == path)
            goto render;
        if (*suffix == '\\')
            goto render;
        if (*suffix == '/')
            goto render;
        goto copy;
    }
    else
        suffix = path;
copy:
    if (suffix)
    {
        std::strncpy(extension, suffix, sizeof(extension));
        extension[sizeof(extension) - 1] = 0;
    }

render:
    bytes /= sizeof(wchar_t);
    FormatWide_14047CAC0(out, bytes - 1, L".%S", extension);
    foundType = false;
terminate:
    out[bytes - 1] = 0;
    return foundType;
}
