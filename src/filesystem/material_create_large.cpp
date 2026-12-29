// @decomp-flags /d2SSAOptimizer-
// Source Engine filesystem: CreateMaterial implementation.
#include "tier0/platform.h"

namespace
{
struct Material
{
    u8 storage[0x140];
};

struct FreeBlock
{
    FreeBlock* next;
};

struct Pool
{
    int blockSize;
    int blocksPerBlob;
    int growMode;
    int allocated;
    int peak;
    u16 alignment;
    u16 blobs;
    u64 reserved;
    FreeBlock* freeList;
};

extern "C" Pool g_MaterialPool_14187AB30;
extern "C" void GrowPool_1404795B0(Pool*);
extern "C" Material* ConstructMaterial_1403AB5A0(void*, const char*, bool, int, void*);

static FORCEINLINE FreeBlock* Allocate()
{
    Pool& pool = g_MaterialPool_14187AB30;
    if (pool.blockSize < sizeof(Material))
        return nullptr;

    FreeBlock* block = pool.freeList;
    if (!block)
    {
        if (!pool.growMode && pool.blobs > 0)
            return nullptr;
        GrowPool_1404795B0(&pool);
        block = pool.freeList;
        if (!block)
            return nullptr;
    }

    ++pool.allocated;
    if (pool.peak <= pool.allocated)
        pool.peak = pool.allocated;
    pool.freeList = block->next;
    return block;
}
}

// @decomp va=0x1403ab4e0 symbol=CreateMaterial_1403AB4E0 status=cleaned name=CreateMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* CreateMaterial_1403AB4E0(const char* name, bool procedural, int group, void* data)
{
    FreeBlock* block = Allocate();
    if (block)
        return ConstructMaterial_1403AB5A0(block, name, procedural, group, data);
    return nullptr;
}
