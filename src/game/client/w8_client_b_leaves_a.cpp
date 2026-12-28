#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client pure leaf algorithms (heap, median, copy, entity list)
// ---------------------------------------------------------------------------

struct LA_Elem64 { u8 data[64]; };
struct LA_Elem16 { u64 a; int key; int b; };
struct LA_Elem16F { u32 id; u32 idx; u64 pad; };
struct LA_Key16 { u32 pad[3]; float score; };
struct LA_Elem24 { u64 a; u32 b; u32 c; u32 d; float score; };

typedef bool (__fastcall* LA_Less64Fn)(const LA_Elem64*, const LA_Elem64*);

// @decomp va=0x1407b75f0 symbol=Heap_Adjust64_7B75F0 status=cleaned name=sub_1407b75f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Heap_Adjust64_7B75F0(LA_Elem64* first, s64 hole, s64 bottom, const LA_Elem64* val, LA_Less64Fn pred)
{
    s64 top = hole;
    s64 idx = hole;
    const s64 maxNonLeaf = (bottom - 1) >> 1;
    while (idx < maxNonLeaf)
    {
        idx = idx * 2 + 2;
        if (pred(first + idx, first + idx - 1))
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == maxNonLeaf && (bottom & 1) == 0)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && pred(first + parent, val); parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = *val;
}

static __forceinline void LA_Swap16(LA_Elem16* a, LA_Elem16* b)
{
    LA_Elem16 t = *a;
    *a = *b;
    *b = t;
}

static __forceinline void LA_Med3_16(LA_Elem16* first, LA_Elem16* mid, LA_Elem16* last)
{
    if (mid->key < first->key)
        LA_Swap16(first, mid);
    if (last->key < mid->key)
    {
        LA_Swap16(mid, last);
        if (mid->key < first->key)
            LA_Swap16(first, mid);
    }
}


static __forceinline void LA_Assign24(LA_Elem24* dst, const LA_Elem24* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->score = src->score;
}

static __forceinline bool LA_Less16F(const LA_Elem16F* a, const LA_Elem16F* b, const LA_Key16* keys)
{
    return keys[a->idx].score > keys[b->idx].score;
}



struct LA_EntInfo
{
    void*       m_pEntity;      // +0x00
    int         m_SerialNumber; // +0x08
    int         m_pad0c;
    LA_EntInfo* m_pPrev;        // +0x10
    LA_EntInfo* m_pNext;        // +0x18
};

struct LA_EntInfoList
{
    LA_EntInfo* m_pHead;        // +0x00
    LA_EntInfo* m_pTail;        // +0x08
};

struct LA_EntListObj
{
    void*          vtbl;
    LA_EntInfo     m_EntPtrArray[0x10000]; // +0x08 .. +0x200008
    LA_EntInfoList m_activeList;           // +0x200008
    LA_EntInfoList m_freeNonNetworkable;   // +0x200018
};

static __forceinline void LA_Unlink(LA_EntInfoList* list, LA_EntInfo* pInfo)
{
    if (pInfo->m_pPrev != pInfo)
    {
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            list->m_pHead = pInfo->m_pNext;

        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            list->m_pTail = pInfo->m_pPrev;

        pInfo->m_pNext = pInfo;
        pInfo->m_pPrev = pInfo;
    }
}


struct LA_Pair { u8 a; u8 b; };
struct LA_Vec16 { u8 b[16]; };
struct LA_BigState
{
    LA_Pair arr0[256];
    LA_Pair arr1[256];
    LA_Pair arr2[256];
    u32     vals[5];
    u32     pad614;
    u8      tail[0x40];
};


struct LA_BigState2
{
    LA_Pair  arr0[256];
    LA_Pair  arr1[256];
    LA_Pair  arr2[256];
    u32      vals[5];
    u32      pad614;
    LA_Vec16 tail[4];
};

extern float* g_pLAGlobals;

static __forceinline u8* LA_ResolveHandle(u32 h)
{
    extern LA_EntInfo g_LAEntList[];
    if (h == 0xFFFFFFFFu)
        return nullptr;
    LA_EntInfo* pInfo = &g_LAEntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return (u8*)pInfo->m_pEntity;
}


extern u8* g_pLAStateFlagArr;
extern int* g_pLAStateTypeArr;
extern "C" bool LA_IsSameTeam(int t1, int t2);


static __forceinline int LA_MaxAxis(const float v[3])
{
    if (v[0] > v[1])
        return (v[0] > v[2]) ? 0 : 2;
    return (v[1] > v[2]) ? 1 : 2;
}


struct LA_StrEntry
{
    const char* m_pName;    // +0x00
    void**      m_ppItems;  // +0x08
    u64         m_pad10[2]; // +0x10..+0x1f
    int         m_nCount;   // +0x20
    int         m_pad24;
};

struct LA_StrTable
{
    LA_StrEntry* m_pMemory; // +0x00
    u64          m_pad08[2];
    int          m_Size;    // +0x18
};

struct LA_VObj { void* vtbl; };
extern u8 g_bLATableInit;
extern LA_StrTable g_LATable;
extern LA_VObj* g_pLARandom;

