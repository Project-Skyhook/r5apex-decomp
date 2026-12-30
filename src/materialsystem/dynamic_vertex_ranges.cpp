// @decomp-flags /favor:AMD64
#include "tier0/platform.h"

namespace
{
struct VertexRange
{
    u64 format;
    u32 stride, reserved;
    u32 offset, count;
};
struct VertexPool
{
    byte reserved[12];
    u32 offset;
};
struct DynamicMesh
{
    byte pad00[0x160];
    VertexPool pool;
    byte pad170[0x20];
    VertexRange current;
    byte pad1A8[12];
    u32 flags;
};
extern "C" void* AllocDynamicIndex_1403CD7F0(void*, int);
}

// @decomp va=0x1403cd970 symbol=DynamicMesh_AllocateVertices status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void* DynamicMesh_AllocateVertices(DynamicMesh* mesh, u32 count, VertexRange* __restrict range, u32 flags)
{
    void* data = AllocDynamicIndex_1403CD7F0(&mesh->pool, count * range->stride);
    u32 offset = mesh->pool.offset;
    range->offset = offset;
    range->count = count;
    mesh->current = *range;
    mesh->flags = flags;
    return data;
}

// @decomp va=0x1403cd9f0 symbol=DynamicMesh_AllocateFullVertexRange status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void* DynamicMesh_AllocateFullVertexRange(DynamicMesh* mesh, VertexRange* __restrict range, u32 flags)
{
    u32 count = 0x80000u / range->stride;

    void* data = AllocDynamicIndex_1403CD7F0(&mesh->pool, count * range->stride);
    u32 offset = mesh->pool.offset;
    range->offset = offset;
    range->count = count;
    mesh->current = *range;
    mesh->flags = flags;
    return data;
}
