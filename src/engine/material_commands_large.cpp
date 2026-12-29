// Source Engine: Resolves the active material VMT path and opens it in Explorer.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Material
{
    struct Methods
    {
        const char* (*name)(Material*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* pad[17];
        const char* (*resolve)(FileSystem*, const char*, const char*, char*, size_t, int, void*);
    }* methods;
};
struct Shell
{
    struct Methods
    {
        void* pad[32];
        void (*run)(Shell*, const char*, const char*, const char*);
    }* methods;
};
}

extern "C" Material* FindMaterial_14020B4A0();
extern "C" FileSystem* g_fs_14171A598;
extern "C" Shell* g_shell_14D40B370;
extern "C" int Format_14047CBE0(char*, int, const char*, ...);

// @decomp va=0x14020b310 symbol=ShowMaterialInExplorer status=cleaned name=ShowMaterialInExplorer subsys=engine_core
extern "C" DECOMP_NOINLINE void ShowMaterialInExplorer()
{
    Material* material = FindMaterial_14020B4A0();
    if (material)
    {
        char path[256] = {};
        char filename[256] = {};
        const char* name = material->methods->name(material);
        if (*name)
        {
            Format_14047CBE0(filename, 255, "materials/%s.vmt", name);
            const char* resolved = g_fs_14171A598->methods->resolve(g_fs_14171A598, filename, "game", path, 255, 0, nullptr);
            char options[256];
            Format_14047CBE0(options, 255, "/E,/SELECT,%s", resolved);
            g_shell_14D40B370->methods->run(g_shell_14D40B370, "open", "explorer.exe", options);
        }
    }
}
