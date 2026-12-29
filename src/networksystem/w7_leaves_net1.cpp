// Source Network System: Persistence check and matchmaking search handle helpers

#include "tier0/platform.h"
#include <cmath>
#include <cstdlib>
#include <intrin.h>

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
extern s32              g_nMaxClients;
extern ServerClient     g_ServerClients[];
extern MatchHandleSlot  g_MatchHandleSlots[];
extern MatchHandleEntry g_MatchHandleEntries[];
extern volatile long    g_nMatchSearchSeq;

// Returns true when the given client slot is connected (signon >= 2) and has
// reached persistence readiness state (>= 5).
// @decomp va=0x140315cf0 symbol=CVEngineServer_PersistenceAvailable status=cleaned name=CVEngineServer::PersistenceAvailable subsys=network
bool CVEngineServer_PersistenceAvailable(void*, s32 iClient)
{
    if (iClient < g_nMaxClients)
    {
        ServerClient* pCl = &g_ServerClients[iClient];
        if (pCl && pCl->m_nSignonState >= 2 && pCl->m_nPersistence >= 5 && pCl->m_szData)
            return true;
    }
    return false;
}

// Validates a matchmaking handle and returns whether its state equals 2
// (or true if the handle is invalid/stale).
// @decomp va=0x1403287d0 symbol=Matchmaking_IsHandleStateComplete status=cleaned name=Matchmaking::IsHandleStateComplete subsys=network
bool Matchmaking_IsHandleStateComplete(u32 h)
{
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_MatchHandleSlots[idx].m_nHandle == h)
    {
        MatchHandleEntry* pEnt = &g_MatchHandleEntries[idx];
        if (pEnt)
            return (*pEnt->m_pState == 2);
    }
    return true;
}

// Aborts an active matchmaking search referenced by handle: bumps the upper
// 16 bits of its token sequence, clears flags, and transitions state to 3.
// @decomp va=0x14032a670 symbol=Matchmaking_AbortSearchHandle status=cleaned name=Matchmaking::AbortSearchHandle subsys=network
void Matchmaking_AbortSearchHandle(u32 h)
{
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_MatchHandleSlots[idx].m_nHandle == h)
    {
        MatchHandleEntry* pEnt = &g_MatchHandleEntries[idx];
        if (pEnt)
        {
            MatchSearchObj* pObj = (MatchSearchObj*)pEnt->m_pObj;
            if (pObj->m_nState != 3 && pObj->m_nState != 0)
            {
                u16 low = (u16)pObj->m_nToken;
                u32 seq = (u32)_InterlockedIncrement(&g_nMatchSearchSeq);
                ((MatchSearchObj*)pEnt->m_pObj)->m_nToken = (seq << 16) | low;
                ((MatchSearchObj*)pEnt->m_pObj)->m_nFlags = 0;
                ((MatchSearchObj*)pEnt->m_pObj)->m_nState = 3;
            }
        }
    }
}

} // extern "C"
