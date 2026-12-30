// @decomp-flags /volatile:iso
#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct Base
{
    void* vtbl0;
    s32 m_n8;
    u32 pad0C;
    void* vtbl10;
    void* volatile m_pPrev;
    void* m_p20;
};

struct FactoryB : Base
{
    void* m_p28;
    s32 m_n30;
};

#pragma pack(push, 4)
struct FactoryC : Base
{
    u64 m_q28;
    u64 m_q30;
    u64 m_q38;
    u64 m_q40;
    u64 m_q48;
    u32 m_d50;
    u64 m_q54;
    u64 m_q5C;
};
#pragma pack(pop)
static_assert(sizeof(FactoryC) == 0x64, "FactoryC packed");

struct Methods
{
    void* slots[11];
    void (*Init)(void*, s32, s32, bool);
};

extern "C" {
    extern void* g_pListHead_14D413908;
    extern Methods g_vt_1413EB830;
    extern void* g_vt_1413FBE20;
    extern Methods g_vt_1414012A0;
    extern void* g_vt_1413F5998;
}

template <class T>
static __forceinline T* AsPtr(void* p)
{
    u64 addr;
    _addcarry_u64(0, reinterpret_cast<u64>(p), 0, &addr);
    return reinterpret_cast<T*>(addr);
}

static FORCEINLINE void LinkBase(Base* p)
{
    void* h = g_pListHead_14D413908;
    p->m_n8 = -1;
    p->m_pPrev = h;
    g_pListHead_14D413908 = p;
}
}

// @decomp va=0x1406cfee0 size=237 status=cleaned subsys=client_entities symbol=CreateDerived_6cfee0
extern "C" DECOMP_NOINLINE void* CreateDerived_6cfee0(s32 a, s32 b)
{
    FactoryC* p = static_cast<FactoryC*>(MemAlloc_Get()->AllocImpl(0x68));
    if (p)
    {
        void* node = &p->vtbl10;
        LinkBase(p);
        p->m_p20 = nullptr;
        p->vtbl0 = &g_vt_1414012A0;
        p->vtbl10 = &g_vt_1413F5998;
        p->m_q28 = 0;
        p->m_q30 = 0;
        p->m_q38 = 0;
        p->m_q40 = 0;
        p->m_q48 = 0;
        p->m_q54 = 0;
        p->m_d50 = 0;
        p->m_q5C = 0;
        g_vt_1414012A0.Init(p, a, b, true);
        return !AsPtr<FactoryC>(p) ? nullptr : node;
    }
    return nullptr;
}

// @decomp va=0x1406d6730 size=209 status=cleaned subsys=client_entities symbol=CreateDerived_6d6730
extern "C" DECOMP_NOINLINE void* CreateDerived_6d6730(s32 a, s32 b)
{
    FactoryB* p = static_cast<FactoryB*>(MemAlloc_Get()->AllocImpl(0x38));
    if (p)
    {
        void* node = &p->vtbl10;
        LinkBase(p);
        p->m_p20 = nullptr;
        p->vtbl0 = &g_vt_1413EB830;
        p->vtbl10 = &g_vt_1413FBE20;
        p->m_p28 = nullptr;
        p->m_n30 = 0;
        g_vt_1413EB830.Init(p, a, b, true);
        return !AsPtr<FactoryB>(p) ? nullptr : node;
    }
    return nullptr;
}
