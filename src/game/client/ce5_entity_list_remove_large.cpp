#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: EntList_RemoveSlotClient.
// ---------------------------------------------------------------------------

struct HandleSlotClient
{
    void* m_pEnt;           // +0x00
    u32 m_nSerial;          // +0x08
    u32 _pad0c;
    HandleSlotClient* m_pNext; // +0x10
    HandleSlotClient* m_pPrev; // +0x18
}; // 0x20

struct EntListVtblClient
{
    u8 _pad00[0x08];
    void (*OnAdd)(void* pSelf, void* pEnt, u32* pHandle);
    void (*OnRemove)(void* pSelf, void* pEnt, u32* pHandle);
};

struct EntListClient
{
    EntListVtblClient* vftable;    // +0x00
    HandleSlotClient m_Slots[0x10000]; // +0x08
    HandleSlotClient* m_pHead1;    // +0x200008
    HandleSlotClient* m_pTail1;    // +0x200010
    HandleSlotClient* m_pHead2;    // +0x200018
    HandleSlotClient* m_pTail2;    // +0x200020
};

struct HandleEntVtblClient
{
    void (*SetHandle)(void* pSelf, const u32* pHandle);
};


// @decomp va=0x140801d60 symbol=EntList_RemoveSlotClient status=cleaned name=EntList_RemoveSlotClient subsys=client_entities
extern "C" DECOMP_NOINLINE void EntList_RemoveSlotClient(EntListClient* pList, s32 nSlot)
{
    HandleSlotClient* pInfo = &pList->m_Slots[nSlot];
    void* pEnt = pInfo->m_pEnt;
    if (!pEnt)
        return;

    u32 h = 0xFFFFFFFFu;
    (*(HandleEntVtblClient**)pEnt)->SetHandle(pEnt, &h);
    h = (pInfo->m_nSerial << 16) | (u32)nSlot;
    pList->vftable->OnRemove(pList, pInfo->m_pEnt, &h);
    pInfo->m_pEnt = nullptr;
    pInfo->m_nSerial = (pInfo->m_nSerial - 0x7b) & 0x3fffu;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            pList->m_pHead1 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            pList->m_pTail1 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    if (nSlot < 0x6000)
        return;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            pList->m_pHead2 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            pList->m_pTail2 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    pInfo->m_pPrev = nullptr;
    pInfo->m_pNext = pList->m_pTail2;
    pList->m_pTail2 = pInfo;
    if (!pInfo->m_pNext)
        pList->m_pHead2 = pInfo;
    else
        pInfo->m_pNext->m_pPrev = pInfo;
}
