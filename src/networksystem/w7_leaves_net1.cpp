// Source Network System: Leaf lookup, handle, string, and math functions

#include "tier0/platform.h"
#include <cmath>
#include <cstdlib>
#include <intrin.h>

struct HashEntry36_LN
{
    u32 m_nKey;
    u8  m_data[32];
};
static_assert(sizeof(HashEntry36_LN) == 36, "HashEntry36_LN");

struct HashTable_LN
{
    u8             m_bInit00;
    u8             m_pad01[7];
    u32            m_nBuckets08;
    u8             m_pad0C[0x14];
    HashEntry36_LN* m_pEntries20;
};

struct ServerClient_LN
{
    u8   m_pad00[0x3B0];
    s32  m_nSignonState3B0;
    u8   m_pad3B4[0x208];
    s32  m_nPersistence5BC;
    u8   m_pad5C0[0x56];
    char m_szData616[0x4A4C0 - 0x616];
};
static_assert(sizeof(ServerClient_LN) == 0x4A4C0, "ServerClient_LN");

struct HandleSlot_LN
{
    u8  m_pad00[0x14];
    u32 m_nHandle14;
    u8  m_pad18[0x560];
};
static_assert(sizeof(HandleSlot_LN) == 0x578, "HandleSlot_LN");

struct HandleEntry_LN
{
    void* m_pObj00;
    s32*  m_pState08;
};

struct SearchObj_LN
{
    s32 m_nState00;
    u32 m_nToken04;
    u8  m_pad08[0x490];
    s32 m_nFlags498;
};

struct RangeRec_LN
{
    u8  m_pad00[0x2C];
    s32 m_nMin2C;
    s32 m_nMax30;
};

struct CvarInt_LN
{
    u8  m_pad00[0x6C];
    s32 m_nVal6C;
};

struct NormObj_LN
{
    u8  m_pad00[0x10];
    f32 m_a[3];
    u8  m_pad1C[0x14];
    f32 m_b[3];
    u8  m_pad3C[0x20];
    u8  m_bFlat5C;
};

extern "C" {
extern s32             g_nMaxClients_LN;
extern ServerClient_LN g_Clients_LN[];
extern HandleSlot_LN   g_HandleSlots_LN[];
extern HandleEntry_LN  g_HandleEntries_LN[];
extern volatile long   g_nSearchSeq_LN;
extern CvarInt_LN*     g_pRangeTol_LN;

// @decomp va=0x140315cf0 symbol=CVEngineServer_PersistenceAvailable status=matched name=CVEngineServer__PersistenceAvailable subsys=network
bool CVEngineServer_PersistenceAvailable(void*, s32 iClient)
{
    if (iClient < g_nMaxClients_LN)
    {
        ServerClient_LN* pCl = &g_Clients_LN[iClient];
        if (pCl && pCl->m_nSignonState3B0 >= 2 && pCl->m_nPersistence5BC >= 5 && pCl->m_szData616)
            return true;
    }
    return false;
}

// @decomp va=0x1403287d0 symbol=Matchmaking_IsState2 status=matched name=sub_1403287d0 subsys=network
bool Matchmaking_IsState2(u32 h)
{
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_HandleSlots_LN[idx].m_nHandle14 == h)
    {
        HandleEntry_LN* pEnt = &g_HandleEntries_LN[idx];
        if (pEnt)
            return (*pEnt->m_pState08 == 2);
    }
    return true;
}

// @decomp va=0x14032a670 symbol=Matchmaking_AbortSearchHandle status=matched name=Matchmaking_AbortSearchHandle subsys=network
void Matchmaking_AbortSearchHandle(u32 h)
{
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_HandleSlots_LN[idx].m_nHandle14 == h)
    {
        HandleEntry_LN* pEnt = &g_HandleEntries_LN[idx];
        if (pEnt)
        {
            SearchObj_LN* pObj = (SearchObj_LN*)pEnt->m_pObj00;
            if (pObj->m_nState00 != 3 && pObj->m_nState00 != 0)
            {
                u16 low = (u16)pObj->m_nToken04;
                u32 seq = (u32)_InterlockedIncrement(&g_nSearchSeq_LN);
                ((SearchObj_LN*)pEnt->m_pObj00)->m_nToken04 = (seq << 16) | low;
                ((SearchObj_LN*)pEnt->m_pObj00)->m_nFlags498 = 0;
                ((SearchObj_LN*)pEnt->m_pObj00)->m_nState00 = 3;
            }
        }
    }
}

} // extern "C"
