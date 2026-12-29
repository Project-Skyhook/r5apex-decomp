// Physics memory allocation and container teardown helpers

#include "tier0/platform.h"
#include <string.h>

namespace PhysAllocW13
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = g_pMemAlloc;
                    if (!a)
                    {
                        a = CreateGlobalMemAlloc();
                        g_pMemAlloc = a;
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    struct Node5b8940
    {
        void* f00;
        u64 f08;
        u64 f10;
        u64 f18;
        u64 f20;
        UtlMem<u8> m_mem; // +0x28
        s32 m_size;       // +0x40
    };

    extern "C" void Fn_1406b3190(void* p);
    extern "C" const char g_vtbl_5ae990[];
    extern "C" void Fn_14083b410(void* p);
    struct Obj5ae990
    {
        u8 pad00[8];
        const char* vtbl; // +0x08
        u8 pad10[0x10];
        UtlMem<u8> m_mem; // +0x20
    };

    extern "C" void* g_pWarningCtx_55e0a0;
    extern "C" const char g_szFmt_55e0a0[];
    extern "C" void SpeexWarningInt(void* ctx, const char* fmt, s32 val);
    extern "C" __declspec(noreturn) void QHullExit(s32 code, s32 a, s32 b);
}

using namespace PhysAllocW13;

// @decomp va=0x1405b8940 symbol=PhysAlloc_InitNode_5b8940 status=matched name=sub_1405b8940 subsys=physics
extern "C" DECOMP_NOINLINE void PhysAlloc_InitNode_5b8940(Node5b8940* __restrict self, void* arg)
{
    self->f00 = arg;
    self->f08 = 0;
    self->f10 = 0;
    self->f18 = 0;
    self->f20 = 0;
    self->m_size = 0;
    self->m_mem.Purge();
}

// @decomp va=0x1405ae990 symbol=PhysAlloc_Dtor_5ae990 status=matched name=sub_1405ae990 subsys=physics
extern "C" DECOMP_NOINLINE void PhysAlloc_Dtor_5ae990(Obj5ae990* __restrict self)
{
    Fn_1406b3190(&self->m_mem);
    self->m_mem.Purge();
    self->vtbl = g_vtbl_5ae990;
    Fn_14083b410(&self->vtbl);
}

// @decomp va=0x1405a12e0 symbol=PhysAlloc_GrowRaw_5a12e0 status=matched name=sub_1405a12e0 subsys=physics
extern "C" DECOMP_NOINLINE void PhysAlloc_GrowRaw_5a12e0(void** ppBuf, u32* pCap, u32 newCap)
{
    if (*pCap < newCap)
    {
        void* old = *ppBuf;
        MemAlloc()->Free(old);
        *ppBuf = MemAlloc()->Alloc(newCap);
        *pCap = newCap;
    }
}

// @decomp va=0x14055e0a0 symbol=PhysAlloc_DupPairs_55e0a0 status=matched name=sub_14055e0a0 subsys=physics
extern "C" DECOMP_NOINLINE void* PhysAlloc_DupPairs_55e0a0(const void* src, s32 count, s32 stride)
{
    s32 bytes = count * stride * 8;
    void* dst = MemAlloc()->Alloc(bytes);
    if (!dst)
    {
        SpeexWarningInt(g_pWarningCtx_55e0a0, g_szFmt_55e0a0, count);
        QHullExit(4, 0, 0);
    }
    memcpy(dst, src, bytes);
    return dst;
}
