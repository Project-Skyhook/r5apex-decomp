#pragma once
#include "tier0/platform.h"

namespace BSP
{
struct Lump
{
    int offset, length;
    u64 metadata;
};
struct Header
{
    int magic, version, revision;
    unsigned last;
    Lump lumps[128];
};
struct FileSystem
{
    struct Methods
    {
        s64 (*read)(FileSystem*, void*, s64, void*);
        s64 (*write)(FileSystem*, const void*, s64, void*);
        void* reserved;
        void (*close)(FileSystem*, void*);
        void (*seek)(FileSystem*, void*, s64, int);
        s64 (*tell)(FileSystem*, void*);
        void* pad2;
        s64 (*size)(FileSystem*, void*);
    }* methods;
};

static_assert(sizeof(Lump) == 16, "BSP lump descriptor size");
static_assert(sizeof(Header) == 0x810, "BSP header size");

extern "C" Header* volatile g_header_14832D538;
extern "C" void* g_file_14832D530;
extern "C" int g_lumpStatus_148185290[];
extern "C" FileSystem* g_fs_14B35CC68;
extern "C" void Error_140464C60(const char*);
extern "C" void Pad_1401DBE30(void*, int, s64);
extern "C" void BSP_WriteLump(int index, const void* bytes, int size);
}
