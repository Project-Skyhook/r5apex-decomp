// Server: small allocation helper.
#include "tier0/platform.h"
namespace {
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930(void);

struct Buffer { u64 prefix; int local; int* data; };
static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140d27390 symbol=AllocateSmall_140D27390 status=cleaned name=AllocateSmall subsys=server_and_world
extern "C" DECOMP_NOINLINE void AllocateSmall_140D27390(Buffer* pThis, s32 nCount)
{
    if (nCount == 0)
        return;
    if (nCount == 1)
    {
        pThis->data = &pThis->local;
        return;
    }
    pThis->data = static_cast<s32*>(GetAllocator()->Alloc(static_cast<size_t>(nCount) * sizeof(s32)));
}
