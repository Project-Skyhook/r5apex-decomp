// Source Engine networksystem: opens the serialized sendtable data stream (cfg/client/st_data.bin).
#include "tier0/platform.h"

namespace SendTableStream
{
#pragma pack(push, 4)
struct Header
{
    char tag[4];
    int format;
    union
    {
        struct { int protocol, count; };
        u64 metadata;
    };
    int checksum;
};

#pragma pack(pop)
struct Files;
struct Methods
{
    int (*read)(Files*, void*, int, void*);
    void* write;
    void* (*open)(Files*, const char*, const char*, const char*, int);
    void (*close)(Files*, void*);
    void* reserved[3];
    s64 (*size)(Files*, void*);
};
struct Files
{
    Methods* methods;
};
struct FileSystem
{
    void* vtable;
    Files files;
};

extern "C" void Error_140464C60(const char*, ...);
extern "C" FileSystem* g_FileSystem_14171A598;
}
using namespace SendTableStream;

// @decomp va=0x1402bde30 symbol=OpenSendTableStream_1402BDE30 status=cleaned name=OpenSendTableStream subsys=network
extern "C" DECOMP_NOINLINE void* OpenSendTableStream_1402BDE30(int* __restrict count, int* __restrict size, int* __restrict checksum)
{
    *count = 0;
    *checksum = 0;
    *size = 0;
    const char* path = "cfg/client/st_data.bin";
    Files* fs = &g_FileSystem_14171A598->files;
    void* file = fs->methods->open(fs, path, "rb", "GAME", 0);
    if (!file)
    {
        Error_140464C60("Couldn't open file '%s' to read sendtable stream.\n", path);
        return nullptr;
    }

    fs = &g_FileSystem_14171A598->files;
    s64 length = fs->methods->size(fs, file);
    Header hdr;
    s64 payload;
    if (length < s64(sizeof(hdr)))
    {
        Error_140464C60("File '%s' size %zd is too small to process.\n", path, length);
        goto fail;
    }
    fs = &g_FileSystem_14171A598->files;
    fs->methods->read(fs, &hdr, sizeof(hdr), file);
    if (hdr.tag[0] != 'S' || hdr.tag[1] != 'S' || hdr.tag[2] != 'T' || hdr.tag[3] != 'H')
    {
        Error_140464C60("File '%s' header is invalid.\n", path, length, s64(0x1e000));
        goto fail;
    }
    if (hdr.format != 1)
    {
        Error_140464C60("File '%s' header is invalid - file format id# is wrong.\n", path);
        goto fail;
    }
    if (int(hdr.metadata) != 29)
    {
        Error_140464C60("File '%s' header is invalid - np %d != %d.\n", path, hdr.protocol, 29);
        goto fail;
    }
    payload = length - s64(sizeof(hdr));
    if (payload > 0x1e000)
    {
        Error_140464C60("File '%s' size %zd is too large for buffer of size %zd.\n", path, length, s64(0x1e000));
        goto fail;
    }
    *count = hdr.count;
    *checksum = hdr.checksum;
    *size = int(payload);
    return file;

fail:
    fs = &g_FileSystem_14171A598->files;
    fs->methods->close(fs, file);
    return nullptr;
}
