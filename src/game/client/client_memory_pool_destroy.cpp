// @decomp-flags /d2SSAOptimizer-
#include "tier0/pointer_bits.h"
#include "tier1/utlmemory.h"
#include <intrin.h>

namespace
{
extern "C" void* g_vtbl_1413F2A18;
extern "C" void* g_vtbl_1413F2178;
extern "C" void (*g_pMsgFn_14D40E7E8)(const char*, ...);
extern "C" void ClearBlocks_140709650(void*);
extern "C" void ClearPool_1406B3190(void*);
extern "C" void FreePoolBlobs_140479530(void*);

struct MemPool
{
    void* vtbl;
    u8 pad08[0x0C];
    s32 m_nBlocksInUse14;
    u8 pad18[0x20];
    CUtlMemory<byte> m_mem38;
};

}

// @decomp va=0x1406d5000 size=188 status=cleaned subsys=client_entities symbol=DestroyObject_1406D5000 name=DestroyClientMemoryPool
extern "C" DECOMP_NOINLINE void DestroyObject_1406D5000(MemPool* self)
{
    auto* object = PointerOps::ThroughCarry(self);
    self->vtbl = &g_vtbl_1413F2A18;
    ClearBlocks_140709650(&self->pad08);
    ClearPool_1406B3190(&self->m_mem38);
    ClearPool_1406B3190(&self->m_mem38);
    self->m_mem38.Purge();
    if (self->m_nBlocksInUse14 > 0 && g_pMsgFn_14D40E7E8)
        g_pMsgFn_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", self->m_nBlocksInUse14);
    FreePoolBlobs_140479530(&object->pad08);
    object->vtbl = &g_vtbl_1413F2178;
}
