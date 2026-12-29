// Source Engine filesystem: CZip::vfunc_19 (Zip_Delete) implementation.
#include "tier0/platform.h"

namespace
{
struct Zip
{
    const void* methods;
    byte data[0xA0];
};
extern "C" const void* g_ZipVTable_141356BE0[];
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void DestroyZipStorage_14038F530(void*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x140391e90 symbol=Zip_Delete_140391E90 status=cleaned name=CZip::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Zip* Zip_Delete_140391E90(Zip* zip, unsigned flags)
{
    zip->methods = g_ZipVTable_141356BE0;
    Clear_14119FFD0(zip, 0, sizeof(*zip));
    DestroyZipStorage_14038F530(zip->data);
    if (flags & 1)
        FreeStorage_14117FCF0(zip, sizeof(*zip));
    return zip;
}
