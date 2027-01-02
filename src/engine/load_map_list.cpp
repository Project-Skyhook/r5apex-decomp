// @decomp-ltcg
// Engine core: populate a map list from +map, maps/*.bsp, or a text maplist file.
#include "tier0/memalloc.h"
#include "tier1/stricmp.h"
#include <cstddef>
#include <cstring>

namespace LoadMapListNs
{
struct MapName
{
    char name[64];
};

struct MapListVec
{
    MapName* data;
    s64 allocCount;
    s64 growSize;
    s32 count;
};

struct ICommandLine
{
    struct Methods
    {
        void* pad00[4];
        const char* (*CheckParm)(ICommandLine*, const char*, const char**); // +0x20
        void (*RemoveParm)(ICommandLine*, const char*);                     // +0x28
    }* methods;
};

struct IEngineLoader
{
    struct Methods
    {
        void* pad00;
        s32 (*IsMapValid)(IEngineLoader*, const char*); // +0x08
    }* methods;
};

struct IBaseFileSystem
{
    struct Methods
    {
        s64 (*Read)(IBaseFileSystem*, void*, s64, void*);             // +0x00
        void* pad08;
        void* (*Open)(IBaseFileSystem*, const char*, const char*, s32, s32); // +0x10
        void (*Close)(IBaseFileSystem*, void*);                       // +0x18
        void* pad20[3];
        s64 (*Size)(IBaseFileSystem*, void*);                         // +0x38
        void* pad40[2];
        bool (*FileExists)(IBaseFileSystem*, const char*, const char*); // +0x50
    }* methods;
};

struct IFileSystem
{
    struct Methods
    {
        void* pad00[0x21];
        const char* (*FindNext)(IFileSystem*, s64); // +0x108
        void* pad110;
        void (*FindClose)(IFileSystem*, s64);       // +0x118
    }* methods;
    IBaseFileSystem base;
};

extern "C"
{
    extern ICommandLine g_CommandLine_141F07600;
    extern u8 g_CommandLineReady_167208B0D;
    extern IEngineLoader g_Loader_141732B48;
    extern IFileSystem* g_FileSystem_14171A598;
    extern s64 g_FindHandle_141718558;
    extern char g_ComToken_14B37B8A0[];

    char* CopyText_1411BD6D0(char* dst, const char* src, size_t n);
    char* StrChr_14119E744(char* s, int ch);
    int IsSpace_1411BAC6C(int ch);
    char* ComParse_140210750(char* data);
    char* FormatTemp_140210860(const char* fmt, ...);
    const char* SysFindFirst_1402954A0(const char* wildcard);
    void AddMapName_1402696F0(MapListVec* list, const MapName* entry);
    void Error_140464C60(const char* fmt, ...);
}

static DECOMP_NOINLINE int CompareStr_140466D30(const char* a, const char* b)
{
    return V_stricmp_Unrolled(a, b);
}

static FORCEINLINE bool HasMoreOnLine(const char* p)
{
    while (*p != '\0' && *p != '\n')
    {
        char c = *p;
        int ch = c;
        if (!((static_cast<u8>(c - 9) <= 4 || c == ' ') && !IsSpace_1411BAC6C(ch)))
            return true;
        ++p;
    }
    return false;
}

static FORCEINLINE ICommandLine* GetCmdLine()
{
    return !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
}
} // namespace LoadMapListNs

using namespace LoadMapListNs;

