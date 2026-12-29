// @decomp-flags /volatile:iso
// Client entity factory constructor for prop_survival.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct IMemAlloc_fv
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

struct EntMethods_fv
{
    void* slots[32];
    void (*Init)(void*, s32, s32, bool);
};

struct EntBase_fv
{
    EntMethods_fv* methods;
    void* unknown;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* model;
};

extern "C" {
    extern IMemAlloc_fv* g_pMemAlloc_fv;
    IMemAlloc_fv* CreateGlobalMemAlloc_fv();
    void* sub_14119ffd0(void* p, s32 v, size_t n);
    void* sub_1405eb5a0(void* p);

    extern u16 g_wClassId_691_fv;
    extern EntMethods_fv g_vt_691_0;
    extern void* g_vt_691_1, *g_vt_691_2, *g_vt_691_3, *g_vt_691_4;
}

static __forceinline void* AllocZero_fv(size_t size)
{
    if (!g_pMemAlloc_fv)
        g_pMemAlloc_fv = CreateGlobalMemAlloc_fv();
    void* mem = g_pMemAlloc_fv->Alloc(size);
    sub_14119ffd0(mem, 0, size);
    return mem;
}

static __forceinline EntBase_fv* AsEnt_fv(void* storage)
{
    u64 addr;
    _addcarry_u64(0, reinterpret_cast<u64>(storage), 0, &addr);
    return reinterpret_cast<EntBase_fv*>(addr);
}

template <class T>
static __forceinline T& Field_fv(EntBase_fv* e, size_t off)
{
    return *reinterpret_cast<T*>(reinterpret_cast<u8*>(e) + off);
}
} // namespace

// @decomp va=0x140691a50 size=300 status=cleaned symbol=CreateDerivedClient_691a50
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_691a50(s32 index, s32 serial)
{
    void* storage = AllocZero_fv(0x1340);
    if (storage)
    {
        EntBase_fv* e = static_cast<EntBase_fv*>(storage);
        sub_1405eb5a0(e);
        u16 id = g_wClassId_691_fv;
        e->methods = &g_vt_691_0;
        Field_fv<u16>(e, 0x1318) = id;
        Field_fv<s32>(e, 0x1308) = -1;
        e->renderable = &g_vt_691_1;
        Field_fv<u32>(e, 0x1304) = 0;
        e->networkable = &g_vt_691_2;
        Field_fv<u32>(e, 0x1314) = 0;
        e->thinkable = &g_vt_691_3;
        Field_fv<u32>(e, 0x50) = 0;
        e->model = &g_vt_691_4;
        Field_fv<u16>(e, 0x1310) = 0xFFu;
        Field_fv<const char*>(e, 0x40) = "prop_survival";
        g_vt_691_0.Init(e, index, serial, true);
        return !AsEnt_fv(e) ? nullptr : &e->networkable;
    }
    return nullptr;
}
