#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ListObjectVtbl
{
    u8 m_pad00[0x08];
    void (*Release)(void* self, s32 zero);
};

struct ListObject
{
    ListObjectVtbl* vtbl;
};

struct ListEntry
{
    ListObject* m_pObj; // +0x00
    u8 m_pad08[0x02];
    u16 m_nNext;     // +0x0A
    u8 m_pad0C[0x04];
};

struct ClientList
{
    u8 m_pad00[0x14];
    s32 m_nCount;     // +0x14
    u8 m_pad18[0x10];
    void* m_pFree;    // +0x28
    u8 m_pad30[0x08];
    ListEntry* m_pMem;  // +0x38
    u8 m_pad40[0x10];
    u16 m_nHead;      // +0x50
};

extern "C" u32 g_ListActive_1422CDE40;
extern "C" void UtlList_RemoveAll_6b3190(void* list);
extern "C" void UtlList_RemoveAll_709c60();
}

// @decomp va=0x1406d5f80 symbol=ReleaseClientList_1406D5F80 status=cleaned name=ReleaseClientList subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseClientList_1406D5F80(ClientList* list)
{
    u16 cur = list->m_nHead;
    while (cur != 0xFFFF)
    {
        ListObject* obj = list->m_pMem[cur].m_pObj;
        _ReadWriteBarrier();
        if (obj)
        {
            obj->vtbl->Release(obj, 0);
            --list->m_nCount;
            *reinterpret_cast<void**>(obj) = list->m_pFree;
            list->m_pFree = obj;
        }
        cur = list->m_pMem[cur].m_nNext;
    }
    UtlList_RemoveAll_6b3190(&list->m_pMem);
    UtlList_RemoveAll_709c60();
    g_ListActive_1422CDE40 = 0;
}
