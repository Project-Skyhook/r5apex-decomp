// Source Engine: Replaces a cached BSP lump buffer and updates filesystem backing state.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

struct LumpFile
{
    byte reserved[16];
    struct Buffer
    {
        void* data;
        size_t capacity;
        int position;
    }* buffer;
    byte pad[8];
};

struct FileSystem
{
    struct Methods
    {
        void* pad[76];
        bool (*lookup)(FileSystem*, const char*, LumpFile*);
    }* methods;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" FileSystem* g_fileSystem_14D40B390;
extern "C" char g_MapName_1666ED300[];
extern "C" int FormatPath_14047CBE0(char*, int, const char*, ...);
}

// @decomp va=0x14024c6b0 symbol=ReplaceLumpBuffer_14024C6B0 status=cleaned name=ReplaceLumpBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE void ReplaceLumpBuffer_14024C6B0(int lump, void* data, int mode)
{
    char path[260];
    FormatPath_14047CBE0(path, sizeof(path), "%s.%.4X.bsp_lump", g_MapName_1666ED300, lump);
    LumpFile file;
    file.buffer = nullptr;
    bool found = g_fileSystem_14D40B390->methods->lookup(g_fileSystem_14D40B390, path, &file);
    if (mode == 1 && !found)
        return;

    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    g_allocator_14D40B538->free(file.buffer->data);
    file.buffer->data = data;
    file.buffer->position = 0;
}
