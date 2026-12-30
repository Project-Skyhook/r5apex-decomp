// @decomp-ltcg
#include <intrin.h>
#include "tier1/utlvector.h"

namespace
{
struct ClientList
{
    u8*      m_pData;   // +0x00
    s64      m_nAlloc;  // +0x08
    s64      m_nGrow;   // +0x10
    u16      m_head18;  // +0x18
    u16      m_tail1A;  // +0x1A
    u16      m_free1C;  // +0x1C
    u16      m_count1E; // +0x1E
    u16      m_pad20;   // +0x20
    u16      m_flag22;  // +0x22
};

struct ClientListOwner
{
    void*    vtbl;     // +0x00
    ClientList  m_list08; // +0x08
    u8       pad_30[0x4];
    CUtlVector<byte> m_Vec38;  // +0x38
};

extern "C"
{
    extern void* g_Vt_1413CDD90[];
    extern void* g_Vt_1413DB128[];
    extern void* g_Vt_1413EA028[];
    void DestroyBase_14083B410(void*);
}
}

// @decomp va=0x1405d6800 symbol=DestroyClientList_1405D6800 status=cleaned name=DestroyClientList subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientList_1405D6800(ClientListOwner* pThis)
{
    pThis->vtbl = g_Vt_1413CDD90;
    pThis->m_Vec38.Purge();
    pThis->m_Vec38.m_Memory.Purge();
    if (pThis->m_list08.m_flag22 != 0xFFFF)
    {
        u16 cur = pThis->m_list08.m_head18;
        while (cur != 0xFFFF)
        {
            struct N20 { u8 d[0x10]; u16 p; u16 n; };
            N20* el = &reinterpret_cast<N20*>(pThis->m_list08.m_pData)[cur];
            u16 next = el->n;
            _ReadWriteBarrier();
            el->p = cur;
            el->n = (next == 0xFFFF) ? pThis->m_list08.m_free1C : next;
            cur = next;
        }
        if (pThis->m_list08.m_head18 != 0xFFFF)
            pThis->m_list08.m_free1C = pThis->m_list08.m_head18;
        pThis->m_list08.m_head18 = 0xFFFF;
        pThis->m_list08.m_tail1A = 0xFFFF;
        pThis->m_list08.m_count1E = 0;
    }
    if (pThis->m_list08.m_nGrow >= 0)
    {
        if (pThis->m_list08.m_pData)
        {
            MemAlloc_Get()->FreeImpl(pThis->m_list08.m_pData);
            pThis->m_list08.m_pData = nullptr;
        }
        pThis->m_list08.m_nAlloc = 0;
    }
    pThis->vtbl = g_Vt_1413DB128;
    DestroyBase_14083B410(pThis);
    pThis->vtbl = g_Vt_1413EA028;
    DestroyBase_14083B410(pThis);
}