// @decomp va=0x140245430 symbol=LoadMapList_140245430 status=cleaned name=sub_140245430 subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool LoadMapList_140245430(
    MapListVec* maps, bool useFile, const char* fileName, const char* mapArg, s32* outStartIndex)
{
    if (!useFile)
    {
        mapArg = nullptr;
        ICommandLine* cmd = GetCmdLine();
        if (cmd->methods->CheckParm(cmd, "+map", &mapArg) && mapArg)
        {
            if (g_Loader_141732B48.methods->IsMapValid(&g_Loader_141732B48, mapArg))
            {
                MapName entry;
                CopyText_1411BD6D0(entry.name, mapArg, sizeof(entry.name));
                entry.name[sizeof(entry.name) - 1] = '\0';
                AddMapName_1402696F0(maps, &entry);
            }
            ICommandLine* cmd2 = GetCmdLine();
            cmd2->methods->RemoveParm(cmd2, "+map");
        }
        else
        {
            const char* found = SysFindFirst_1402954A0("maps/*.bsp");
            while (found)
            {
                auto* bfsMethods = g_FileSystem_14171A598->base.methods;
                const char* fullPath = FormatTemp_140210860("maps/%s", found);
                if (!bfsMethods->FileExists(&g_FileSystem_14171A598->base, fullPath, "MOD"))
                {
                    found = g_FileSystem_14171A598->methods->FindNext(g_FileSystem_14171A598, g_FindHandle_141718558);
                }
                else
                {
                    char baseName[260];
                    CopyText_1411BD6D0(baseName, found, sizeof(baseName));
                    baseName[sizeof(baseName) - 1] = '\0';
                    char* dot = StrChr_14119E744(baseName, '.');
                    if (dot)
                        *dot = '\0';
                    found = g_FileSystem_14171A598->methods->FindNext(g_FileSystem_14171A598, g_FindHandle_141718558);
                    if (g_Loader_141732B48.methods->IsMapValid(&g_Loader_141732B48, baseName))
                    {
                        MapName entry;
                        CopyText_1411BD6D0(entry.name, baseName, sizeof(entry.name));
                        entry.name[sizeof(entry.name) - 1] = '\0';
                        AddMapName_1402696F0(maps, &entry);
                    }
                }
            }
            if (g_FindHandle_141718558 != -1)
            {
                g_FileSystem_14171A598->methods->FindClose(g_FileSystem_14171A598, g_FindHandle_141718558);
                g_FindHandle_141718558 = -1;
            }
        }
    }
    else
    {
        if (fileName)
        {
            void* fh = g_FileSystem_14171A598->base.methods->Open(&g_FileSystem_14171A598->base, fileName, "rb", 0, 0);
            if (fh)
            {
                s64 fileSize = g_FileSystem_14171A598->base.methods->Size(&g_FileSystem_14171A598->base, fh);
                if (fileSize > 0)
                {
                    char* buf = static_cast<char*>(MemAlloc_Get()->AllocImpl(static_cast<size_t>(fileSize + 1)));
                    if (buf && fileSize == g_FileSystem_14171A598->base.methods->Read(&g_FileSystem_14171A598->base, buf, fileSize, fh))
                    {
                        buf[fileSize] = '\0';
                        char* cursor = ComParse_140210750(buf);
                        while (std::strlen(g_ComToken_14B37B8A0) != 0)
                        {
                            char baseName[260];
                            CopyText_1411BD6D0(baseName, g_ComToken_14B37B8A0, sizeof(baseName));
                            baseName[sizeof(baseName) - 1] = '\0';
                            if (g_Loader_141732B48.methods->IsMapValid(&g_Loader_141732B48, baseName))
                            {
                                while (HasMoreOnLine(cursor))
                                    cursor = ComParse_140210750(cursor);
                                MapName entry;
                                CopyText_1411BD6D0(entry.name, baseName, sizeof(entry.name));
                                entry.name[sizeof(entry.name) - 1] = '\0';
                                AddMapName_1402696F0(maps, &entry);
                            }
                            cursor = ComParse_140210750(cursor);
                        }
                    }
                    MemAlloc_Get()->FreeImpl(buf);
                }
                g_FileSystem_14171A598->base.methods->Close(&g_FileSystem_14171A598->base, fh);
            }
            else
            {
                Error_140464C60("Unable to load %s maplist file: %s\n", "devshots", fileName);
                return false;
            }
        }
        else
        {
            Error_140464C60("Unable to find %s maplist filename\n", "devshots");
            return false;
        }
    }

    const s32 count = maps->count;
    if (count == 0)
        return false;

    const char* startMap = nullptr;
    ICommandLine* cmd = GetCmdLine();
    *outStartIndex = 0;
    if (cmd->methods->CheckParm(cmd, "-startmap", &startMap) && startMap)
    {
        const char* targetMap = startMap;
        for (s32 i = 0; i < count; ++i)
        {
            if (CompareStr_140466D30(maps->data[i].name, targetMap) == 0)
                *outStartIndex = i;
        }
    }
    return true;
}
