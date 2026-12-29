// Source Network System: CClient message handlers

#include "tier0/platform.h"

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
