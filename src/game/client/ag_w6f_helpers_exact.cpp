// Client entity exact-matched utility helpers: list cleanup, heap ops, handle lookups, and ref release.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc_hx
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct UtlMem_hx
{
    void* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;

    void Purge(IMemAlloc_hx*& gAlloc, IMemAlloc_hx* (*createFn)())
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_hx* pAlloc = gAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = createFn();
                    pMem = m_pMemory;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct EntInfo_hx
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo_hx) == 0x20, "EntInfo size");

struct HeapItem_hx
{
    s32 lo;
    s32 hi;
};

struct Iface_hx
{
    void** vtbl;
};

extern "C" {
    extern IMemAlloc_hx* g_pMemAlloc_hx;
    IMemAlloc_hx* CreateGlobalMemAlloc_hx();
    extern EntInfo_hx g_EntList_hx[1];

    void sub_1406207f0(void* item);
    void sub_1406b3190(void* self);
    u8 sub_1407d1380(void* self);
    void** sub_140736c00(void** out);
}

static __forceinline void* EntGetRaw_hx(u32 raw)
{
    if (raw == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_hx* info = &g_EntList_hx[static_cast<u16>(raw)];
    if (info->m_SerialNumber == static_cast<s32>(raw >> 16))
        return info->m_pEntity;
    return nullptr;
}

static __forceinline bool HeapLess_hx(const HeapItem_hx& a, const HeapItem_hx& b)
{
    if (a.hi != b.hi)
        return a.hi < b.hi;
    return a.lo < b.lo;
}
} // namespace

// @decomp va=0x1405ecb60 size=189 status=cleaned symbol=ClearList_5ecb60
struct ListNode_5ecb60_hx
{
    void* item;
    u16 prev;
    u16 next;
    u32 pad;
};
static_assert(sizeof(ListNode_5ecb60_hx) == 0x10, "ListNode size");

struct List_5ecb60_hx
{
    UtlMem_hx m_mem;
    u16 m_head;
    u16 m_tail;
    u16 m_firstFree;
    u16 m_count;
    u16 m_numItems;
    u16 m_maxElem;
    u32 pad24;
    void* m_pElements;
};

struct Obj_5ecb60_hx
{
    u8 pad00[0xFB0];
    List_5ecb60_hx m_list;
};

extern "C" DECOMP_NOINLINE void ClearList_5ecb60(Obj_5ecb60_hx* self)
{
    for (u16 idx = self->m_list.m_head; idx != 0xFFFF; idx = static_cast<ListNode_5ecb60_hx*>(self->m_list.m_mem.m_pMemory)[idx].next)
    {
        sub_1406207f0(static_cast<ListNode_5ecb60_hx*>(self->m_list.m_mem.m_pMemory)[idx].item);
    }
    List_5ecb60_hx* list = &self->m_list;
    sub_1406b3190(list);
    list->m_mem.Purge(g_pMemAlloc_hx, CreateGlobalMemAlloc_hx);
    list->m_firstFree = 0xFFFF;
    list->m_pElements = list->m_mem.m_pMemory;
    list->m_numItems = 0;
    list->m_maxElem = 0xFFFF;
}

// @decomp va=0x140890cf0 size=189 status=cleaned symbol=CallPrevHistory_890cf0
struct HistEnt_890cf0_hx
{
    u8 pad00[0x14C0];
    u32 m_handles14C0[8];
    s32 m_nHead14E0;
    s32 m_nCount14E4;
};

extern "C" DECOMP_NOINLINE void* CallPrevHistory_890cf0(HistEnt_890cf0_hx* self, void* target)
{
    for (s32 i = self->m_nCount14E4 - 1; i > 0; --i)
    {
        s32 idx = (self->m_nHead14E0 + i) % 8;
        if (EntGetRaw_hx(self->m_handles14C0[idx]) == target)
        {
            s32 prevIdx = (idx == 0) ? 7 : (idx - 1);
            Iface_hx* prev = static_cast<Iface_hx*>(EntGetRaw_hx(self->m_handles14C0[prevIdx]));
            if (!prev)
                return nullptr;
            using Fn = void* (__fastcall*)(Iface_hx*);
            return reinterpret_cast<Fn>(prev->vtbl[0x570 / 8])(prev);
        }
    }
    return nullptr;
}

