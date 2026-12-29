// Rendering: index range allocation, string scan, and value assignment helpers.
#include <stdio.h>
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct IndexRange
{
    u32 start, count;
    u16 stride, flags;
};

struct DynamicMesh
{
    byte reserved[0x178];
    struct
    {
        byte reserved[12];
        u32 offset;
        byte pad[32];
    } allocation;
    IndexRange current;
};
}

extern "C" void* AllocDynamicIndex_1403CD7F0(void*, int);

// @decomp va=0x1403cdb40 symbol=AllocateIndices_1403CDB40 status=cleaned name=AllocateIndices subsys=rendering
extern "C" DECOMP_NOINLINE void* AllocateIndices_1403CDB40(DynamicMesh* __restrict mesh, u32 count, IndexRange* __restrict range)
{
    void* data = AllocDynamicIndex_1403CD7F0(&mesh->allocation, count * 2);
    range->start = mesh->allocation.offset >> 1;
    range->count = count;
    mesh->current = *range;
    range->stride = 2;
    return data;
}

// @decomp va=0x1403cdbb0 symbol=AllocateFullIndexRange_1403CDBB0 status=cleaned name=AllocateFullIndexRange subsys=rendering
extern "C" DECOMP_NOINLINE void* AllocateFullIndexRange_1403CDBB0(DynamicMesh* __restrict mesh, IndexRange* __restrict range)
{
    void* data = AllocDynamicIndex_1403CD7F0(&mesh->allocation, 0x80000);
    range->start = mesh->allocation.offset >> 1;
    range->count = 0x40000;
    mesh->current = *range;
    range->stride = 2;
    return data;
}

// @decomp va=0x1403d5290 symbol=ScanString_1403D5290 status=cleaned name=ScanString subsys=rendering
extern "C" DECOMP_NOINLINE int ScanString_1403D5290(const char* text, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vsscanf_s(text, format, args);
    va_end(args);
    return result;
}

// @decomp va=0x140402970 symbol=AssignRenderValue_140402970 status=cleaned name=AssignRenderValue subsys=rendering
extern "C" DECOMP_NOINLINE int AssignRenderValue_140402970(void*, const u16* state, u64 value, void*, u64* output)
{
    *output = value;
    return 2 * (1u < *state);
}
