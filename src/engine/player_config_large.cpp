// Source Engine: Reads per-player config files (up to 16 KB) and submits commands to the console.

#include "tier0/platform.h"

namespace
{
struct BaseFileSystem
{
    struct Methods
    {
        void* slots0[2];
        void* (*open)(BaseFileSystem*, const char*, const char*, const char*, int);
        void (*close)(BaseFileSystem*, void*);
        void* slots4[2];
        u64 (*size)(BaseFileSystem*, const char*, const char*);
        void* slots7[3];
        bool (*exists)(BaseFileSystem*, const char*, const char*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* slots[60];
        u64 (*read)(FileSystem*, void*, u64, u64, void*);
    }* methods;
    BaseFileSystem base;
};
}

extern "C" FileSystem* g_files_14171A598;
extern "C" bool GetConfigPath_140C93ED0(char*, int, int);
extern "C" void SubmitConfig_14020DE80(const char*);

// @decomp va=0x14022fea0 symbol=ReadPlayerConfig_14022FEA0 status=cleaned name=ReadPlayerConfig_14022FEA0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadPlayerConfig_14022FEA0(int player)
{
    char path[1024];
    char text[16384];
    if (!GetConfigPath_140C93ED0(path, sizeof(path), player))
        return;
    auto* files = &g_files_14171A598->base;
    if (!files->methods->exists(files, path, nullptr))
        return;
    files = &g_files_14171A598->base;
    u64 size = files->methods->size(files, path, nullptr);
    if (size >= sizeof(text) - 1)
        return;
    files = &g_files_14171A598->base;
    void* file = files->methods->open(files, path, "rb", nullptr, 0);
    if (!file)
        return;
    u64 bytes = g_files_14171A598->methods->read(g_files_14171A598, text, sizeof(text), size, file);
    if (bytes == size)
    {
        text[bytes] = 0;
        SubmitConfig_14020DE80(text);
    }
    files = &g_files_14171A598->base;
    files->methods->close(files, file);
}
