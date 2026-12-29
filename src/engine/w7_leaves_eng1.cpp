// Source Engine Core: CEngineClient queries and ratio calculation helper

#include "tier0/platform.h"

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
