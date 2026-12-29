// Source Engine engine: CModelLoader__Map_IsValid implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct MapHeader
{
    unsigned signature, version;
    byte lumps[0x808];
};
struct FileReader
{
    struct Methods
    {
        int (*Read)(FileReader*, void*, int, void*);
        void* reserved[2];
        void (*Close)(FileReader*, void*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved0[59];
        void* (*Open)(FileSystem*, const char*, const char*, unsigned, const char*, void*);
        void* reserved1[39];
        bool (*FindMap)(FileSystem*, const char*);
    }* methods;
    FileReader files;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[4];
        const char* (*CheckParm)(CommandLine*, const char*, const char**);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14171A598;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" char g_ValidMapName_16992CF08[32];
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void AppendCommand_14020D370(int, const char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x1402562f0 symbol=MapIsValid_1402562F0 status=cleaned name=CModelLoader__Map_IsValid subsys=engine_core
extern "C" DECOMP_NOINLINE bool MapIsValid_1402562F0(void*, const char* map)
{
    if (!map || !*map)
        return false;
    char path[260];
    Format_14047CBE0(path, sizeof(path), "maps/%s.bsp", map);
    if (g_FileSystem_14171A598->methods->FindMap(g_FileSystem_14171A598, map))
        return true;
    void* file = g_FileSystem_14171A598->methods->Open(g_FileSystem_14171A598, path, "rb", 0, "GAME", nullptr);
    if (file)
    {
        MapHeader header;
        memset(&header, 0, sizeof(header));
        g_FileSystem_14171A598->files.methods->Read(&g_FileSystem_14171A598->files, &header, sizeof(header), file);
        g_FileSystem_14171A598->files.methods->Close(&g_FileSystem_14171A598->files, file);
        if (header.signature == 0x50534272 && header.version - 44u <= 3)
        {
            CopyText_1411BD6D0(g_ValidMapName_16992CF08, map, sizeof(g_ValidMapName_16992CF08));
            g_ValidMapName_16992CF08[31] = 0;
            return true;
        }
    }
    CommandLine* args = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (args->methods->CheckParm(args, "-dumpvidmemstats", nullptr))
        AppendCommand_14020D370(0, "quit\n", 0);
    return false;
}

