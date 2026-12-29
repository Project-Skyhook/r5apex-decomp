// @decomp-flags /d2SSAOptimizer-
// Source Engine filesystem: FileHandle_GetSectorSize implementation.
#include "tier0/platform.h"

namespace
{
struct Backend
{
    struct Methods
    {
        void* slots[126];
        int (*GetSectorSize)(Backend*, void*);
    }* methods;
};
struct Pack
{
    byte reserved[0x78];
    void* file;
    int index;
    byte pad[0x54];
    Backend* backend;
};
struct PackHandle
{
    byte reserved[0x10];
    Pack* pack;
};
struct File
{
    byte reserved[0x10];
    PackHandle* packHandle;
    byte pad[0x60];
    void* native;
    Backend* backend;
};
}

// @decomp va=0x14038ceb0 symbol=FileHandle_GetSectorSize_14038CEB0 status=cleaned name=FileHandle_GetSectorSize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 FileHandle_GetSectorSize_14038CEB0(File* file)
{
    if (file->native)
        return file->backend->methods->GetSectorSize(file->backend, file->native);
    if (file->packHandle)
    {
        Pack* pack = file->packHandle->pack;
        if (pack->file)
            return pack->backend->methods->GetSectorSize(pack->backend, pack->file);
        s64 size = -1;
        if (pack->index != size)
            size = 2048;
        return size;
    }
    return -1;
}
