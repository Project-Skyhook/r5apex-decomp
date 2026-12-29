// Source Engine filesystem: CZipPackFile::vfunc_6 (ZipPack_GetName) implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct ZipEntry
{
    byte metadata[16];
    u32 symbol;
};

struct ZipNameTable
{
    struct Methods
    {
        void* reserved[42];
        void (*CopyName)(ZipNameTable*, const u32*, char*, ptrdiff_t);
    }* methods;
};

struct ZipPack
{
    byte reserved[0xD8];
    ZipNameTable* names;
    ZipEntry* entries;
};
}

// @decomp va=0x140380db0 symbol=ZipPack_GetName_140380DB0 status=cleaned name=CZipPackFile::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ZipPack_GetName_140380DB0(ZipPack* pack, int entry, char* name, ptrdiff_t capacity)
{
    if (entry >= 0)
    {
        ZipNameTable* names = pack->names;
        names->methods->CopyName(names, &pack->entries[entry].symbol, name, capacity);
        return true;
    }

    std::strncpy(name, "unknown", capacity);
    if (capacity > 0)
        name[capacity - 1] = 0;
    return false;
}
