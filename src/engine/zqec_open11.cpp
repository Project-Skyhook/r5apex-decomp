// Engine core: opens and initializes a map resource by name.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Map
{
    int index;
    char path[260];
};
struct MapHeader
{
    unsigned identifier, version, revision;
    byte lumps[0x804];
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[59];
        void* (*Open)(FileSystem*, const char*, const char*, int, const char*, char**);
    }* methods;
    struct Base
    {
        struct Methods
        {
            int (*Read)(Base*, void*, int, void*);
            void* reserved[2];
            void (*Close)(Base*, void*);
        }* methods;
    } base;
};
extern "C"
{
    extern int g_RefCount_14B37C510;
    extern void* g_MapSource_14B37CA50;
    extern void* g_MapFile_14B37CA58;
    extern MapHeader g_Header_1666EC6C0;
    extern char g_MapPath_1666ED300[260];
    extern FileSystem* g_FileSystem_14171A598;
    extern bool g_Optional_14B37CA38;
    extern unsigned g_Revision_141845030;
    extern byte g_DefaultSource_14173B310[];
    void ReportError_14022FAB0(const char*, ...);
}

FORCEINLINE void CloseMap()
{
    auto* base = &g_FileSystem_14171A598->base;
    base->methods->Close(base, g_MapFile_14B37CA58);
    g_MapFile_14B37CA58 = nullptr;
}
}

// @decomp va=0x14024c250 symbol=OpenMap_14024C250 status=cleaned name=OpenMap subsys=engine_core
extern "C" DECOMP_NOINLINE void OpenMap_14024C250(Map* map, const char* name)
{
    if (++g_RefCount_14B37C510 > 1)
        return;
    g_MapSource_14B37CA50 = nullptr;
    g_MapFile_14B37CA58 = nullptr;
    memset(&g_Header_1666EC6C0, 0, sizeof(g_Header_1666EC6C0));

    if (!map)
        strncpy(g_MapPath_1666ED300, name, 260);
    else
        strncpy(g_MapPath_1666ED300, map->path, 260);

    g_MapPath_1666ED300[259] = 0;
    char path[260];
    strncpy(path, g_MapPath_1666ED300, sizeof(path));
    path[259] = 0;
    g_MapFile_14B37CA58 = g_FileSystem_14171A598->methods->Open(g_FileSystem_14171A598, path, "rb", 0, nullptr, nullptr);
    if (!g_MapFile_14B37CA58)
    {
        if (!g_Optional_14B37CA38)
            ReportError_14022FAB0("CMapLoadHelper::Init, unable to open %s\n", path);
        return;
    }

    auto* base = &g_FileSystem_14171A598->base;
    base->methods->Read(base, &g_Header_1666EC6C0, sizeof(g_Header_1666EC6C0), g_MapFile_14B37CA58);
    if (g_Header_1666EC6C0.identifier != 0x50534272)
    {
        CloseMap();
        ReportError_14022FAB0("CMapLoadHelper::Init, map %s has wrong identifier\n", path);
        return;
    }
    if (g_Header_1666EC6C0.version < 44 || g_Header_1666EC6C0.version > 47)
    {
        CloseMap();
        ReportError_14022FAB0("CMapLoadHelper::Init, map %s has wrong version (%i when expecting %i)\n",
            path, g_Header_1666EC6C0.version, 47);
        return;
    }
    if (!g_Revision_141845030) g_Revision_141845030 = g_Header_1666EC6C0.revision;

    g_MapSource_14B37CA50 = g_DefaultSource_14173B310;
}
