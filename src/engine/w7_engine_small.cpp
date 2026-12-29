// Source Engine Core: Lazy-initialized shared big pool allocator helper

#include "tier0/platform.h"

struct BigPoolAlloc
{
    u8    m_pad00[0x18004];
    u8    m_bFlag;   // +0x18004
    u8    m_pad05[3];
    void* m_pBufA;   // +0x18008 (0x208000 bytes, 16-byte aligned)
    void* m_pBufB;   // +0x18010 (0xA000 bytes, 4-byte aligned)
    u32   m_nCount;  // +0x18018 (0x2800)
};

struct AllocTable
{
    void* (*Alloc)(AllocTable*, u64, u32);
};

extern BigPoolAlloc* g_pBigPool;
extern AllocTable    g_PoolAllocTable;

extern "C" {

// Lazily allocates and initializes the shared BigPoolAlloc singleton (0x2800 entries)
// and stores it into pOwner's slot array at offset 0x10060 + idx * 24.
// @decomp va=0x140294870 symbol=BigPool_GetOrAlloc status=cleaned name=BigPool_GetOrAlloc subsys=engine_core
void BigPool_GetOrAlloc(u32 idx, u8* pOwner)
{
    BigPoolAlloc* pPool = g_pBigPool;
    if (!pPool)
    {
        pPool = (BigPoolAlloc*)g_PoolAllocTable.Alloc(&g_PoolAllocTable, 0x18020, 8);
        pPool->m_bFlag = 0;
        pPool->m_nCount = 0x2800;
        pPool->m_pBufA = g_PoolAllocTable.Alloc(&g_PoolAllocTable, 0x208000, 16);
        pPool->m_pBufB = g_PoolAllocTable.Alloc(&g_PoolAllocTable, 0xA000, 4);
        g_pBigPool = pPool;
    }
    *(BigPoolAlloc**)(pOwner + (u64)idx * 24 + 0x10060) = pPool;
}

} // extern "C"
