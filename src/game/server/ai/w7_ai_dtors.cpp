// AI and navigation entity scalar deleting destructor.

#include "tier0/platform.h"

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
extern "C" void operator_delete_sized(void* ptr, size_t sz);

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
            operator_delete_sized(self, sz);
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
