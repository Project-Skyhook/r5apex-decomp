// Source Engine: Marks BSP lumps used and copies raw or unpacked lump bytes/elements.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Lump
{
    unsigned offset, length, version, unpacked;
};
struct Header
{
    int magic, version, revision;
    unsigned last;
    Lump lumps[];
};
struct Allocator
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void free(void*) = 0;
};
}
extern "C" Header* g_header_14832D538;
extern "C" bool g_used_148185490[];
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Unpack_1401DC3F0(void*, unsigned);

static FORCEINLINE unsigned CopyLump(int index, void* dst)
{
    Header* header = g_header_14832D538;
    Lump* lump = unsigned(index) > header->last ? nullptr : &header->lumps[index];
    void* data = reinterpret_cast<u8*>(header) + lump->offset;
    unsigned bytes = lump->length;
    if (lump->unpacked)
    {
        data = Unpack_1401DC3F0(data, lump->unpacked);
        bytes = lump->unpacked;
    }
    memcpy(dst, data, bytes);
    if (lump->unpacked)
    {
        if (!g_allocator_14D40B538)
            g_allocator_14D40B538 = CreateAllocator_140462930();
        g_allocator_14D40B538->free(data);
    }
    return bytes;
}

// @decomp va=0x1401e0190 symbol=BSP_CopyBytes_1401E0190 status=cleaned name=BSP_CopyBytes_1401E0190 subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned BSP_CopyBytes_1401E0190(int, int index, void* dst)
{
    g_used_148185490[index] = true;
    return CopyLump(index, dst);
}

// @decomp va=0x1401e0240 symbol=BSP_CopyElements_1401E0240 status=cleaned name=BSP_CopyElements_1401E0240 subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned BSP_CopyElements_1401E0240(int type, int index, void* dst)
{
    g_used_148185490[index] = true;
    unsigned stride = type == 3 ? 12 : 4;
    return CopyLump(index, dst) / stride;
}
