#include "tier0/platform.h"
struct FF_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern FF_IMemAlloc* g_Allocator_14D40B538;
extern "C" FF_IMemAlloc* CreateGlobalMemAlloc(void);
static __forceinline void FF_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            FF_IMemAlloc* a = g_Allocator_14D40B538;
            if (!a)
            {
                a = CreateGlobalMemAlloc();
                p = *ppMem;
                g_Allocator_14D40B538 = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

extern "C" void TreeClear_1404A0F90();
extern "C" byte g_MapMemory_141F0A508[];

// @decomp va=0x1404a0f10 symbol=DestroyMap_1404A0F10 status=cleaned name=DestroyMap_1404A0F10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyMap_1404A0F10(void)
{
    TreeClear_1404A0F90();
    *(u16*)(g_MapMemory_141F0A508 + 0x1c) = 0xFFFF;
    FF_PurgeMemory((void**)g_MapMemory_141F0A508, (s64*)(g_MapMemory_141F0A508 + 0x08), *(s64*)(g_MapMemory_141F0A508 + 0x10));
    *(u16*)(g_MapMemory_141F0A508 + 0x1e) = 0xFFFF;
}
