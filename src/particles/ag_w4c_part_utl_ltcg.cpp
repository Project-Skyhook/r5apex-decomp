// @decomp-ltcg
// Source Engine CUtlVector destructor helper with LTCG register preservation.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" {
extern IMemAlloc* g_pMemAlloc_14d40b538;
extern void*      g_Vtbl_1414d9df8[];
}

static volatile u64 g_memAllocSink;
static volatile u64 g_memAllocSink2;

// Stub preserving caller-saved/register allocation across Purge under LTCG.
static DECOMP_NOINLINE IMemAlloc* CreateGlobalMemAlloc_140462930()
{
    u64 v = g_memAllocSink;
    g_memAllocSink2 = v + 1;
    return reinterpret_cast<IMemAlloc*>(v);
}

extern "C" __declspec(dllexport) IMemAlloc* __keep_ag_w4c_part_utl_ltcg()
{
    return CreateGlobalMemAlloc_140462930();
}

struct CUtlMemBase
{
    void* data;
    s64   cap;
    s64   grow;

    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                IMemAlloc* alloc = g_pMemAlloc_14d40b538;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    g_pMemAlloc_14d40b538 = alloc;
                }
                alloc->Free(data);
                data = nullptr;
            }
            cap = 0;
        }
    }
};

struct CUtlVecBase
{
    void**      vtbl;
    CUtlMemBase mem;
    s32         count;

    FORCEINLINE ~CUtlVecBase()
    {
        vtbl = g_Vtbl_1414d9df8;
        count = 0;
        mem.Purge();
        mem.Purge();
    }
};

// @decomp va=0x140bc21e0 symbol=UtlVec_Dtor_140BC21E0 status=cleaned name=sub_140bc21e0 subsys=particles
extern "C" DECOMP_NOINLINE void UtlVec_Dtor_140BC21E0(CUtlVecBase* self)
{
    self->~CUtlVecBase();
}
