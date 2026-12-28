// @decomp-flags /EHsc /fp:precise
// Miles audio container allocator & vector/list helper routines (FH3 unwind)

#include "tier0/platform.h"
#include <stddef.h>

extern "C" {
void* Miles_AllocMem(size_t nBytes);
void Miles_FreeMem(void* pMem, size_t nBytes);
void Miles_DeallocNode(void* pSelf, void* pNode);
void Miles_DestroyRange(u64* pFirst, u64* pLast, void* pAlloc);
[[noreturn]] void Miles_InvalidParam();
}

struct MilesListNode
{
    MilesListNode* m_pNext;
    MilesListNode* m_pPrev;
    u64 m_nVal;
    u32 m_nFlags;
    u32 m_nPad;
};

struct MilesVecU64
{
    u64* m_pFirst;
    u64* m_pLast;
    u64* m_pEnd;
};

// @decomp va=0x1410528b0 symbol=Miles_ListBuyNode0 status=cleaned name=Miles_ListBuyNode0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE MilesListNode* Miles_ListBuyNode0(MilesListNode* volatile pSelf, MilesListNode* pNext, MilesListNode* pPrev)
{
    MilesListNode* pNode = static_cast<MilesListNode*>(Miles_AllocMem(0x20));
    pSelf = pNode;
    try
    {
        if (!pNext)
        {
            pNext = pNode;
            pPrev = pNode;
        }
        pNode->m_pNext = pNext;
        pNode->m_pPrev = pPrev;
    }
    catch (...)
    {
        Miles_FreeMem(pSelf, 0x20);
        throw;
    }
    return pNode;
}

