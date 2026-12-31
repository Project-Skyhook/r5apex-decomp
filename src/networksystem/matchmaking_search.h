#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace Matchmaking
{
struct ServerClient
{
    u8   m_pad00[0x3B0];
    s32  m_nSignonState;   // +0x3B0
    u8   m_pad3B4[0x208];
    s32  m_nPersistence;   // +0x5BC
    u8   m_pad5C0[0x56];
    char m_szData[0x4A4C0 - 0x616]; // +0x616
};
static_assert(sizeof(ServerClient) == 0x4A4C0, "ServerClient");

struct MatchHandleSlot
{
    u8  m_pad00[0x14];
    u32 m_nHandle; // +0x14
    u8  m_pad18[0x560];
};
static_assert(sizeof(MatchHandleSlot) == 0x578, "MatchHandleSlot");

struct MatchHandleEntry
{
    void* m_pObj;   // +0x00
    s32*  m_pState; // +0x08
};

struct MatchSearchObj
{
    s32 m_nState;  // +0x00
    u32 m_nToken;  // +0x04
    u8  m_pad08[0x490];
    s32 m_nFlags;  // +0x498
};

extern "C" {
extern ServerClient     g_ServerClients_16073b200[];
extern MatchHandleSlot  g_MatchHandleSlots_14c064480[];
extern MatchHandleEntry g_MatchHandleEntries_14c113490[];
extern volatile long    g_nMatchSearchSeq_14c05f53c;
}

static FORCEINLINE void AbortSearch(u32 h)
{
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_MatchHandleSlots_14c064480[idx].m_nHandle == h)
    {
        MatchHandleEntry* pEnt = &g_MatchHandleEntries_14c113490[idx];
        if (pEnt)
        {
            MatchSearchObj* pObj = (MatchSearchObj*)pEnt->m_pObj;
            if (pObj->m_nState != 3 && pObj->m_nState != 0)
            {
                u16 low = (u16)pObj->m_nToken;
                u32 seq = (u32)_InterlockedIncrement(&g_nMatchSearchSeq_14c05f53c);
                ((MatchSearchObj*)pEnt->m_pObj)->m_nToken = (seq << 16) | low;
                ((MatchSearchObj*)pEnt->m_pObj)->m_nFlags = 0;
                ((MatchSearchObj*)pEnt->m_pObj)->m_nState = 3;
            }
        }
    }
}
}
