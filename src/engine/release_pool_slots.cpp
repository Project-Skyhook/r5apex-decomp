// Engine Core: Free pooled entity-link handles for an entry slot.
#include "tier0/index_bits.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

namespace ReleasePool
{
struct PoolNode
{
    uint32_t pad00;
    uint32_t handle;
};

struct HandlePool
{
    uint32_t sentinel;
    uint32_t tail;
    uint32_t elemSize;
    uint32_t capacity;
    uint8_t* data;
    uint32_t activeCount;
    uint32_t pad1c;
    uint32_t indexMask;
    uint32_t allocated;
    uint32_t liveCount;
};

struct EntryBlock
{
    uint8_t reserved[0x70];
    uint64_t header[2];
    PoolNode* nodes[5];
};
static_assert(sizeof(EntryBlock) == 0xa8, "EntryBlock size");

struct BaseEntry
{
    EntryBlock blocks[3];
};
static_assert(sizeof(BaseEntry) == 0x1f8, "BaseEntry size");

struct ClientTarget;
struct ClientTargetVTable
{
    void* pad00[16];
    uintptr_t* (*GetState)(ClientTarget*);
    void* pad88;
    int (*GetIndex)(ClientTarget*);
};
struct ClientTarget
{
    ClientTargetVTable* vt;
};

extern "C" {
extern byte g_State_15FA87840[0xbd01f8];
extern HandlePool g_Pool0_1662EC658;
extern HandlePool g_Pool1_1662EC5B8;
extern HandlePool g_Pool2_1662EC628;
extern HandlePool g_Pool3_1662EC5F8;
extern HandlePool g_Pool4_1666EC690;
}

static_assert(offsetof(HandlePool, liveCount) == 0x28, "Pool accounting");
static_assert(offsetof(EntryBlock, nodes) == 0x80, "Pool slots");

// The low bits link free slots. Increment the generation before appending to the free list.
enum StrideMode { Direct, Carry, Simd };
template<StrideMode mode> static __forceinline void PoolFree(HandlePool& pool, PoolNode*& slot)
{
    if (!slot)
        return;

    --pool.liveCount;
    uint32_t handle = slot->handle;
    uint32_t cap = pool.capacity;
    // Only read the output of a successful scan.
    unsigned long bit;
    uint32_t logCap = _BitScanReverse(&bit, cap - 1) ? (bit + 1) : 0;
    uint32_t pow2 = 1u << (logCap + 1);
    uint32_t mask = pow2 - 1;
    uint32_t index = handle & mask;
    *reinterpret_cast<uint32_t*>(pool.data + (
        mode == Direct ? index * pool.elemSize :
        mode == Carry ? IndexOps::ThroughCarry(pool.elemSize) * index :
                        IndexOps::ThroughSimd(pool.elemSize) * index)) = (handle & ~mask) + pow2 + cap;

    uint32_t* tailPtr = (pool.sentinel == cap)
        ? &pool.sentinel
        : reinterpret_cast<uint32_t*>(pool.data + pool.tail * pool.elemSize);
    *tailPtr = (*tailPtr & ~mask) | index;
    --pool.activeCount;
    pool.tail = index;
    slot = nullptr;
}

// @decomp va=0x140202e40 symbol=ReleasePool_Slots_140202E40 status=cleaned name=CEngineClient::vfunc_50 subsys=engine_core
extern "C" void ReleasePool_Slots_140202E40(void* self, ClientTarget* target)
{
    (void)self;
    if (!*target->vt->GetState(target))
        return;

    int64_t idx = target->vt->GetIndex(target);
    int64_t mapped = (idx < 0) ? (0x3ffe - idx) : idx;
    uintptr_t cursor = reinterpret_cast<uintptr_t>(g_State_15FA87840) + offsetof(EntryBlock, nodes) + mapped * sizeof(BaseEntry);

    for (int i = 0; i < 3; ++i)
    {
        EntryBlock* block = reinterpret_cast<EntryBlock*>(cursor - offsetof(EntryBlock, nodes));
        uint64_t* header = block->header;
        PoolNode* n0 = block->nodes[0];
        header[0] = 0;
        header[1] = 0;
        if (n0)
            PoolFree<Direct>(g_Pool0_1662EC658, block->nodes[0]);
        PoolFree<Simd>(g_Pool1_1662EC5B8, block->nodes[1]);
        PoolFree<Direct>(g_Pool2_1662EC628, block->nodes[2]);
        PoolFree<Simd>(g_Pool3_1662EC5F8, block->nodes[3]);
        PoolFree<Direct>(g_Pool4_1666EC690, block->nodes[4]);
        cursor += sizeof(EntryBlock);
    }
}

}
