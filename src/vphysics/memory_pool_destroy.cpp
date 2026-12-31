#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

extern "C" __declspec(dllimport) void DeleteCriticalSection(void* cs);
struct PhysicsMemoryPool
{
    void* vtbl;      // +0x00
    u8 pool[0x0c];   // +0x08
    s32 blockCount;  // +0x14
    u8 pad18[0x20];
    u8 cs[0x28];     // +0x38
};

extern "C" void* g_vtbl_Derived_1413AA038;
extern "C" void* g_vtbl_Base_141324A78;
extern "C" void (*g_pLeakMsg_14D40E7E8)(const char*, s32);
extern "C" {
    void Mempool_Clear_14059CAA0(void* pool);
    void Mempool_FreeBase_140479530(void* pool);
}

// @decomp va=0x14059bc60 symbol=Mempool_Destroy status=cleaned name=Mempool_Destroy subsys=physics
extern "C" DECOMP_NOINLINE void Mempool_Destroy(PhysicsMemoryPool* self)
{
    auto* pool = PointerOps::ThroughCarry(self);
    pool->vtbl = &g_vtbl_Derived_1413AA038;
    Mempool_Clear_14059CAA0(PointerOps::ThroughCarry(pool)->pool);
    DeleteCriticalSection(pool->cs);
    const s32 blocks = pool->blockCount;
    if (blocks > 0 && g_pLeakMsg_14D40E7E8)
        g_pLeakMsg_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", blocks);
    Mempool_FreeBase_140479530(pool->pool);
    PointerOps::ThroughCarry(self)->vtbl = &g_vtbl_Base_141324A78;
}
