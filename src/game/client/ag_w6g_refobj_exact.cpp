// Client ref-counted object factory helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct IMemAlloc_ro
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

struct RefObj_ro
{
    void** vtbl;
    u8 pad08[0x144];
    u32 m_nFlags14C;
    s32 m_nRefCount;
    u32 pad154;
    f32 m_fl158;
    f32 m_fl15C;
    s32 m_n160;
};

struct SmartPtr_ro
{
    RefObj_ro* m_p;
};

extern "C" {
    extern IMemAlloc_ro* g_pMemAlloc_ro;
    IMemAlloc_ro* CreateGlobalMemAlloc_ro();
    void sub_140736a10(void* p);
    extern void* g_vt_736_ro;
}
} // namespace

// @decomp va=0x140736c00 size=154 status=cleaned symbol=CreateRefObj_736c00
extern "C" DECOMP_NOINLINE SmartPtr_ro* CreateRefObj_736c00(SmartPtr_ro* out)
{
    if (!g_pMemAlloc_ro)
        g_pMemAlloc_ro = CreateGlobalMemAlloc_ro();
    RefObj_ro* p = static_cast<RefObj_ro*>(g_pMemAlloc_ro->Alloc(0x168));
    if (p)
    {
        sub_140736a10(p);
        p->vtbl = &g_vt_736_ro;
        p->m_fl158 = 16.0f;
        p->m_fl15C = 64.0f;
        p->m_n160 = -1;
    }
    else
    {
        p = nullptr;
    }
    p->m_nFlags14C |= 2u;
    out->m_p = nullptr;
    RefObj_ro* keep = reinterpret_cast<RefObj_ro*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p))));
    if (keep)
    {
        ++keep->m_nRefCount;
        out->m_p = keep;
    }
    return out;
}