// @decomp va=0x14084bae0 size=241 status=cleaned symbol=AdjustHeap_84bae0
extern "C" DECOMP_NOINLINE void AdjustHeap_84bae0(HeapItem_hx* arr, s64 hole, s64 bottom, const HeapItem_hx* val)
{
    s64 top = hole;
    s64 idx = hole;
    const s64 half = (bottom - 1) >> 1;
    while (idx < half)
    {
        idx = 2 * idx + 2;
        if (HeapLess_hx(arr[idx], arr[idx - 1]))
            --idx;
        arr[hole] = arr[idx];
        hole = idx;
    }
    if (idx == half && (bottom & 1) == 0)
    {
        arr[hole] = arr[bottom - 1];
        hole = bottom - 1;
    }
    while (top < hole)
    {
        s64 parent = (hole - 1) >> 1;
        if (!HeapLess_hx(arr[parent], *val))
            break;
        arr[hole] = arr[parent];
        hole = parent;
    }
    arr[hole] = *val;
}

// @decomp va=0x14084bbe0 size=109 status=cleaned symbol=Med3_84bbe0
extern "C" DECOMP_NOINLINE void Med3_84bbe0(HeapItem_hx* first, HeapItem_hx* mid, HeapItem_hx* last)
{
    if (HeapLess_hx(*mid, *first))
    {
        HeapItem_hx tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (HeapLess_hx(*last, *mid))
    {
        HeapItem_hx tmp = *last;
        *last = *mid;
        *mid = tmp;
        if (HeapLess_hx(*mid, *first))
        {
            HeapItem_hx tmp2 = *mid;
            *mid = *first;
            *first = tmp2;
        }
    }
}

// @decomp va=0x140870860 size=106 status=cleaned symbol=CheckTargetFlag_870860
struct Obj_870860_hx
{
    u8 pad00[0xA2E];
    u8 bA2E;
};

struct Owner_870860_hx
{
    u8 pad00[0x2A4C];
    s32 m_nState2A4C;
    u8 pad2A50[0x6EC];
    u32 m_hTarget313C;
};

extern "C" DECOMP_NOINLINE bool CheckTargetFlag_870860(Owner_870860_hx* self)
{
    if (self->m_nState2A4C != 1)
        return false;
    if (sub_1407d1380(self) != 3)
        return false;
    return static_cast<Obj_870860_hx*>(EntGetRaw_hx(self->m_hTarget313C))->bA2E != 0;
}

// @decomp va=0x140867c00 size=67 status=cleaned symbol=GetSlotWeapon_867c00
struct Player_867c00_hx
{
    u8 pad00[0x16B8];
    u32 m_hWeapons16B8[9];
    u8 pad16DC[0x38];
    s8 m_slots1714[4];
};

extern "C" DECOMP_NOINLINE void* GetSlotWeapon_867c00(const Player_867c00_hx* self, u32 idx)
{
    s8 slot = self->m_slots1714[idx];
    if (slot == -1 || static_cast<u8>(slot) >= 9)
        return nullptr;
    return EntGetRaw_hx(self->m_hWeapons16B8[slot]);
}

// @decomp va=0x140736b50 size=67 status=cleaned symbol=CreateAndRelease_736b50
struct RefObj_736b50_hx
{
    u8 pad00[0xA8];
    u16 wA8;
    u8 padAA[0x16];
    u32 dC0;
    u8 padC4[0x88];
    u32 d14C;
    s32 refCount150;
};

extern "C" DECOMP_NOINLINE RefObj_736b50_hx* CreateAndRelease_736b50()
{
    void* tmp;
    void** pRet = sub_140736c00(&tmp);
    RefObj_736b50_hx* ret = static_cast<RefObj_736b50_hx*>(*pRet);
    RefObj_736b50_hx* obj = static_cast<RefObj_736b50_hx*>(tmp);
    if (obj && --obj->refCount150 == 0 && (obj->d14C & 2) && obj->wA8 == 0)
        obj->dC0 |= 1;
    return ret;
}
