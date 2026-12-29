// Source Engine filesystem: CBaseFileSystem::vfunc_41 (FileSystem_GetPathSymbol) implementation.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
union SymbolLock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct PathSymbolTable
{
    byte directories[0x50];
    byte filenames[0x50];
    SymbolLock lock;
};

struct FileSystem
{
    byte reserved[0x1f0];
    PathSymbolTable symbols;
};

extern "C" u32 LookupPathSymbol_140480740(PathSymbolTable*, const char*);
extern "C" bool NormalizePath_14047D2E0(char*, char);
extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" void LockSlow_1404630A0(SymbolLock*);
extern "C" u16 InsertSymbol_14047C220(void*, const char*);
}

// @decomp va=0x14038c630 symbol=FileSystem_GetPathSymbol_14038C630 status=cleaned name=CBaseFileSystem::vfunc_41 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 FileSystem_GetPathSymbol_14038C630(FileSystem* fs, const char* path)
{
    auto& table = fs->symbols;
    u32 existing;
    if (!path)
    {
        existing = 0;
        goto done;
    }
    existing = LookupPathSymbol_140480740(&table, path);
    if (existing)
        goto done;

    {

        char fullPath[260];
        char directory[260];
        char filename[260];
        std::strncpy(fullPath, path, sizeof(fullPath));
        fullPath[sizeof(fullPath) - 1] = 0;
        NormalizePath_14047D2E0(fullPath, '\\');
        NormalizeCase_1411C1878(fullPath);

        const size_t length = std::strlen(fullPath);
        const char* end = fullPath + (length ? length - 1 : 0);
        while (end != fullPath)
        {
            char previous = end[-1];
            if (previous == '\\' || previous == '/')
                break;
            --end;
        }
        ptrdiff_t count = 259;
        if (end - fullPath < count)
            count = end - fullPath;
        MoveMemory_14119E100(directory, fullPath, count);
        directory[count] = 0;
        std::strncpy(filename, fullPath + std::strlen(directory), sizeof(filename));
        filename[sizeof(filename) - 1] = 0;

        auto& lock = table.lock;
        if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
            lock.owner = GetCurrentThreadId();
        else
            LockSlow_1404630A0(&lock);
        union
        {
            u16 parts[2];
            u32 combined;
        } key;
        key.parts[0] = InsertSymbol_14047C220(table.directories, directory);
        key.parts[1] = InsertSymbol_14047C220(table.filenames, filename);
        existing = key.combined;
        lock.word = 0;
    }
done:
    return existing;
}
