// Source Network System: Client message handling, matchmaking search handles, and bitset helpers.

#include "tier0/platform.h"
#include <cmath>
#include <cstdlib>
#include <intrin.h>

struct CClientServerInfo
{
    u8  m_pad00[0x3B8];
    s32 m_nServerCount; // +0x3B8
};

struct NetMsg_SignonState
{
    u8  m_pad00[0x20];
    s32 m_nSignonState;  // +0x20
    s32 m_nSpawnCount;   // +0x24
};

struct NetMsg_PayloadPtr
{
    u8    m_pad00[0x20];
    void* m_pData;       // +0x20
};

struct CClientSlotEntity
{
    virtual void v0() = 0;  virtual void v1() = 0;  virtual void v2() = 0;  virtual void v3() = 0;
    virtual void v4() = 0;  virtual void v5() = 0;  virtual void v6() = 0;  virtual void v7() = 0;
    virtual void v8() = 0;  virtual void v9() = 0;  virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0;
    virtual bool ShouldCountNullMsg() = 0; // +0x2E8 (vfunc 93)
};

struct CClientEntityTable
{
    u8                 m_pad00[0x3C040];
    CClientSlotEntity* m_pSlots[64];
};

struct CClientGlobals
{
    u8                  m_pad00[0x78];
    CClientEntityTable* m_pEntityTable;
};

struct CClient
{
    u8                 m_pad00[0x0C];
    s16                m_nClientSlot;     // +0x0C
    u8                 m_pad0E[0x35A];
    CClientServerInfo* m_pServer;         // +0x368
    u8                 m_pad370[0x38];
    s32                m_nSignonState;    // +0x3A8
    u8                 m_pad3AC[0x1F5];
    bool               m_bSendFullUpdate; // +0x5A1
    u8                 m_pad5A2[0x49E72];
    s32                m_nDeltaTick;      // +0x4A414
};

extern "C" {
    void CClient_ForceFullUpdate(void* pClient);
    bool CClient_SetSignonState(void* pClient, s32 state);
}

extern s32             g_nServerTick;
extern CClient*        g_pLastClient;
extern CClientGlobals* g_pClientGlobals;

extern "C" {

// Increments the per-entity counter at +0x6270 when receiving a null-payload message
// for a valid client slot whose entity permits counting.
// @decomp va=0x1403081d0 symbol=CClient_ProcessNullPayloadMsg status=cleaned name=CClient::ProcessNullPayloadMsg subsys=network
bool CClient_ProcessNullPayloadMsg(CClient* pThis, NetMsg_PayloadPtr* pMsg)
{
    if (!pMsg->m_pData)
    {
        s16 slot = pThis->m_nClientSlot;
        if (slot != -1)
        {
            CClientSlotEntity* pObj = g_pClientGlobals->m_pEntityTable->m_pSlots[slot];
            if (pObj && pObj->ShouldCountNullMsg())
            {
                *(s32*)((u8*)pObj + 0x6270) += 1;
            }
        }
    }
    return true;
}

} // extern "C"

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

extern "C" {

// Returns true if any bit in the first numBits of pWords is set, scanning
// ceil(numBits / 64) 64-bit words via bitwise OR reduction.
// @decomp va=0x140302440 symbol=Bitset_IsAnySet64 status=cleaned name=Bitset_IsAnySet64 subsys=network
bool Bitset_IsAnySet64(const u64* pWords, u32 numBits)
{
    u32 numWords = (numBits + 63) >> 6;
    u64 acc = 0;
    for (u32 i = 0; i < numWords; ++i)
        acc |= pWords[i];
    return acc != 0;
}

} // extern "C"
