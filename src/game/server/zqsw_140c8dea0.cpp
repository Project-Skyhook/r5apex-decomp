// Server: clears and destroys a server map container.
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

static FORCEINLINE void Purge(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            Allocator* a = g_Allocator_14D40B538;
            if (!a)
            {
                a = CreateAllocator_140462930();
                p = *ppMem;
                g_Allocator_14D40B538 = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}
extern "C" void Clear_140C8FAD0();
extern "C" byte g_Map_142391238[];
}

// @decomp va=0x140c8dea0 symbol=DestroyMap_140C8DEA0 status=cleaned name=DestroyMap subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyMap_140C8DEA0(void)
{
    Clear_140C8FAD0();
    *(u16*)(g_Map_142391238 + 0x1c) = 0xFFFF;
    Purge((void**)g_Map_142391238, (s64*)(g_Map_142391238 + 0x08), *(s64*)(g_Map_142391238 + 0x10));
    *(u16*)(g_Map_142391238 + 0x1e) = 0xFFFF;
}
