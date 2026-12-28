// AI and navigation entity scalar deleting destructors.

#include "tier0/platform.h"

struct IMemAllocAI
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocAI* g_pMemAlloc;
extern "C" IMemAllocAI* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);
extern "C" void operator_delete_default(void* ptr, size_t sz);

FORCEINLINE IMemAllocAI* GetMemAllocAI()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

FORCEINLINE void FreeEntityAI(void* self, u32 flags, size_t sz)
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
            operator_delete_sized(self, sz);
        }
    }
}

template <typename T>
struct CUtlVectorPurgeAI
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_Size;             // +0x18

    FORCEINLINE void Purge()
    {
        m_Size = 0;
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAllocAI()->Free(m_pMemory);
                m_pMemory = NULL;
            }
            m_nAllocationCount = 0;
        }
    }
};

// --- CAI_TestHull::vfunc_1 (159B) ---
extern "C" void* g_pVTable_CAI_TestHull;
extern "C" void* g_pVTable_CAI_TestHull_Sub1;
extern "C" void* g_pVTable_CAI_TestHull_Sub2;
extern "C" void* g_pTestHullSingleton;
extern "C" void CAI_BaseNPC_Dtor(void* self);

// --- CAI_DynamicLink::vfunc_1 (195B) ---
struct CAI_DynamicLinkNode
{
    u8 pad_00[0xb10];
    CAI_DynamicLinkNode* m_pNext; // +0xb10
};

extern "C" void* g_pVTable_CAI_DynamicLink;
extern "C" CAI_DynamicLinkNode* g_pDynamicLinkListHead;
extern "C" void CBaseEntity_Dtor_AI(void* self);

// @decomp va=0x140efade0 symbol=CAI_DynamicLink_ScalarDtor status=matched name=CAI_DynamicLink::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_DynamicLink_ScalarDtor(CAI_DynamicLinkNode* self, u32 flags)
{
    CAI_DynamicLinkNode* cur = g_pDynamicLinkListHead;
    *(void**)self = &g_pVTable_CAI_DynamicLink;
    if (cur == self)
    {
        g_pDynamicLinkListHead = cur->m_pNext;
    }
    else
    {
        while (cur)
        {
            CAI_DynamicLinkNode* next = cur->m_pNext;
            if (next == self)
            {
                cur->m_pNext = next->m_pNext;
                break;
            }
            cur = next;
        }
    }
    CBaseEntity_Dtor_AI(self);
    FreeEntityAI(self, flags, 0xb50);
    return self;
}

// --- CAI_Enemies::vfunc_1 (224B) ---
extern "C" void* g_pVTable_CAI_Enemies;
extern "C" void* g_pVTable_CAI_Enemies_Base;
extern "C" void CAI_Enemies_Cleanup(void* self);
extern "C" void CAI_Enemies_ClearMap(void* map);

// --- CAI_Navigator::vfunc_1 (233B) ---
struct CAI_NavObj
{
    virtual void v0() = 0;
    virtual void Release(u32 flags) = 0; // +0x08
};

struct CAI_NavListNode
{
    u8 pad_00[0x08];
    CAI_NavListNode* m_pNext; // +0x08
};

struct CAI_NavSubHolder
{
    void* m_pHead;            // +0x00
};

extern "C" void* g_pVTable_CAI_Navigator;
extern "C" void* g_pVTable_CAI_Navigator_Sub;
extern "C" void* g_pVTable_CAI_Navigator_Base;
extern "C" void NavList_FreeChain(void* head);

// --- CAI_DynamicLinkController::vfunc_1 (288B) ---
struct CAI_DynamicLinkController
{
    u8 pad_00[0xb10];
    CUtlVectorPurgeAI<void*> m_Links; // +0xb10
};

// --- CAI_LocalNavigator::vfunc_1 (437B) ---
struct CAI_LocalNavData
{
    u8 pad_00[0x40];
    CUtlVectorPurgeAI<void*> m_VecA; // +0x40
    CUtlVectorPurgeAI<void*> m_VecB; // +0x60
};

extern "C" void* g_pVTable_CAI_LocalNavigator;
extern "C" void* g_pVTable_CAI_LocalNavigator_Sub;
extern "C" void* g_pVTable_CAI_LocalNavigator_Base;

// --- CAI_Pathfinder::vfunc_1 (461B) ---
struct CAI_Pathfinder
{
    u8 pad_00[0x30];
    u8 m_SubObj[0xf8];               // +0x30
    CUtlVectorPurgeAI<void*> m_VecA; // +0x128
    CUtlVectorPurgeAI<void*> m_VecB; // +0x148
};

extern "C" void* g_pVTable_CAI_Pathfinder_Base;
extern "C" void CAI_Pathfinder_SubDtor(void* sub);
