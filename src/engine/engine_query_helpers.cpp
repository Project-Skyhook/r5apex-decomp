// Source Engine Core: Shared pool allocator, client queries, and memory ownership helpers.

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

struct HandleSlot
{
    u8  m_pad00[0x14];
    u32 m_nHandle; // +0x14
    u8  m_pad18[0x560];
};
static_assert(sizeof(HandleSlot) == 0x578, "HandleSlot");

struct HandleEntry
{
    void* m_pObj;   // +0x00
    s32*  m_pState; // +0x08
};

struct ClientInfoEntry
{
    char m_bActive; // +0x00
    char m_c01;
    u8   m_pad02[2];
    s32  m_nValue;  // +0x04
};

struct RatioStats
{
    u8  m_pad00[0xE60];
    u64 m_nTotal; // +0xE60
    u8  m_padE68[0xC18];
    s32 m_nCount; // +0x1A80
};

extern "C" {
extern u64              g_nClientCountA;
extern ClientInfoEntry* g_pClientsA[];
extern u64              g_nClientCountB;
extern ClientInfoEntry* g_pClientsB[];

extern s32         g_nViewCoordX;
extern s32         g_nViewCoordY;
extern s32         g_nViewCoordZ;
extern u32         g_hViewTarget;
extern HandleSlot  g_HandleSlots[];
extern HandleEntry g_HandleEntries[];

// Scans client info list A and returns the last active entry's value strictly less than nVal, or -1.
// @decomp va=0x140200e90 symbol=CEngineClient_FindClientValueA status=cleaned name=CEngineClient::FindClientValueA subsys=engine_core
s32 CEngineClient_FindClientValueA(void*, s32 nVal)
{
    s32 best = -1;
    for (u64 i = 0; i < g_nClientCountA; ++i)
    {
        ClientInfoEntry* p = g_pClientsA[i];
        if (p && p->m_bActive && p->m_nValue < nVal)
            best = p->m_nValue;
    }
    return best;
}

// Scans client info list B and returns the last active entry's value strictly less than nVal, or -1.
// @decomp va=0x140201180 symbol=CEngineClient_FindClientValueB status=cleaned name=CEngineClient::FindClientValueB subsys=engine_core
s32 CEngineClient_FindClientValueB(void*, s32 nVal)
{
    s32 best = -1;
    for (u64 i = 0; i < g_nClientCountB; ++i)
    {
        ClientInfoEntry* p = g_pClientsB[i];
        if (p && p->m_bActive && p->m_nValue < nVal)
            best = p->m_nValue;
    }
    return best;
}

// Returns count / (total + count), or 0.0f when both counters are zero.
// @decomp va=0x1402635c0 symbol=RatioStats_GetRatio status=cleaned name=RatioStats::GetRatio subsys=engine_core
f32 RatioStats_GetRatio(const RatioStats* p)
{
    if (p->m_nTotal == 0 && p->m_nCount == 0)
        return 0.0f;
    return (f32)p->m_nCount / (f32)(p->m_nTotal + (u64)(s64)p->m_nCount);
}

// Outputs the cached view coordinates and whether the target handle's state is not 2.
// @decomp va=0x140200c90 symbol=CEngineClient_GetViewCoordsAndTargetReady status=cleaned name=CEngineClient::GetViewCoordsAndTargetReady subsys=engine_core
bool CEngineClient_GetViewCoordsAndTargetReady(void*, s32* pX, s32* pY, s32* pZ, bool* pOut)
{
    *pX = g_nViewCoordX;
    *pY = g_nViewCoordY;
    *pZ = g_nViewCoordZ;
    u32 h = g_hViewTarget;
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_HandleSlots[idx].m_nHandle == h)
    {
        HandleEntry* pEnt = &g_HandleEntries[idx];
        if (pEnt)
        {
            *pOut = (*pEnt->m_pState != 2);
            return true;
        }
    }
    *pOut = false;
    return true;
}

} // extern "C"

struct SpanMgr16K
{
    u8  m_pad00[0xF0048];
    u64 m_nBase;
};

struct SpanMgr64K
{
    u8  m_pad00[0x8048];
    u64 m_nBase;
};

struct CStdMemAlloc
{
    void**      m_vtable;      // +0x0000
    u8          m_pad0008[0x10C8];
    SpanMgr16K* m_pMgr16K;     // +0x10D0
    u8          m_pad10D8[0x10C8];
    SpanMgr64K* m_pMgr64K;     // +0x21A0
};

struct NetMsg_ShortArray
{
    u8   m_pad00[0x20];
    u32  m_nValueA; // +0x20
    u32  m_nValueB; // +0x24
    u16* m_pData;   // +0x28
};

extern "C" {
extern u32  g_nMsgValueA;
extern u32  g_nMsgValueB;
extern s32  g_nMsgShortCount;
extern u16* g_pMsgShorts;

// Returns true if pMem falls inside the 16K span pool (0xF000000 bytes)
// or the 64K span pool (0x2000000 bytes).
// @decomp va=0x140462770 symbol=CStdMemAlloc_OwnsAddress status=cleaned name=CStdMemAlloc::OwnsAddress subsys=engine_core
bool CStdMemAlloc_OwnsAddress(const CStdMemAlloc* pThis, const void* pMem)
{
    u64 base16 = pThis->m_pMgr16K->m_nBase;
    if ((u64)pMem >= base16 && (s64)((u64)pMem - base16) < 0xF000000)
        return true;
    u64 base64 = pThis->m_pMgr64K->m_nBase;
    if ((u64)pMem >= base64 && (s64)((u64)pMem - base64) < 0x2000000)
        return true;
    return false;
}

// Copies the message's header fields and g_nMsgShortCount uint16 entries into global state.
// @decomp va=0x14028d5a0 symbol=CClientState_CopyShortArrayMsg status=cleaned name=CClientState::CopyShortArrayMsg subsys=engine_core
bool CClientState_CopyShortArrayMsg(void*, const NetMsg_ShortArray* pMsg)
{
    g_nMsgValueA = pMsg->m_nValueA;
    g_nMsgValueB = pMsg->m_nValueB;
    for (s32 i = 0; i < g_nMsgShortCount; ++i)
        g_pMsgShorts[i] = pMsg->m_pData[i];
    return true;
}

} // extern "C"
