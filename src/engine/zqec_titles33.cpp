// Frees previous title data, reads scripts/titles.txt via the filesystem, and parses title entries.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void FileBase(const char* path, char* out, ptrdiff_t capacity)
{
    if (*path)
    {
        ptrdiff_t length = strlen(path);
        ptrdiff_t last = length - 1;
        while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
            --last;
        if (path[last] != '.')
            last = length - 1;
        else
            --last;

        ptrdiff_t first = length - 1;
        while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
            --first;
        if (first < 0 || (path[first] != '\\' && path[first] != '/'))
            first = 0;
        else
            ++first;
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;

        CopyText(out, path + first, size < capacity ? size : capacity);
    }
    else
        *out = 0;
}

namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct FileSystem
{
    struct Methods
    {
        void* slots[60];
        s64 (*ReadEx)(FileSystem*, void*, s64, s64, void*);
    }* methods;

    struct File
    {
        struct Methods
        {
            void* slots[2];
            void* (*Open)(File*, const char*, const char*, const char*, int);
            void (*Close)(File*, void*);
            void* reserved[3];
            s64 (*Size)(File*, void*);
        }* methods;
    } file;
};

struct Message
{
    char* text;
    byte reserved[80];
};
extern "C" FileSystem* g_FS_14171A598;
extern "C" void* g_Titles_14B383418;
extern "C" char g_Text_14B37DEB0[16][512];
extern "C" Message g_Messages_1417185B8[16];
extern "C" void ParseTitles_140280F30(char*, int);
extern "C" void Sys_Error(const char*, ...);
}

// @decomp va=0x140281490 symbol=LoadTitles_140281490 status=cleaned name=COM_LoadTitles subsys=engine_core
extern "C" void LoadTitles_140281490()
{
    if (g_Titles_14B383418)
    {
        VectorAllocatorInstance()->Free(g_Titles_14B383418);
        g_Titles_14B383418 = nullptr;
    }
    const char* path = "scripts/titles.txt";
    void* file = g_FS_14171A598->file.methods->Open(&g_FS_14171A598->file, path, "rb", nullptr, 0);
    if (file)
    {
        s64 size = g_FS_14171A598->file.methods->Size(&g_FS_14171A598->file, file);
        char base[128];
        FileBase(path, base, sizeof(base));
        char* data = static_cast<char*>(VectorAllocatorInstance()->Alloc(size + 1));
        if (!data)
        {
            Sys_Error("COM_LoadFile: not enough space for %s", path);
            g_FS_14171A598->file.methods->Close(&g_FS_14171A598->file, file);
        }
        else
        {
            s64 n = g_FS_14171A598->methods->ReadEx(g_FS_14171A598, data, size + 1, size, file);
            g_FS_14171A598->file.methods->Close(&g_FS_14171A598->file, file);
            data[n] = 0;
            ParseTitles_140280F30(data, int(n));
            VectorAllocatorInstance()->Free(data);
        }
    }
    for (int i = 0; i < 16; ++i)
        g_Messages_1417185B8[i].text = g_Text_14B37DEB0[i];
}
