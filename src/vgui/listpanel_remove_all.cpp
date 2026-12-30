// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/memalloc.h"

namespace
{
struct LinkedElemAny {
    void* elem;
    s32 prev;
    s32 next;
};

struct UtlLinkedAny {
    LinkedElemAny* m_Mem;
    s32 m_AllocCount;
    s32 m_GrowSize;
    s32 m_StartSize;
    s32 m_Pad;
    s32 m_Head;
    s32 m_Tail;
    s32 m_Free;
    s32 m_Count;
    s32 m_Pad2;
    s32 m_LastAlloc;
};

static FORCEINLINE void PurgeListAny(UtlLinkedAny* list) {
    if (list->m_LastAlloc == -1) {
        return;
    }
    s32 elem = list->m_Head;
    while (elem != -1) {
        LinkedElemAny* mem = list->m_Mem;
        s32 next = mem[elem].next;
        mem[elem].prev = elem;
        mem[elem].next = (next == -1) ? list->m_Free : next;
        elem = next;
    }
    if (list->m_Head != -1) {
        list->m_Free = list->m_Head;
    }
    list->m_Head = -1;
    list->m_Tail = -1;
    list->m_Count = 0;
}

static FORCEINLINE void** VT(void* p)
{
    return *reinterpret_cast<void** volatile*>(p);
}
}

extern "C" void TreeRemoveAll_1404B6360(u8* column);

namespace
{
struct ListKeyValuesSystem {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" void DestroyKeyValues_140473210(void*);
extern "C" void operator_delete_sized(void*, size_t);
extern "C" void* g_KeyValuesSystem_141F105C0;

struct ListRowMemory {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    void Purge() {
        if (m_nGrowSize >= 0) {
            if (m_pMemory) {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                void* pMem = m_pMemory;
                if (!pAlloc) {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    g_pMemAlloc_14D40B538 = pAlloc;
                    pMem = m_pMemory;
                }
                pAlloc->FreeImpl(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

};
static __forceinline void DeleteKV(void* kv) {
    if (kv) {
        DestroyKeyValues_140473210(kv);
        reinterpret_cast<ListKeyValuesSystem*>(&g_KeyValuesSystem_141F105C0)->Free(kv);
    }
}
struct ListRow {
    void* m_pKV00;
    u64 pad08;
    void* m_pKV10;
    u8 pad18[0x18];
    ListRowMemory m_mem30;  // +0x30
    s32 m_nCount48;     // +0x48
};
static DECOMP_NOINLINE void DeleteRow_1404B1430(void* unused, ListRow* obj) {
    if (!obj) {
        return;
    }
    DeleteKV(obj->m_pKV00);
    DeleteKV(obj->m_pKV10);
    obj->m_nCount48 = 0;
    obj->m_mem30.Purge();
    obj->m_mem30.Purge();
    operator_delete_sized(obj, 0x60);
}

}

// @decomp va=0x1404b1850 size=306 status=cleaned symbol=ListPanel_RemoveAll_1404B1850
extern "C" DECOMP_NOINLINE void ListPanel_RemoveAll_1404B1850(u8* self) {
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x2C8); ++i) {
        u8 colIdx = (*reinterpret_cast<u8**>(self + 0x2B0))[i];
        u8* col = *reinterpret_cast<u8**>(self + 0x288) + static_cast<u64>(colIdx) * 0x78 + 0x30;
        TreeRemoveAll_1404B6360(col);
    }
    UtlLinkedAny* rows = reinterpret_cast<UtlLinkedAny*>(self + 0x2F8);
    s32 i = rows->m_Head;
    while (i != -1) {
        DeleteRow_1404B1430(self, static_cast<ListRow*>(rows->m_Mem[i].elem));
        i = rows->m_Mem[i].next;
    }
    PurgeListAny(rows);
    *reinterpret_cast<volatile s32*>(self + 0x348) = 0;

    reinterpret_cast<void (*)(void*)>(VT(self)[0x8F0 / 8])(self);
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(self)[0x240 / 8])(self, false, 0);
}
