// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <stdarg.h>
#include <stdio.h>

// --- Merged from zqec_bspinit.cpp ---
namespace src_m0 {
// Engine core: initializes CBSPPack CPU checks, gamma/noise tables, and pack commands.

namespace
{
struct CpuFeatures
{
    u32 size;
    u8 flags;
};

extern "C" const CpuFeatures* GetCpuFeatures_140463890();
extern "C" void ReportError_140464C60(const char*, ...);
extern "C" void InitGammaTables_1404271F0(float, float);
extern "C" void InitNoiseTables_140430DB0(u32);
extern "C" void InitBSPPackCommands_1401DC4B0(void*);
extern "C" bool g_BSPPackInitialized_14D403A2A;
extern "C" byte* g_BSPPackServices_14D40B390;
extern "C" byte* g_BSPPackServiceInterface_14B35CC68;
}

// @decomp va=0x1401e06a0 symbol=BSPPackInit_1401E06A0 status=cleaned name=CBSPPack::Init subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackInit_1401E06A0(void*, byte* services, void* context)
{
    if (!g_BSPPackInitialized_14D403A2A)
    {
        if ((GetCpuFeatures_140463890()->flags & 0x18) != 0x18)
            ReportError_140464C60("SSE and SSE2 are required.");
        g_BSPPackInitialized_14D403A2A = true;
        InitGammaTables_1404271F0(2.2f, 2.2f);
        InitNoiseTables_140430DB0(0x31415926);
    }
    g_BSPPackServices_14D40B390 = services;
    if (services)
        services += 8;
    g_BSPPackServiceInterface_14B35CC68 = services;
    InitBSPPackCommands_1401DC4B0(context);
}
} // namespace src_m0

// --- Merged from zqec_open11.cpp ---
namespace src_m1 {
// Engine core: opens and initializes a map resource by name.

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
} // namespace src_m1

// --- Merged from zqec_print7.cpp ---
namespace src_m2 {
// Engine core: formats and prints a message to the active command client.

namespace
{
struct Client;
extern "C" Client* g_CommandClient_14B37D070;
extern "C" void PrintClientMessage_1403029E0(Client*, int, const char*, ...);
}

// @decomp va=0x14023b950 symbol=PrintCommandClient_14023B950 status=cleaned name=PrintCommandClient subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintCommandClient_14023B950(const char* format, ...)
{
    char message[1024];
    va_list args;
    va_start(args, format);
    int written = _vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    char last = message[1023];
    if (unsigned(written) > 1023)
        last = 0;
    message[1023] = last;
    PrintClientMessage_1403029E0(g_CommandClient_14B37D070, 0, "%s", message);
}
} // namespace src_m2

// --- Merged from zqec_visit.cpp ---
namespace src_m3 {
// Engine MDL cache: iterates cached model entries under the cache critical section.

namespace
{
struct ModelCache
{
    byte reserved[0x68];
    u8 flags;
    struct Entry
    {
        byte reserved[0x10];
        void* item;
    }** entries;
    byte padding[0x10];
    int count;
    byte reserved8C[0x24];
    void (*visit)(void*);
};

extern "C" void* g_ModelCacheLock_14172E0C8;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x1401e5090 symbol=VisitModelCache_1401E5090 status=cleaned name=CMDLCache::VisitModelCache subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitModelCache_1401E5090(ModelCache* cache)
{
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const auto visit = cache->visit;
    for (int i = 0; i < cache->count; ++i)
        visit(cache->entries[i]->item);
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
}
} // namespace src_m3
