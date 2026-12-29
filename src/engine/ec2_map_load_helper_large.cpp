// Source Engine engine: CMapLoadHelper__CMapLoadHelper implementation.
#include "tier0/platform.h"

namespace
{
struct MapLump
{
    int fileOffset, size, version, reserved;
};
struct MapLoadHelper
{
    int size, fileOffset, version;
    char* ownedBuffer;
    const void* data;
    void* reserved;
    int readSize;
    bool loaded, external, externalValid;
    int index;
};
struct VGui
{
    struct Methods
    {
        void* reserved[11];
        void (*Flush)(VGui*, int, int);
    }* methods;
};
struct SourceEntry
{
    const void* data;
    byte reserved[8];
    volatile int status;
};
struct SourceResult
{
    byte reserved[0x10];
    const SourceEntry* entry;
};
struct MapSource
{
    struct Methods
    {
        void* reserved[76];
        bool (*Find)(MapSource*, const char*, SourceResult*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        char* (*Allocate)(Allocator*, size_t);
    }* methods;
};
struct BaseFileSystem
{
    struct Methods
    {
        void* reserved[4];
        void (*Seek)(BaseFileSystem*, void*, ptrdiff_t, int);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[60];
        void (*Read)(FileSystem*, char*, size_t, size_t, void*);
    }* methods;
    BaseFileSystem base;
};
extern "C" VGui g_EngineVGui_141741310;
extern "C" unsigned g_LastMapLump_1666EC6CC;
extern "C" MapLump g_MapLumps_1666EC6D0[];
extern "C" char g_MapPath_1666ED300[];
extern "C" void* g_MapFile_14B37CA58;
extern "C" MapSource* g_MapSource_14D40B390;
extern "C" FileSystem* g_FileSystem_14171A598;
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void HostError_140295820(const char*, ...);
extern "C" bool UseExternalLump_140257CF0(int);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x14024c4a0 symbol=InitMapLoadHelper_14024C4A0 status=cleaned name=CMapLoadHelper__CMapLoadHelper subsys=engine_core
extern "C" DECOMP_NOINLINE MapLoadHelper* InitMapLoadHelper_14024C4A0(MapLoadHelper* helper, int index)
{
    g_EngineVGui_141741310.methods->Flush(&g_EngineVGui_141741310, -1, 0);
    if (unsigned(index) > 127)
        HostError_140295820("Can't load lump %i, range is 0 to %i!!!", index, 127);

    helper->index = index;
    helper->size = 0;
    helper->data = nullptr;
    helper->ownedBuffer = nullptr;
    helper->reserved = nullptr;
    helper->readSize = 0;
    helper->loaded = false;
    helper->external = false;
    helper->externalValid = false;
    helper->fileOffset = -1;

    if (unsigned(index) > g_LastMapLump_1666EC6CC)
        goto missingLump;
    {
        const MapLump* lump = &g_MapLumps_1666EC6D0[index];
        if (!lump)
            goto missingLump;
        int size = lump->size;
        helper->size = size;
        helper->fileOffset = lump->fileOffset;
        const int version = lump->version;
        void* file = g_MapFile_14B37CA58;
        helper->version = version;
        if (!size)
            return helper;
        if (!file)
        {
            HostError_140295820("Can't load map from invalid handle!!!");
            size = helper->size;
        }
        helper->readSize = size;
        size_t allocation = size ? size : 1;
        if (UseExternalLump_140257CF0(index))
        {
            char path[260];
            Format_14047CBE0(path, sizeof(path), "%s.%.4X.bsp_lump", g_MapPath_1666ED300, index);
            SourceResult source;
            source.entry = nullptr;
            if (g_MapSource_14D40B390->methods->Find(g_MapSource_14D40B390, path, &source))
            {
                helper->ownedBuffer = nullptr;
                helper->data = source.entry->data;
                helper->external = true;
                helper->externalValid = source.entry->status == 0;
                return helper;
            }
        }
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        helper->ownedBuffer = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, allocation);
        if (helper->size)
        {
            g_FileSystem_14171A598->base.methods->Seek(&g_FileSystem_14171A598->base, file, helper->fileOffset, 0);
            g_FileSystem_14171A598->methods->Read(g_FileSystem_14171A598, helper->ownedBuffer, allocation, allocation, file);
            helper->data = helper->ownedBuffer;
        }
        return helper;
    }

missingLump:
    helper->size = 0;
    helper->fileOffset = 0;
    helper->version = 0;
    return helper;
}

