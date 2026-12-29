// Source Engine Core: CStdMemAlloc heap membership check and CClientState array copy handler

#include "tier0/platform.h"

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
