// AI navigation helpers, dynamic link destructor, node flags, and hint scoring.

#include "tier0/platform.h"
#include <float.h>

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void EntityDelete_1401b3280(void* ptr, size_t sz);

FORCEINLINE void FreeEntityMemory(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(self);
        }
        else
        {
            EntityDelete_1401b3280(self, sz);
        }
    }
}

struct CAI_DynamicLink
{
    u8 pad_00[0xb10];
    CAI_DynamicLink* m_pNext; // +0xb10
};

extern "C" void* g_pVTable_CAI_DynamicLink;
extern "C" CAI_DynamicLink* g_pDynamicLinkListHead;
extern "C" void CBaseEntity_Dtor(void* self);

// Unlinks this CAI_DynamicLink from the intrusive global linked list, runs the
// CBaseEntity destructor, and conditionally frees 0xB50 bytes per deleting-dtor flags.
// @decomp va=0x140efade0 symbol=CAI_DynamicLink_ScalarDtor status=cleaned name=CAI_DynamicLink::ScalarDeletingDtor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_DynamicLink_ScalarDtor(CAI_DynamicLink* self, u32 flags)
{
    CAI_DynamicLink* cur = g_pDynamicLinkListHead;
    *(void**)self = &g_pVTable_CAI_DynamicLink;
    if (cur == self)
    {
        g_pDynamicLinkListHead = cur->m_pNext;
    }
    else
    {
        while (cur)
        {
            CAI_DynamicLink* next = cur->m_pNext;
            if (next == self)
            {
                cur->m_pNext = next->m_pNext;
                break;
            }
            cur = next;
        }
    }
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb50);
    return self;
}

struct CBitVec
{
    u8 pad_00[0x08];
    u32* m_pInts; // +0x08
};

// Scans indices [0, count) where the corresponding bit in mask is set and returns
// the index with the smallest float value in values[], or -1 if no bit is set.
// @decomp va=0x140f1b5a0 symbol=BitVec_FindMinFloatIndex status=cleaned name=BitVec_FindMinFloatIndex subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 BitVec_FindMinFloatIndex(CBitVec* mask, const f32* values, s32 count)
{
    s32 bestIdx = -1;
    f32 bestVal = FLT_MAX;
    for (s32 i = 0; i < count; ++i)
    {
        if (mask->m_pInts[i >> 5] & (1u << (i & 31)))
        {
            f32 v = values[i];
            if (bestVal > v)
            {
                bestIdx = i;
                bestVal = v;
            }
        }
    }
    return bestIdx;
}

struct NavIndexVec
{
    s32* m_pData;  // +0x00
    u8 pad08[0x10];
    s32 m_nSize;   // +0x18
};

struct NavNodeFlagByte { u8 pad00[4]; u8 m_bFlag; };
struct NavNodeFlagBits { u8 pad00[8]; u8 m_bFlags; };

extern "C" NavNodeFlagByte** g_pNavNodesA;
extern "C" NavNodeFlagBits** g_pNavNodesB;

// Sets the boolean flag at +0x4 on each node indexed by listA, and sets/clears
// bit 0x4 of the flags byte at +0x8 on each node indexed by listB.
// @decomp va=0x140f2acd0 symbol=NavLists_SetFlag status=cleaned name=NavLists_SetFlag subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NavLists_SetFlag(const NavIndexVec* listA, const NavIndexVec* listB, bool enable)
{
    for (s32 i = 0; i < listA->m_nSize; ++i)
        g_pNavNodesA[listA->m_pData[i]]->m_bFlag = enable;
    for (s32 i = 0; i < listB->m_nSize; ++i)
    {
        NavNodeFlagBits* n = g_pNavNodesB[listB->m_pData[i]];
        if (enable)
            n->m_bFlags |= 4;
        else
            n->m_bFlags &= ~4;
    }
}

struct AIHintList
{
    u8 pad00[0x0c];
    s32 m_nCount;  // +0x0c
    u8 pad10[0x28];
    u8* m_pItems;  // +0x38 (stride 0x14, s32 score at +0x00)
};

struct AIHintContext
{
    AIHintList* m_pList; // +0x00
    u8 pad08[0xa8];
    u32* m_pSkipBits;    // +0xb0
};

// Returns the index of the highest-scoring non-skipped AI hint entry (or -1 if none).
// @decomp va=0x140eeb420 symbol=AIHint_FindBestScore status=cleaned name=AIHint_FindBestScore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 AIHint_FindBestScore(void* unused, AIHintContext* ctx)
{
    (void)unused;
    AIHintList* list = ctx->m_pList;
    s32 bestIdx = -1;
    s32 bestScore = -1;
    s32 count = list->m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (ctx->m_pSkipBits[i >> 5] & (1u << (i & 31)))
            continue;
        s32 score = *reinterpret_cast<s32*>(list->m_pItems + i * 0x14);
        if (score > bestScore)
        {
            bestScore = score;
            bestIdx = i;
        }
    }
    return bestIdx;
}
