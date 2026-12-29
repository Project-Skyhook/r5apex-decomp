// CAI_Path scalar deleting destructor.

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

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE void FreeEntityMemory(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc()->Free(self);
        else
            operator_delete_sized(self, sz);
    }
}

struct PathNode
{
    u64 m_Pad00;
    PathNode* m_pNext; // +0x08
};

struct PathList
{
    PathNode* m_pTail; // +0x00
    PathNode* m_pHead; // +0x08
};

extern "C" void* g_vft_CAI_Path;
extern "C" void* g_vft_CAI_Path_Base;
extern "C" void LinkedPool_FreeChain(void* p);

// Scalar deleting destructor for CAI_Path (0x108 bytes): returns the node chain at +0x10
// to the pool, deletes both linked lists (+0x28, +0x48), and restores the base vtable.
// @decomp va=0x140c97020 symbol=CAI_Path_ScalarDtor status=cleaned name=CAI_Path::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CAI_Path_ScalarDtor(u8* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = &g_vft_CAI_Path;
    LinkedPool_FreeChain(*reinterpret_cast<void**>(self + 0x10));
    PathList* listA = reinterpret_cast<PathList*>(self + 0x28);
    while (listA->m_pHead)
    {
        PathNode* p = listA->m_pHead;
        listA->m_pHead = p->m_pNext;
        operator_delete_sized(p, 0x18);
    }
    listA->m_pTail = nullptr;
    PathList* listB = reinterpret_cast<PathList*>(self + 0x48);
    while (listB->m_pHead)
    {
        PathNode* p = listB->m_pHead;
        listB->m_pHead = p->m_pNext;
        operator_delete_sized(p, 0x18);
    }
    listB->m_pTail = nullptr;
    *reinterpret_cast<void**>(self) = &g_vft_CAI_Path_Base;
    FreeEntityMemory(self, flags, 0x108);
    return self;
}
